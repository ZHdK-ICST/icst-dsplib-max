/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min.h"
#include "icst_max_common.h"
#include "Common.h"
#include "AudioAnalysis.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <memory>
#include <mutex>
#include <vector>

using namespace c74::min;

namespace {
constexpr double k_default_samplerate_hz = 48000.0;
constexpr int    k_default_order         = 16;
constexpr int    k_min_order             = 4;
constexpr int    k_max_order             = 64;
constexpr size_t k_min_scratch           = 4096;

constexpr int k_mode_lsf     = 0;
constexpr int k_mode_lattice = 1;

// icstdsp::AudioAnalysis::lpctolsf / lpssynth use normalized frequency in (0.0, 0.5) (fractions of fs).
constexpr double k_lsf_min            = 0.001;
constexpr double k_lsf_max            = 0.499;
constexpr double k_lsf_base_min_sep   = 0.001;
constexpr int    k_lpssynth_max_order = 16; // Above order 16, direct-form LSF cascade states grow ~2^(order/2); synthesize via passive lattice lplsynth.
constexpr double k_k_limit            = 0.995;
constexpr double k_max_gain           = 4.0;
constexpr float  k_safety_peak        = 100.0f;

double soft_limit_output(double x)
{
    constexpr double k_knee = 0.95;
    constexpr double k_head = 0.05; // asymptotic ceiling at 1.0 (0 dBFS)
    const double ax = std::abs(x);
    if (ax <= k_knee) {
        return x;
    }
    const double excess = (ax - k_knee) / k_head;
    const double limited = k_knee + k_head * std::tanh(excess);
    return (x >= 0.0) ? limited : -limited;
}

int sanitize_even_order(int order)
{
    int clamped = std::clamp(order, k_min_order, k_max_order);
    clamped &= ~1;
    return std::max(k_min_order, clamped);
}

void fill_neutral_lsf(std::vector<float>& dst, int order)
{
    dst.resize(static_cast<size_t>(order));
    const float denom = static_cast<float>(order + 1);
    for (int i = 0; i < order; ++i) {
        dst[static_cast<size_t>(i)] = 0.5f * static_cast<float>(i + 1) / denom;
    }
}

void sanitize_lsf_coeffs(std::array<double, k_max_order>& coeffs, int order)
{
    const double denom   = static_cast<double>(order + 1);
    const double min_sep = std::min(k_lsf_base_min_sep, 0.40 / static_cast<double>(order));
    for (int i = 0; i < order; ++i) {
        double v = coeffs[static_cast<size_t>(i)];
        if (!std::isfinite(v)) {
            v = 0.5 * static_cast<double>(i + 1) / denom;
        }
        coeffs[static_cast<size_t>(i)] = std::clamp(v, k_lsf_min, k_lsf_max);
    }

    std::sort(coeffs.begin(), coeffs.begin() + order);

    // Forward pass: enforce strict ascending separation to prevent runaway resonance
    for (int i = 1; i < order; ++i) {
        const double min_allowed = coeffs[static_cast<size_t>(i - 1)] + min_sep;
        if (coeffs[static_cast<size_t>(i)] < min_allowed) {
            coeffs[static_cast<size_t>(i)] = min_allowed;
        }
    }

    // Backward pass: keep upper end strictly below Nyquist
    if (coeffs[static_cast<size_t>(order - 1)] > k_lsf_max) {
        coeffs[static_cast<size_t>(order - 1)] = k_lsf_max;
        for (int i = order - 2; i >= 0; --i) {
            const double max_allowed = coeffs[static_cast<size_t>(i + 1)] - min_sep;
            if (coeffs[static_cast<size_t>(i)] > max_allowed) {
                coeffs[static_cast<size_t>(i)] = max_allowed;
            }
            if (coeffs[static_cast<size_t>(i)] < k_lsf_min) {
                coeffs[static_cast<size_t>(i)] = k_lsf_min;
            }
        }
    }
}

void sanitize_lattice_coeffs(std::array<double, k_max_order>& coeffs, int order)
{
    for (int i = 0; i < order; ++i) {
        const double v = coeffs[static_cast<size_t>(i)];
        coeffs[static_cast<size_t>(i)] = std::isfinite(v) ? std::clamp(v, -k_k_limit, k_k_limit) : 0.0;
    }
}

// Convert sanitized even-order LSFs in (0, 0.5) -> AR polynomial -> Levinson step-down reflection coefficients.
// Called only on the control thread (never in operator()) for high-order (> 16) passive lattice synthesis.
void lsf_to_lattice_coeffs(const std::array<double, k_max_order>& lsf, int order, std::array<double, k_max_order>& k_out)
{
    constexpr double k_two_pi = 2.0 * 3.14159265358979323846;
    std::array<double, k_max_order + 2> P {};
    std::array<double, k_max_order + 2> Q {};
    P[0] = 1.0;
    P[1] = 1.0;
    int len_p = 2;
    Q[0] = 1.0;
    Q[1] = -1.0;
    int len_q = 2;

    auto mul_quad = [](std::array<double, k_max_order + 2>& poly, int& len, double c) {
        for (int i = len - 1; i >= 0; --i) {
            poly[static_cast<size_t>(i + 2)] += poly[static_cast<size_t>(i)];
            poly[static_cast<size_t>(i + 1)] += c * poly[static_cast<size_t>(i)];
        }
        len += 2;
    };

    for (int i = 0; i < order; ++i) {
        const double c = -2.0 * std::cos(k_two_pi * lsf[static_cast<size_t>(i)]);
        if ((i & 1) == 0) {
            mul_quad(P, len_p, c);
        }
        else {
            mul_quad(Q, len_q, c);
        }
    }

    std::array<double, k_max_order + 1> cur {};
    std::array<double, k_max_order + 1> nxt {};
    for (int i = 0; i <= order; ++i) {
        cur[static_cast<size_t>(i)] = 0.5 * (P[static_cast<size_t>(i)] + Q[static_cast<size_t>(i)]);
    }

    for (int m = order; m >= 1; --m) {
        double km = cur[static_cast<size_t>(m)];
        if (!std::isfinite(km)) {
            km = 0.0;
        }
        km = std::clamp(km, -k_k_limit, k_k_limit);
        k_out[static_cast<size_t>(m - 1)] = km;
        const double inv_denom = 1.0 / (1.0 - km * km);
        nxt[0] = 1.0;
        for (int j = 1; j < m; ++j) {
            nxt[static_cast<size_t>(j)] = (cur[static_cast<size_t>(j)] - km * cur[static_cast<size_t>(m - j)]) * inv_denom;
        }
        cur = nxt;
    }
}

struct lpc_synth_state {
    int                 order { k_default_order };
    int                 last_mode { -1 };
    double              gain_prev { 0.0 };
    double              gain_curr { 0.0 };
    std::vector<double> lsf_c;     // 2 * order + 1 doubles for gliding lpssynth
    std::vector<double> lsf_work;  // lpssynth_worksize(order) doubles
    std::vector<float>  lsf_prev;
    std::vector<float>  lsf_curr;
    std::vector<double> lat_c;     // order doubles for gliding lplsynth
    std::vector<double> lat_work;  // lplsynth_worksize(order) doubles
    std::vector<double> lat_prev;
    std::vector<double> lat_curr;
    std::vector<float>  scratch;
};

std::unique_ptr<lpc_synth_state> create_synth_state(int order, size_t scratch_len, bool use_gain)
{
    const int p = sanitize_even_order(order);
    auto st     = std::make_unique<lpc_synth_state>();
    st->order   = p;
    st->last_mode = -1;
    st->gain_prev = use_gain ? 0.0 : 1.0;
    st->gain_curr = 0.0;

    st->lsf_c.assign(static_cast<size_t>(2 * p + 1), 0.0);
    st->lsf_work.assign(static_cast<size_t>(std::max(1, icstdsp::AudioAnalysis::lpssynth_worksize(p))), 0.0);
    fill_neutral_lsf(st->lsf_prev, p);
    st->lsf_curr = st->lsf_prev;

    st->lat_c.assign(static_cast<size_t>(p), 0.0);
    st->lat_work.assign(static_cast<size_t>(std::max(1, icstdsp::AudioAnalysis::lplsynth_worksize(p))), 0.0);
    st->lat_prev.assign(static_cast<size_t>(p), 0.0);
    st->lat_curr.assign(static_cast<size_t>(p), 0.0);

    st->scratch.assign(std::max(k_min_scratch, scratch_len), 0.0f);
    return st;
}

struct pending_model {
    bool                             has_update { false };
    int                              order { k_default_order };
    int                              mode { k_mode_lsf };
    double                           gain { 0.0 };
    std::array<double, k_max_order>  coeffs {};
    std::array<double, k_max_order>  lattice_equiv {};
};
} // namespace

class icst_lpc_synth : public object<icst_lpc_synth>, public vector_operator<>
{
  public:
    MIN_DESCRIPTION { "Real-time all-pole LPC resynthesizer supporting smooth block-gliding spectral envelope interpolation in LSF (lpssynth, normalized frequency in (0, 0.5)) or lattice (lplsynth, reflection coefficients in (-1, 1)) form, with envelope freeze for cross-synthesis and vocal morphing." };
    MIN_TAGS        { "audio, synthesis, lpc, lsf, vocoder, dsp, icst" };
    MIN_AUTHOR      { "ICST, Zurich University of the Arts" };
    MIN_RELATED     { "icst_lpc_analyze~, icst_f0~" };

    inlet<>  m_in_exc   { this, "(signal) excitation audio input (residual, saw~, noise~, pulse)" };
    inlet<>  m_in_model { this, "(list) LPC model packet [gain, c0..c_{order-1}]" };
    outlet<> m_out      { this, "(signal) resynthesized audio output", "signal" };

    icst_lpc_synth()
    {
        const double sr       = vector_operator<>::samplerate();
        const double valid_sr = (std::isfinite(sr) && sr > 0.0) ? sr : k_default_samplerate_hz;
        m_samplerate_hz.store(valid_sr, std::memory_order_release);
        m_active_state = create_synth_state(k_default_order, k_min_scratch, true);
        icst_max::post_startup_banner<icst_lpc_synth>(cout, "icst_lpc_synth~");
    }

    ~icst_lpc_synth() override = default;

    // Read-only test helpers
    double last_accepted_gain()
    {
        std::lock_guard<std::mutex> lk(m_model_mutex);
        return m_last_accepted_gain;
    }

    std::vector<double> last_accepted_coeffs()
    {
        std::lock_guard<std::mutex> lk(m_model_mutex);
        return std::vector<double>(m_last_accepted_coeffs.begin(), m_last_accepted_coeffs.begin() + m_last_accepted_order);
    }

  private:
    std::atomic<double> m_samplerate_hz   { k_default_samplerate_hz };
    std::atomic<long>   m_vector_size     { 64 };
    std::atomic<int>    m_order_val       { k_default_order };
    std::atomic<int>    m_mode_val        { k_mode_lsf };
    std::atomic<bool>   m_freeze_val      { false };
    std::atomic<bool>   m_usegain_val     { true };
    std::atomic<bool>   m_verbose_enabled { false };

    std::mutex                       m_swap_mutex;
    std::unique_ptr<lpc_synth_state> m_active_state;
    std::unique_ptr<lpc_synth_state> m_pending_state;
    std::unique_ptr<lpc_synth_state> m_retired_state;

    std::mutex                      m_model_mutex;
    pending_model                   m_pending_model;
    double                          m_last_accepted_gain { 0.0 };
    int                             m_last_accepted_order { k_default_order };
    std::array<double, k_max_order> m_last_accepted_coeffs {};

    void schedule_state_reinit(int order)
    {
        const size_t vs = static_cast<size_t>(std::max<long>(64, m_vector_size.load(std::memory_order_acquire)));
        auto next_state = create_synth_state(order, vs, m_usegain_val.load(std::memory_order_acquire));
        std::unique_ptr<lpc_synth_state> to_delete;
        {
            std::lock_guard<std::mutex> lock(m_swap_mutex);
            to_delete       = std::move(m_retired_state);
            m_pending_state = std::move(next_state);
        }
        {
            std::lock_guard<std::mutex> mlk(m_model_mutex);
            m_pending_model.has_update = false;
        }
    }

  public:
    attribute<int, threadsafe::yes> m_order {
        this,
        "order",
        k_default_order,
        description { "Even LPC predictor order (clamped to [4, 64]; odd values are rounded down to even)." },
        range { k_min_order, k_max_order },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                const int raw = args.empty() ? k_default_order : static_cast<int>(args[0]);
                const int val = sanitize_even_order(raw);
                m_order_val.store(val, std::memory_order_release);
                schedule_state_reinit(val);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_synth~",
                    "order = ", val);
                return { val };
            }
        }
    };

    attribute<symbol, threadsafe::yes> m_mode {
        this,
        "mode",
        "lsf",
        description { "Synthesis filter representation: lsf (0, default; gliding lpssynth) or lattice (1; gliding lplsynth)." },
        range { "lsf", "lattice" },
        style::enum_symbol,
        setter {
            MIN_FUNCTION {
                (void)inlet;
                static constexpr const char* k_names[2] = { "lsf", "lattice" };
                int idx = k_mode_lsf;
                if (!args.empty()) {
                    const size_t val_idx = (args.size() >= 2 && args[0].a_type == c74::max::A_SYM && symbol(args[0]) == "symbol") ? 1 : 0;
                    const atom&  val     = args[val_idx];
                    if (val.a_type == c74::max::A_LONG || val.a_type == c74::max::A_FLOAT) {
                        idx = std::clamp(static_cast<int>(val), 0, 1);
                    }
                    else {
                        const symbol s = val;
                        if (s == "lattice") {
                            idx = k_mode_lattice;
                        }
                        else if (s == "lsf") {
                            idx = k_mode_lsf;
                        }
                    }
                }
                m_mode_val.store(idx, std::memory_order_release);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_synth~",
                    "mode = ", k_names[idx], " (", idx, ")");
                return { symbol(k_names[idx]) };
            }
        }
    };

    attribute<bool, threadsafe::yes> m_freeze {
        this,
        "freeze",
        false,
        description { "Freeze active spectral envelope and gain (ignores incoming model packet lists)." },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                const bool val = !args.empty() && static_cast<bool>(args[0]);
                m_freeze_val.store(val, std::memory_order_release);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_synth~",
                    "freeze = ", val ? 1 : 0);
                return { val };
            }
        }
    };

    attribute<bool, threadsafe::yes> m_usegain {
        this,
        "usegain",
        true,
        description { "Apply packet gain to excitation (1 = enabled for saw~/noise~ cross-synthesis; 0 = unity gain 1.0 for unnormalized residual round-trip)." },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                const bool val = args.empty() ? true : static_cast<bool>(args[0]);
                m_usegain_val.store(val, std::memory_order_release);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_synth~",
                    "usegain = ", val ? 1 : 0);
                return { val };
            }
        }
    };

    attribute<bool, threadsafe::yes> m_verbose {
        this,
        "verbose",
        false,
        description { "Enable control-thread logging of parameter changes and DSP setup to the Max Console." },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                const bool val = !args.empty() && static_cast<bool>(args[0]);
                m_verbose_enabled.store(val, std::memory_order_release);
                if (val) {
                    icst_max::log_verbose(cout, true, "icst_lpc_synth~", "verbose = 1");
                }
                return { val };
            }
        }
    };

    argument<int> m_order_arg {
        this,
        "order",
        "Optional even LPC predictor order (default 16, clamped to [4, 64]).",
        MIN_ARGUMENT_FUNCTION {
            m_order = static_cast<int>(arg);
        }
    };

    message<threadsafe::yes> list_msg {
        this,
        "list",
        "Receive LPC model packet [gain, c0..c_{order-1}] on inlet 2.",
        MIN_FUNCTION {
            (void)inlet;
            if (m_freeze_val.load(std::memory_order_acquire)) {
                return {};
            }

            const int p        = m_order_val.load(std::memory_order_acquire);
            const int expected = p + 1;
            if (static_cast<int>(args.size()) != expected) {
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_synth~",
                    "ignored model packet: expected ", expected, " values (1 + order), got ", args.size());
                return {};
            }

            double gain = static_cast<double>(args[0]);
            if (!std::isfinite(gain) || gain < 0.0) {
                gain = 0.0;
            }
            gain = std::clamp(gain, 0.0, k_max_gain);

            std::array<double, k_max_order> coeffs {};
            for (int i = 0; i < p; ++i) {
                coeffs[static_cast<size_t>(i)] = static_cast<double>(args[static_cast<size_t>(i + 1)]);
            }

            const int mode = m_mode_val.load(std::memory_order_acquire);
            std::array<double, k_max_order> lat_equiv {};
            if (mode == k_mode_lsf) {
                sanitize_lsf_coeffs(coeffs, p);
                if (p > k_lpssynth_max_order) {
                    lsf_to_lattice_coeffs(coeffs, p, lat_equiv);
                }
            }
            else {
                sanitize_lattice_coeffs(coeffs, p);
                lat_equiv = coeffs;
            }

            {
                std::lock_guard<std::mutex> mlk(m_model_mutex);
                m_pending_model.has_update    = true;
                m_pending_model.order         = p;
                m_pending_model.mode          = mode;
                m_pending_model.gain          = gain;
                m_pending_model.coeffs        = coeffs;
                m_pending_model.lattice_equiv = lat_equiv;
                m_last_accepted_gain          = gain;
                m_last_accepted_order         = p;
                m_last_accepted_coeffs        = coeffs;
            }
            return {};
        }
    };

    message<threadsafe::yes> clear {
        this,
        "clear",
        "Zero internal all-pole filter state.",
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            schedule_state_reinit(m_order_val.load(std::memory_order_acquire));
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_synth~",
                "clear (filter state zeroed)");
            return {};
        }
    };

    message<threadsafe::yes> status {
        this,
        "status",
        "Print current parameter and DSP state summary to the Max Console.",
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            static constexpr const char* k_names[2] = { "lsf", "lattice" };
            const int idx = std::clamp(m_mode_val.load(std::memory_order_acquire), 0, 1);
            icst_max::post_status(cout, "icst_lpc_synth~",
                "order=", m_order_val.load(std::memory_order_acquire),
                " | mode=", k_names[idx],
                " | freeze=", m_freeze_val.load(std::memory_order_acquire) ? 1 : 0,
                " | usegain=", m_usegain_val.load(std::memory_order_acquire) ? 1 : 0,
                " | sr=", m_samplerate_hz.load(std::memory_order_acquire), " Hz",
                " | vs=", m_vector_size.load(std::memory_order_acquire));
            return {};
        }
    };

    message<> dspsetup {
        this,
        "dspsetup",
        MIN_FUNCTION {
            (void)inlet;
            const double sr = (!args.empty() && std::isfinite(static_cast<double>(args[0])) && static_cast<double>(args[0]) > 0.0)
                                  ? static_cast<double>(args[0])
                                  : k_default_samplerate_hz;
            const long vs   = (args.size() > 1 && static_cast<long>(args[1]) > 0)
                                  ? static_cast<long>(args[1])
                                  : 64;
            m_samplerate_hz.store(sr, std::memory_order_release);
            m_vector_size.store(vs, std::memory_order_release);
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_synth~",
                "dspsetup: sr=", sr, " Hz, vs=", vs);

            auto fresh_state = create_synth_state(
                m_order_val.load(std::memory_order_acquire),
                static_cast<size_t>(vs),
                m_usegain_val.load(std::memory_order_acquire));
            std::unique_ptr<lpc_synth_state> old_active;
            std::unique_ptr<lpc_synth_state> old_pending;
            std::unique_ptr<lpc_synth_state> old_retired;
            {
                std::lock_guard<std::mutex> lock(m_swap_mutex);
                old_active     = std::move(m_active_state);
                old_pending    = std::move(m_pending_state);
                old_retired    = std::move(m_retired_state);
                m_active_state = std::move(fresh_state);
            }
            return {};
        }
    };

    void operator()(audio_bundle input, audio_bundle output) override
    {
        const long num_frames = input.frame_count();
        if (input.channel_count() < 1 || output.channel_count() < 1 || num_frames <= 0) {
            return;
        }

        double* out_sig = output.samples(0);

        {
            std::unique_lock<std::mutex> lock(m_swap_mutex, std::try_to_lock);
            if (lock.owns_lock() && m_pending_state && !m_retired_state) {
                m_retired_state = std::move(m_active_state);
                m_active_state  = std::move(m_pending_state);
            }
        }

        if (!m_active_state) {
            std::fill_n(out_sig, num_frames, 0.0);
            return;
        }

        lpc_synth_state& st   = *m_active_state;
        const int        p    = st.order;
        const int        mode = m_mode_val.load(std::memory_order_acquire);

        // Reset filter states cleanly on mode switch to prevent transient blowups
        if (st.last_mode != mode) {
            std::fill(st.lsf_c.begin(), st.lsf_c.end(), 0.0);
            std::fill(st.lat_c.begin(), st.lat_c.end(), 0.0);
            st.lsf_prev  = st.lsf_curr;
            st.lat_prev  = st.lat_curr;
            st.gain_prev = m_usegain_val.load(std::memory_order_acquire) ? st.gain_curr : 1.0;
            st.last_mode = mode;
        }

        // Pull latest sanitized model packet non-blockingly
        {
            std::unique_lock<std::mutex> mlk(m_model_mutex, std::try_to_lock);
            if (mlk.owns_lock() && m_pending_model.has_update && m_pending_model.order == p) {
                st.gain_curr = m_pending_model.gain;
                if (m_pending_model.mode == k_mode_lsf && p <= k_lpssynth_max_order) {
                    for (int i = 0; i < p; ++i) {
                        st.lsf_curr[static_cast<size_t>(i)] = static_cast<float>(m_pending_model.coeffs[static_cast<size_t>(i)]);
                    }
                }
                else {
                    for (int i = 0; i < p; ++i) {
                        st.lat_curr[static_cast<size_t>(i)] = m_pending_model.lattice_equiv[static_cast<size_t>(i)];
                    }
                }
                m_pending_model.has_update = false;
            }
        }

        const double* in_exc    = input.samples(0);
        const bool    use_gain  = m_usegain_val.load(std::memory_order_acquire);
        const double  g_target  = use_gain ? st.gain_curr : 1.0;
        const bool    use_lps   = (mode == k_mode_lsf && p <= k_lpssynth_max_order);
        const long    chunk_max = static_cast<long>(st.scratch.size());
        long          processed = 0;

        while (processed < num_frames) {
            const long chunk = std::min(num_frames - processed, chunk_max);

            // Copy excitation into scratch with smooth linear gain glide across chunk
            const double g_start = st.gain_prev;
            const double g_end   = g_target;
            const double g_step  = (chunk > 1) ? (g_end - g_start) / static_cast<double>(chunk - 1) : 0.0;
            for (long i = 0; i < chunk; ++i) {
                const double x = in_exc[processed + i];
                const double g = (chunk > 1) ? (g_start + g_step * static_cast<double>(i)) : g_end;
                st.scratch[static_cast<size_t>(i)] = std::isfinite(x) ? static_cast<float>(x * g) : 0.0f;
            }

            if (use_lps) {
                // Always use gliding lpssynth so continuation state c[0..2*order] layout stays consistent
                icstdsp::AudioAnalysis::lpssynth(
                    st.scratch.data(), st.lsf_prev.data(), st.lsf_curr.data(),
                    st.lsf_c.data(), static_cast<int>(chunk), p, st.lsf_work.data());
                st.lsf_prev = st.lsf_curr;
            }
            else {
                icstdsp::AudioAnalysis::lplsynth(
                    st.scratch.data(), st.lat_c.data(), st.lat_prev.data(), st.lat_curr.data(),
                    static_cast<int>(chunk), p, st.lat_work.data());
                st.lat_prev = st.lat_curr;
            }
            st.gain_prev = g_end;

            // Safety check against NaN/Inf or runaway blowup
            bool unstable = false;
            for (long i = 0; i < chunk; ++i) {
                const float y = st.scratch[static_cast<size_t>(i)];
                if (!std::isfinite(y) || std::abs(y) > k_safety_peak) {
                    unstable = true;
                    break;
                }
            }

            if (unstable) {
                std::fill(st.lsf_c.begin(), st.lsf_c.end(), 0.0);
                std::fill(st.lat_c.begin(), st.lat_c.end(), 0.0);
                std::fill_n(out_sig + processed, chunk, 0.0);
            }
            else {
                for (long i = 0; i < chunk; ++i) {
                    out_sig[processed + i] = soft_limit_output(static_cast<double>(st.scratch[static_cast<size_t>(i)]));
                }
            }

            processed += chunk;
        }
    }
};

MIN_EXTERNAL(icst_lpc_synth);
