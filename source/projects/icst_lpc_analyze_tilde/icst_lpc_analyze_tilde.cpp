/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min.h"
#include "icst_max_common.h"
#include "Common.h"
#include "BlkDsp.h"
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
constexpr double k_two_pi                = 2.0 * 3.14159265358979323846;

constexpr int    k_default_order     = 16;
constexpr int    k_min_order         = 4;
constexpr int    k_max_order         = 64;
constexpr int    k_default_framesize = 1024;
constexpr int    k_min_framesize     = 128;
constexpr int    k_max_framesize     = 8192;
constexpr int    k_default_hopsize   = 256;
constexpr int    k_min_hopsize       = 32;
constexpr int    k_lsf_grid          = 1024;
constexpr size_t k_min_scratch       = 4096;

constexpr int k_mode_lsf     = 0;
constexpr int k_mode_lattice = 1;

constexpr float k_lsf_min        = 0.0005f;
constexpr float k_lsf_max        = 0.4995f;
constexpr float k_lsf_min_sep    = 0.0005f;
constexpr float k_diag_load_eps  = 1.0e-3f;  // -30 dB white-noise diagonal loading for band-limited audio
constexpr double k_lag_window_hz = 60.0;     // mild Gaussian lag windowing (standard speech LPC regularization)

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

bool validate_lsf(const std::vector<float>& f, int order)
{
    if (static_cast<int>(f.size()) < order) {
        return false;
    }
    for (int i = 0; i < order; ++i) {
        const float v = f[static_cast<size_t>(i)];
        if (!std::isfinite(v) || v <= 0.0f || v >= 0.5f) {
            return false;
        }
        if (i > 0 && v <= f[static_cast<size_t>(i - 1)]) {
            return false;
        }
    }
    return true;
}

void sanitize_lsf_inplace(std::vector<float>& f, int order)
{
    const float denom = static_cast<float>(order + 1);
    for (int i = 0; i < order; ++i) {
        float v = f[static_cast<size_t>(i)];
        if (!std::isfinite(v)) {
            v = 0.5f * static_cast<float>(i + 1) / denom;
        }
        f[static_cast<size_t>(i)] = std::clamp(v, k_lsf_min, k_lsf_max);
    }
    std::sort(f.begin(), f.begin() + order);
    for (int i = 1; i < order; ++i) {
        const float min_allowed = f[static_cast<size_t>(i - 1)] + k_lsf_min_sep;
        if (f[static_cast<size_t>(i)] < min_allowed) {
            f[static_cast<size_t>(i)] = min_allowed;
        }
    }
    if (f[static_cast<size_t>(order - 1)] > k_lsf_max) {
        f[static_cast<size_t>(order - 1)] = k_lsf_max;
        for (int i = order - 2; i >= 0; --i) {
            const float max_allowed = f[static_cast<size_t>(i + 1)] - k_lsf_min_sep;
            if (f[static_cast<size_t>(i)] > max_allowed) {
                f[static_cast<size_t>(i)] = max_allowed;
            }
            if (f[static_cast<size_t>(i)] < k_lsf_min) {
                f[static_cast<size_t>(i)] = k_lsf_min;
            }
        }
    }
}

struct lpc_analyze_state {
    int                 order { k_default_order };
    int                 framesize { k_default_framesize };
    double              win_energy_sum { 1.0 };
    std::vector<float>  ring;
    std::vector<float>  frame;
    std::vector<float>  window;
    std::vector<float>  lag_window;
    std::vector<float>  acorr;
    std::vector<double> lpc_a;
    std::vector<double> lpc_k;
    std::vector<float>  lsf_f;
    std::vector<float>  last_valid_lsf;
    std::vector<float>  fir_state;
    std::vector<float>  fir_work;
    std::vector<float>  lsf_work;
    std::vector<float>  scratch;
    int                 write_pos { 0 };
    int                 hop_counter { 0 };
    double              current_gain { 0.0 };
};

std::unique_ptr<lpc_analyze_state> create_analyze_state(int order, int framesize, size_t scratch_len, double samplerate_hz)
{
    const int    p  = sanitize_even_order(order);
    const int    n  = std::clamp(framesize, k_min_framesize, k_max_framesize);
    const double sr = (std::isfinite(samplerate_hz) && samplerate_hz > 0.0) ? samplerate_hz : k_default_samplerate_hz;

    auto st       = std::make_unique<lpc_analyze_state>();
    st->order     = p;
    st->framesize = n;
    st->ring.assign(static_cast<size_t>(n), 0.0f);
    st->frame.assign(static_cast<size_t>(n), 0.0f);
    st->window.resize(static_cast<size_t>(n), 0.0f);

    double w_sum = 0.0;
    const double denom = (n > 1) ? static_cast<double>(n - 1) : 1.0;
    for (int i = 0; i < n; ++i) {
        const double w = 0.5 * (1.0 - std::cos(k_two_pi * static_cast<double>(i) / denom));
        st->window[static_cast<size_t>(i)] = static_cast<float>(w);
        w_sum += w * w;
    }
    st->win_energy_sum = (w_sum > 0.0) ? w_sum : 1.0;

    // Precompute mild Gaussian lag window (exp(-0.5 * (2*pi*bw*lag/sr)^2)) to avoid audio-thread exp()
    st->lag_window.resize(static_cast<size_t>(p + 1), 1.0f);
    for (int lag = 1; lag <= p; ++lag) {
        const double x = k_two_pi * k_lag_window_hz * static_cast<double>(lag) / sr;
        st->lag_window[static_cast<size_t>(lag)] = static_cast<float>(std::exp(-0.5 * x * x));
    }

    st->acorr.assign(static_cast<size_t>(p + 1), 0.0f);
    st->lpc_a.assign(static_cast<size_t>(p + 1), 0.0);
    st->lpc_a[0] = 1.0;
    st->lpc_k.assign(static_cast<size_t>(p), 0.0);
    fill_neutral_lsf(st->lsf_f, p);
    st->last_valid_lsf = st->lsf_f;

    st->fir_state.assign(static_cast<size_t>(p), 0.0f);
    st->fir_work.assign(static_cast<size_t>(std::max(1, icstdsp::AudioAnalysis::lpanalyze_worksize(p))), 0.0f);
    st->lsf_work.assign(static_cast<size_t>(std::max(1, icstdsp::AudioAnalysis::lpctolsf_worksize(p, k_lsf_grid))), 0.0f);
    st->scratch.assign(std::max(k_min_scratch, scratch_len), 0.0f);

    st->write_pos    = 0;
    st->hop_counter  = 0;
    st->current_gain = 0.0;
    return st;
}

struct shared_packet {
    int                                      len { 0 };
    std::array<double, k_max_order + 1>      data {};
    bool                                     lsf_failed { false };
};
} // namespace

class icst_lpc_analyze : public object<icst_lpc_analyze>, public vector_operator<>
{
  public:
    MIN_DESCRIPTION { "Real-time Linear Predictive Coding (LPC) analyzer extracting spectral envelope models as Line Spectral Frequencies (LSF) or lattice reflection coefficients, plus the prediction residual signal for round-trip resynthesis and cross-synthesis." };
    MIN_TAGS        { "audio, analysis, lpc, lsf, vocoder, dsp, icst" };
    MIN_AUTHOR      { "ICST, Zurich University of the Arts" };
    MIN_RELATED     { "icst_lpc_synth~, icst_f0~" };

    inlet<>  m_in_sig   { this, "(signal) audio input" };
    outlet<> m_out_res  { this, "(signal) LPC prediction residual (unnormalized excitation) signal", "signal" };
    outlet<> m_out_list { this, "(list) LPC model packet [gain, c0..c_{order-1}]" };

    icst_lpc_analyze()
    {
        const double sr       = vector_operator<>::samplerate();
        const double valid_sr = (std::isfinite(sr) && sr > 0.0) ? sr : k_default_samplerate_hz;
        m_samplerate_hz.store(valid_sr, std::memory_order_release);
        m_active_state = create_analyze_state(k_default_order, k_default_framesize, k_min_scratch, valid_sr);
        icst_max::post_startup_banner<icst_lpc_analyze>(cout, "icst_lpc_analyze~");
    }

    ~icst_lpc_analyze() override = default;

    // Read-only test helpers
    std::vector<double> last_packet()
    {
        std::lock_guard<std::mutex> lk(m_packet_mutex);
        return std::vector<double>(m_shared_packet.data.begin(), m_shared_packet.data.begin() + m_shared_packet.len);
    }

    int mode_index() const
    {
        return m_mode_val.load(std::memory_order_acquire);
    }

    int current_order() const
    {
        return m_order_val.load(std::memory_order_acquire);
    }

  private:
    std::atomic<double> m_samplerate_hz   { k_default_samplerate_hz };
    std::atomic<long>   m_vector_size     { 64 };
    std::atomic<int>    m_order_val       { k_default_order };
    std::atomic<int>    m_framesize_val   { k_default_framesize };
    std::atomic<int>    m_hopsize_val     { k_default_hopsize };
    std::atomic<int>    m_mode_val        { k_mode_lsf };
    std::atomic<bool>   m_verbose_enabled { false };

    std::mutex                         m_swap_mutex;
    std::unique_ptr<lpc_analyze_state> m_active_state;
    std::unique_ptr<lpc_analyze_state> m_pending_state;
    std::unique_ptr<lpc_analyze_state> m_retired_state;

    std::mutex    m_packet_mutex;
    shared_packet m_shared_packet;

    queue<> m_output_queue {
        this,
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            int                                 len = 0;
            std::array<double, k_max_order + 1> copy {};
            bool                                lsf_failed = false;
            {
                std::lock_guard<std::mutex> lk(m_packet_mutex);
                len                       = m_shared_packet.len;
                copy                      = m_shared_packet.data;
                lsf_failed                = m_shared_packet.lsf_failed;
                m_shared_packet.lsf_failed = false;
            }
            if (lsf_failed) {
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_analyze~",
                    "lpctolsf() failed to separate roots on grid; holding previous valid LSF vector");
            }
            if (len > 0) {
                atoms out_atoms;
                out_atoms.reserve(static_cast<size_t>(len));
                for (int i = 0; i < len; ++i) {
                    out_atoms.push_back(copy[static_cast<size_t>(i)]);
                }
                m_out_list.send(out_atoms);
            }
            return {};
        }
    };

    void schedule_state_reinit(int order, int framesize)
    {
        const size_t vs   = static_cast<size_t>(std::max<long>(64, m_vector_size.load(std::memory_order_acquire)));
        const double sr   = m_samplerate_hz.load(std::memory_order_acquire);
        auto next_state   = create_analyze_state(order, framesize, vs, sr);
        std::unique_ptr<lpc_analyze_state> to_delete;
        {
            std::lock_guard<std::mutex> lock(m_swap_mutex);
            to_delete       = std::move(m_retired_state);
            m_pending_state = std::move(next_state);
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
                schedule_state_reinit(val, m_framesize_val.load(std::memory_order_acquire));
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_analyze~",
                    "order = ", val);
                return { val };
            }
        }
    };

    attribute<int, threadsafe::yes> m_framesize {
        this,
        "framesize",
        k_default_framesize,
        description { "Analysis frame size in samples (clamped to [128, 8192])." },
        range { k_min_framesize, k_max_framesize },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                int val = args.empty() ? k_default_framesize : static_cast<int>(args[0]);
                val     = std::clamp(val, k_min_framesize, k_max_framesize);
                m_framesize_val.store(val, std::memory_order_release);
                if (m_hopsize_val.load(std::memory_order_acquire) > val) {
                    m_hopsize_val.store(val, std::memory_order_release);
                }
                schedule_state_reinit(m_order_val.load(std::memory_order_acquire), val);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_analyze~",
                    "framesize = ", val);
                return { val };
            }
        }
    };

    attribute<int, threadsafe::yes> m_hopsize {
        this,
        "hopsize",
        k_default_hopsize,
        description { "Analysis hop size in samples (clamped to [32, framesize])." },
        range { k_min_hopsize, k_max_framesize },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                const int max_hop = m_framesize_val.load(std::memory_order_acquire);
                int val           = args.empty() ? k_default_hopsize : static_cast<int>(args[0]);
                val               = std::clamp(val, k_min_hopsize, std::max(k_min_hopsize, max_hop));
                m_hopsize_val.store(val, std::memory_order_release);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_analyze~",
                    "hopsize = ", val);
                return { val };
            }
        }
    };

    attribute<symbol, threadsafe::yes> m_mode {
        this,
        "mode",
        "lsf",
        description { "Output model representation: lsf (0, default; Line Spectral Frequencies in (0, 0.5)) or lattice (1; reflection coefficients in (-1, 1))." },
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
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_analyze~",
                    "mode = ", k_names[idx], " (", idx, ")");
                return { symbol(k_names[idx]) };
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
                    icst_max::log_verbose(cout, true, "icst_lpc_analyze~", "verbose = 1");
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

    argument<int> m_framesize_arg {
        this,
        "framesize",
        "Optional analysis frame size in samples (default 1024, clamped to [128, 8192]).",
        MIN_ARGUMENT_FUNCTION {
            m_framesize = static_cast<int>(arg);
        }
    };

    argument<int> m_hopsize_arg {
        this,
        "hopsize",
        "Optional analysis hop size in samples (default 256, clamped to [32, framesize]).",
        MIN_ARGUMENT_FUNCTION {
            m_hopsize = static_cast<int>(arg);
        }
    };

    message<threadsafe::yes> clear {
        this,
        "clear",
        "Clear analysis ring buffer, FIR state, and reset LPC model to neutral.",
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            schedule_state_reinit(
                m_order_val.load(std::memory_order_acquire),
                m_framesize_val.load(std::memory_order_acquire));
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_analyze~",
                "clear (analysis state reset)");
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
            icst_max::post_status(cout, "icst_lpc_analyze~",
                "order=", m_order_val.load(std::memory_order_acquire),
                " | mode=", k_names[idx],
                " | framesize=", m_framesize_val.load(std::memory_order_acquire),
                " | hopsize=", m_hopsize_val.load(std::memory_order_acquire),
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
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_lpc_analyze~",
                "dspsetup: sr=", sr, " Hz, vs=", vs);

            auto fresh_state = create_analyze_state(
                m_order_val.load(std::memory_order_acquire),
                m_framesize_val.load(std::memory_order_acquire),
                static_cast<size_t>(vs),
                sr);
            std::unique_ptr<lpc_analyze_state> old_active;
            std::unique_ptr<lpc_analyze_state> old_pending;
            std::unique_ptr<lpc_analyze_state> old_retired;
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

        double* out_res = output.samples(0);

        {
            std::unique_lock<std::mutex> lock(m_swap_mutex, std::try_to_lock);
            if (lock.owns_lock() && m_pending_state && !m_retired_state) {
                m_retired_state = std::move(m_active_state);
                m_active_state  = std::move(m_pending_state);
            }
        }

        if (!m_active_state) {
            std::fill_n(out_res, num_frames, 0.0);
            return;
        }

        lpc_analyze_state& st     = *m_active_state;
        const double*      in_sig = input.samples(0);
        const int          mode   = m_mode_val.load(std::memory_order_acquire);
        const int          n      = st.framesize;
        const int          p      = st.order;
        const int          hop    = std::clamp(m_hopsize_val.load(std::memory_order_acquire), k_min_hopsize, n);

        long processed = 0;
        while (processed < num_frames) {
            const long until_hop = std::max<long>(1, static_cast<long>(hop - st.hop_counter));
            const long chunk_max = static_cast<long>(st.scratch.size());
            const long chunk     = std::min({ num_frames - processed, until_hop, chunk_max });

            // Copy host input into scratch (never mutate host input) and push to ring buffer
            for (long i = 0; i < chunk; ++i) {
                const double x_raw = in_sig[processed + i];
                const float  xf    = std::isfinite(x_raw) ? static_cast<float>(x_raw) : 0.0f;
                st.scratch[static_cast<size_t>(i)]          = xf;
                st.ring[static_cast<size_t>(st.write_pos)]  = xf;
                st.write_pos                                = (st.write_pos + 1) % n;
            }

            // Compute true, unnormalized LPC prediction residual with continuous FIR state
            icstdsp::AudioAnalysis::lpanalyze(
                st.scratch.data(), st.fir_state.data(), st.lpc_a.data(),
                static_cast<int>(chunk), p, st.fir_work.data());

            for (long i = 0; i < chunk; ++i) {
                const float ef         = st.scratch[static_cast<size_t>(i)];
                out_res[processed + i] = std::isfinite(ef) ? static_cast<double>(ef) : 0.0;
            }

            st.hop_counter += static_cast<int>(chunk);
            processed += chunk;

            if (st.hop_counter >= hop) {
                st.hop_counter = 0;

                // Unwrap ring buffer chronologically into st.frame
                const int tail = n - st.write_pos;
                std::copy_n(st.ring.data() + st.write_pos, static_cast<size_t>(tail), st.frame.data());
                if (st.write_pos > 0) {
                    std::copy_n(st.ring.data(), static_cast<size_t>(st.write_pos), st.frame.data() + tail);
                }

                // Compute mean and AC variance to handle silent & constant DC frames cleanly
                double sum = 0.0;
                for (int i = 0; i < n; ++i) {
                    sum += static_cast<double>(st.frame[static_cast<size_t>(i)]);
                }
                const double mean = sum / static_cast<double>(n);

                double ac_energy = 0.0;
                for (int i = 0; i < n; ++i) {
                    const double centered = static_cast<double>(st.frame[static_cast<size_t>(i)]) - mean;
                    ac_energy += centered * centered;
                    st.frame[static_cast<size_t>(i)] = static_cast<float>(centered) * st.window[static_cast<size_t>(i)];
                }

                bool lsf_failed = false;

                if (ac_energy <= 1e-12 * static_cast<double>(n)) {
                    // Silent or constant DC frame
                    std::fill(st.lpc_a.begin(), st.lpc_a.end(), 0.0);
                    st.lpc_a[0] = 1.0;
                    std::fill(st.lpc_k.begin(), st.lpc_k.end(), 0.0);
                    fill_neutral_lsf(st.lsf_f, p);
                    st.current_gain = 0.0;
                }
                else {
                    icstdsp::BlkDsp::bacorr(st.acorr.data(), st.frame.data(), p + 1, n);

                    // Regularize autocorrelation for band-limited signals (prevents float32 Toeplitz singularity)
                    st.acorr[0] *= (1.0f + k_diag_load_eps);
                    for (int lag = 1; lag <= p; ++lag) {
                        st.acorr[static_cast<size_t>(lag)] *= st.lag_window[static_cast<size_t>(lag)];
                    }

                    const icstdsp::cpx res = icstdsp::AudioAnalysis::lpdurbin(
                        st.lpc_a.data(), st.lpc_k.data(), st.acorr.data(), p);

                    if (!std::isfinite(res.re) || !std::isfinite(res.im) || res.re >= 1.0f || st.acorr[0] <= 1e-12f) {
                        std::fill(st.lpc_a.begin(), st.lpc_a.end(), 0.0);
                        st.lpc_a[0] = 1.0;
                        std::fill(st.lpc_k.begin(), st.lpc_k.end(), 0.0);
                        fill_neutral_lsf(st.lsf_f, p);
                        st.current_gain = 0.0;
                    }
                    else {
                        const double err_ratio = std::clamp(static_cast<double>(res.im), 0.0, 1.0);
                        const double gain      = std::sqrt(std::max(0.0, static_cast<double>(st.acorr[0]) * err_ratio / st.win_energy_sum));
                        st.current_gain        = std::isfinite(gain) ? gain : 0.0;

                        // Clamp reflection coefficients strictly inside (-0.995, 0.995)
                        for (int i = 0; i < p; ++i) {
                            const double ki = st.lpc_k[static_cast<size_t>(i)];
                            st.lpc_k[static_cast<size_t>(i)] = std::isfinite(ki) ? std::clamp(ki, -0.995, 0.995) : 0.0;
                        }

                        if (mode == k_mode_lsf) {
                            const bool ok = icstdsp::AudioAnalysis::lpctolsf(
                                st.lsf_f.data(), st.lpc_a.data(), p, k_lsf_grid, st.lsf_work.data());
                            if (ok && validate_lsf(st.lsf_f, p)) {
                                sanitize_lsf_inplace(st.lsf_f, p);
                                st.last_valid_lsf = st.lsf_f;
                            }
                            else {
                                st.lsf_f   = st.last_valid_lsf;
                                lsf_failed = true;
                            }
                        }
                    }
                }

                // Publish packet [gain, c0..c_{p-1}] non-blockingly to control thread queue
                {
                    std::unique_lock<std::mutex> plk(m_packet_mutex, std::try_to_lock);
                    if (plk.owns_lock()) {
                        m_shared_packet.len     = p + 1;
                        m_shared_packet.data[0] = st.current_gain;
                        if (mode == k_mode_lsf) {
                            for (int i = 0; i < p; ++i) {
                                m_shared_packet.data[static_cast<size_t>(i + 1)] = static_cast<double>(st.lsf_f[static_cast<size_t>(i)]);
                            }
                        }
                        else {
                            for (int i = 0; i < p; ++i) {
                                m_shared_packet.data[static_cast<size_t>(i + 1)] = st.lpc_k[static_cast<size_t>(i)];
                            }
                        }
                        if (lsf_failed) {
                            m_shared_packet.lsf_failed = true;
                        }
                        m_output_queue.set();
                    }
                }
            }
        }
    }
};

MIN_EXTERNAL(icst_lpc_analyze);
