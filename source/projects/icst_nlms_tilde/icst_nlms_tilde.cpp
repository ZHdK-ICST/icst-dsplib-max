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
constexpr int    k_default_order         = 64;
constexpr int    k_min_order             = 2;
constexpr int    k_max_order             = 1024;
constexpr double k_default_mu            = 0.1;
constexpr double k_min_mu                = 0.0;
constexpr double k_max_mu                = 2.0;
constexpr size_t k_min_scratch           = 4096;

struct nlms_state {
    int                taps { k_default_order };
    std::vector<float> h; // taps floats (nlms_order = taps - 1 -> h[0..nlms_order], oldest-first)
    std::vector<float> c; // taps - 1 floats (continuation delay line)
    std::vector<float> scratch_x;
    std::vector<float> scratch_y;
    std::vector<float> scratch_e;
};

std::unique_ptr<nlms_state> create_nlms_state(int taps, size_t scratch_len)
{
    const int n  = std::clamp(taps, k_min_order, k_max_order);
    const size_t s = std::max(k_min_scratch, scratch_len);
    auto st      = std::make_unique<nlms_state>();
    st->taps     = n;
    st->h.assign(static_cast<size_t>(n), 0.0f);
    st->c.assign(static_cast<size_t>(n - 1), 0.0f);
    st->scratch_x.assign(s, 0.0f);
    st->scratch_y.assign(s, 0.0f);
    st->scratch_e.assign(s, 0.0f);
    return st;
}

struct shared_dump {
    int                               len { 0 };
    std::array<float, k_max_order>    taps {};
};
} // namespace

class icst_nlms : public object<icst_nlms>, public vector_operator<>
{
  public:
    MIN_DESCRIPTION { "Real-time Normalized Least Mean Squares (NLMS) adaptive FIR filter for system identification, reference-based interference/echo cancellation, and Adaptive Line Enhancement (ALE). Note: icstdsp::AudioAnalysis::nlms computes e[n] = desired[n] - estimate[n]; outlet 1 outputs error e[n] and outlet 2 outputs estimate y_hat[n] = desired[n] - e[n]." };
    MIN_TAGS        { "audio, adaptive, filter, nlms, cancellation, dsp, icst" };
    MIN_AUTHOR      { "ICST, Zurich University of the Arts" };
    MIN_RELATED     { "icst_lpc_analyze~, icst_lpc_synth~, delay~" };

    inlet<>  m_in_ref   { this, "(signal) reference input x[n] (drives the adaptive FIR filter)" };
    inlet<>  m_in_des   { this, "(signal) desired input d[n] (target signal to match/cancel)" };
    outlet<> m_out_err  { this, "(signal) error / residual output e[n] = d[n] - y_hat[n]", "signal" };
    outlet<> m_out_est  { this, "(signal) estimate / filtered reference output y_hat[n]", "signal" };
    outlet<> m_out_taps { this, "(list) current FIR filter weights h[0..order-1] (delay 0..order-1) on dump" };

    icst_nlms()
    {
        const double sr       = vector_operator<>::samplerate();
        const double valid_sr = (std::isfinite(sr) && sr > 0.0) ? sr : k_default_samplerate_hz;
        m_samplerate_hz.store(valid_sr, std::memory_order_release);
        m_active_state = create_nlms_state(k_default_order, k_min_scratch);
        icst_max::post_startup_banner<icst_nlms>(cout, "icst_nlms~");
    }

    ~icst_nlms() override = default;

    // Read-only test helper returning the most recent dumped FIR weights in standard delay order [0..order-1]
    std::vector<double> last_dumped_weights()
    {
        std::lock_guard<std::mutex> lk(m_dump_mutex);
        std::vector<double> out(static_cast<size_t>(m_shared_dump.len), 0.0);
        for (int i = 0; i < m_shared_dump.len; ++i) {
            out[static_cast<size_t>(i)] = static_cast<double>(m_shared_dump.taps[static_cast<size_t>(i)]);
        }
        return out;
    }

  private:
    std::atomic<double> m_samplerate_hz   { k_default_samplerate_hz };
    std::atomic<long>   m_vector_size     { 64 };
    std::atomic<int>    m_order_val       { k_default_order };
    std::atomic<double> m_mu_val          { k_default_mu };
    std::atomic<bool>   m_freeze_val      { false };
    std::atomic<bool>   m_verbose_enabled { false };
    std::atomic<bool>   m_dump_requested  { false };

    std::mutex                  m_swap_mutex;
    std::unique_ptr<nlms_state> m_active_state;
    std::unique_ptr<nlms_state> m_pending_state;
    std::unique_ptr<nlms_state> m_retired_state;

    std::mutex  m_dump_mutex;
    shared_dump m_shared_dump;

    queue<> m_dump_queue {
        this,
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            int                            len = 0;
            std::array<float, k_max_order> copy {};
            {
                std::lock_guard<std::mutex> lk(m_dump_mutex);
                len  = m_shared_dump.len;
                copy = m_shared_dump.taps;
            }
            if (len > 0) {
                atoms out_atoms;
                out_atoms.reserve(static_cast<size_t>(len));
                for (int i = 0; i < len; ++i) {
                    out_atoms.push_back(static_cast<double>(copy[static_cast<size_t>(i)]));
                }
                m_out_taps.send(out_atoms);
            }
            return {};
        }
    };

    void schedule_state_reinit(int taps)
    {
        const size_t vs = static_cast<size_t>(std::max<long>(64, m_vector_size.load(std::memory_order_acquire)));
        auto next_state = create_nlms_state(taps, vs);
        std::unique_ptr<nlms_state> to_delete;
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
        description { "Number of adaptive FIR filter taps (clamped to [2, 1024])." },
        range { k_min_order, k_max_order },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                const int raw = args.empty() ? k_default_order : static_cast<int>(args[0]);
                const int val = std::clamp(raw, k_min_order, k_max_order);
                m_order_val.store(val, std::memory_order_release);
                schedule_state_reinit(val);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_nlms~",
                    "order = ", val);
                return { val };
            }
        }
    };

    attribute<number, threadsafe::yes> m_mu {
        this,
        "mu",
        k_default_mu,
        description { "Normalized adaptation step size in [0.0, 2.0] (default 0.1; 1.0 = fastest stable convergence; 0.0 = no adaptation)." },
        range { k_min_mu, k_max_mu },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                double val = args.empty() ? k_default_mu : static_cast<double>(args[0]);
                if (!std::isfinite(val)) {
                    val = k_default_mu;
                }
                val = std::clamp(val, k_min_mu, k_max_mu);
                m_mu_val.store(val, std::memory_order_release);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_nlms~",
                    "mu = ", val);
                return { val };
            }
        }
    };

    attribute<bool, threadsafe::yes> m_freeze {
        this,
        "freeze",
        false,
        description { "Freeze adaptive weight updates (passes mu = 0 while continuing to filter reference input)." },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                const bool val = !args.empty() && static_cast<bool>(args[0]);
                m_freeze_val.store(val, std::memory_order_release);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_nlms~",
                    "freeze = ", val ? 1 : 0);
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
                    icst_max::log_verbose(cout, true, "icst_nlms~", "verbose = 1");
                }
                return { val };
            }
        }
    };

    argument<int> m_order_arg {
        this,
        "order",
        "Optional number of adaptive FIR filter taps (default 64, clamped to [2, 1024]).",
        MIN_ARGUMENT_FUNCTION {
            m_order = static_cast<int>(arg);
        }
    };

    message<threadsafe::yes> clear {
        this,
        "clear",
        "Zero all adaptive FIR filter weights and internal delay line.",
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            schedule_state_reinit(m_order_val.load(std::memory_order_acquire));
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_nlms~",
                "clear (filter weights and delay line zeroed)");
            return {};
        }
    };

    message<threadsafe::yes> dump {
        this,
        "dump",
        "Output current FIR filter weights h[0..order-1] (delay 0..order-1) as a list on outlet 3.",
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            m_dump_requested.store(true, std::memory_order_release);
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
            icst_max::post_status(cout, "icst_nlms~",
                "order=", m_order_val.load(std::memory_order_acquire),
                " | mu=", m_mu_val.load(std::memory_order_acquire),
                " | freeze=", m_freeze_val.load(std::memory_order_acquire) ? 1 : 0,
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
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_nlms~",
                "dspsetup: sr=", sr, " Hz, vs=", vs);

            auto fresh_state = create_nlms_state(
                m_order_val.load(std::memory_order_acquire),
                static_cast<size_t>(vs));
            std::unique_ptr<nlms_state> old_active;
            std::unique_ptr<nlms_state> old_pending;
            std::unique_ptr<nlms_state> old_retired;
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
        if (input.channel_count() < 2 || output.channel_count() < 2 || num_frames <= 0) {
            return;
        }

        double* out_err = output.samples(0);
        double* out_est = output.samples(1);

        {
            std::unique_lock<std::mutex> lock(m_swap_mutex, std::try_to_lock);
            if (lock.owns_lock() && m_pending_state && !m_retired_state) {
                m_retired_state = std::move(m_active_state);
                m_active_state  = std::move(m_pending_state);
            }
        }

        if (!m_active_state) {
            std::fill_n(out_err, num_frames, 0.0);
            std::fill_n(out_est, num_frames, 0.0);
            return;
        }

        nlms_state&   st     = *m_active_state;
        const double* in_ref = input.samples(0);
        const double* in_des = input.samples(1);
        const bool    frozen = m_freeze_val.load(std::memory_order_acquire);
        const float   eff_mu = frozen ? 0.0f : static_cast<float>(m_mu_val.load(std::memory_order_acquire));
        const int     taps   = st.taps;
        const int     nlms_o = taps - 1; // AudioAnalysis::nlms uses h[0..nlms_o] = taps elements

        const long chunk_max = static_cast<long>(st.scratch_x.size());
        long       processed = 0;

        while (processed < num_frames) {
            const long chunk = std::min(num_frames - processed, chunk_max);

            // Copy host inputs to float scratch (never mutate host buffers)
            for (long i = 0; i < chunk; ++i) {
                const double xr = in_ref[processed + i];
                const double yd = in_des[processed + i];
                st.scratch_x[static_cast<size_t>(i)] = std::isfinite(xr) ? static_cast<float>(xr) : 0.0f;
                st.scratch_y[static_cast<size_t>(i)] = std::isfinite(yd) ? static_cast<float>(yd) : 0.0f;
            }

            // icstdsp::AudioAnalysis::nlms computes e[i] = y[i] - y_hat[i]
            icstdsp::AudioAnalysis::nlms(
                st.scratch_e.data(),
                st.scratch_x.data(),
                st.scratch_y.data(),
                st.h.data(),
                st.c.data(),
                static_cast<int>(chunk),
                nlms_o,
                eff_mu);

            bool non_finite = false;
            for (long i = 0; i < chunk; ++i) {
                const float ef = st.scratch_e[static_cast<size_t>(i)];
                if (!std::isfinite(ef)) {
                    non_finite = true;
                    break;
                }
            }

            if (non_finite) {
                std::fill(st.h.begin(), st.h.end(), 0.0f);
                std::fill(st.c.begin(), st.c.end(), 0.0f);
                std::fill_n(out_err + processed, chunk, 0.0);
                std::fill_n(out_est + processed, chunk, 0.0);
            }
            else {
                for (long i = 0; i < chunk; ++i) {
                    const double err = static_cast<double>(st.scratch_e[static_cast<size_t>(i)]);
                    const double des = static_cast<double>(st.scratch_y[static_cast<size_t>(i)]);
                    out_err[processed + i] = err;
                    out_est[processed + i] = des - err; // y_hat = desired - (desired - y_hat)
                }
            }

            processed += chunk;
        }

        // Handle dump request non-blockingly (reverse internal oldest-first h[] into standard delay order [0..taps-1])
        if (m_dump_requested.exchange(false, std::memory_order_acq_rel)) {
            std::unique_lock<std::mutex> dlk(m_dump_mutex, std::try_to_lock);
            if (dlk.owns_lock()) {
                m_shared_dump.len = taps;
                for (int d = 0; d < taps; ++d) {
                    const float w = st.h[static_cast<size_t>(taps - 1 - d)];
                    m_shared_dump.taps[static_cast<size_t>(d)] = std::isfinite(w) ? w : 0.0f;
                }
                m_dump_queue.set();
            }
            else {
                // Retry on next vector if control thread currently holds m_dump_mutex
                m_dump_requested.store(true, std::memory_order_release);
            }
        }
    }
};

MIN_EXTERNAL(icst_nlms);
