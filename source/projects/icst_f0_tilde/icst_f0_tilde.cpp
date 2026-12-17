/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min.h"
#include "icst_max_common.h"
#include "Common.h"
#include "AudioAnalysis.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <memory>
#include <mutex>
#include <vector>

using namespace c74::min;

namespace {
constexpr double k_default_samplerate_hz = 48000.0;
constexpr int    k_default_framesize     = 1024;
constexpr int    k_min_framesize         = 128;
constexpr int    k_max_framesize         = 16384;
constexpr int    k_default_hopsize       = 256;
constexpr int    k_min_hopsize           = 32;

struct f0_state {
    int                framesize { k_default_framesize };
    std::vector<float> ring;
    std::vector<float> frame;
    std::vector<float> work;
    int                write_pos { 0 };
    int                hop_counter { 0 };
};

std::unique_ptr<f0_state> create_f0_state(int framesize)
{
    const int n  = std::clamp(framesize, k_min_framesize, k_max_framesize);
    const int ws = std::max(1, icstdsp::AudioAnalysis::fundamental_worksize(n));
    auto st      = std::make_unique<f0_state>();
    st->framesize = n;
    st->ring.assign(static_cast<size_t>(n), 0.0f);
    st->frame.assign(static_cast<size_t>(n), 0.0f);
    st->work.assign(static_cast<size_t>(ws), 0.0f);
    st->write_pos   = 0;
    st->hop_counter = 0;
    return st;
}
} // namespace

class icst_f0 : public object<icst_f0>, public vector_operator<>
{
  public:
    MIN_DESCRIPTION { "Real-time fundamental frequency (pitch) and tonality tracker supporting four autocorrelation-based estimators (McLeod/Wyvill, Cauchy-Schwarz, biased Cauchy-Schwarz, and YIN)." };
    MIN_TAGS        { "audio, analysis, pitch, f0, dsp, icst" };
    MIN_AUTHOR      { "ICST, Zurich University of the Arts" };
    MIN_RELATED     { "fzero~, sigmund~, pitch~" };

    inlet<>  m_in_sig       { this, "(signal) audio input" };
    outlet<> m_out_f0       { this, "(float) fundamental frequency in Hz (0.0 when unvoiced/silent or below threshold)" };
    outlet<> m_out_tonality { this, "(float) tonality / confidence score (0.0 .. 1.0)" };

    icst_f0()
    {
        const double sr       = vector_operator<>::samplerate();
        const double valid_sr = (std::isfinite(sr) && sr > 0.0) ? sr : k_default_samplerate_hz;
        m_samplerate_hz.store(valid_sr, std::memory_order_release);
        m_active_state = create_f0_state(k_default_framesize);
        icst_max::post_startup_banner<icst_f0>(cout, "icst_f0~");
    }

    ~icst_f0() override = default;

    double last_f0_hz() const
    {
        return m_last_f0_hz.load(std::memory_order_acquire);
    }

    double last_tonality() const
    {
        return m_last_tonality.load(std::memory_order_acquire);
    }

    int method_type() const
    {
        return m_method_type.load(std::memory_order_acquire);
    }

  private:
    std::atomic<double> m_samplerate_hz   { k_default_samplerate_hz };
    std::atomic<long>   m_vector_size     { 64 };
    std::atomic<int>    m_framesize_val   { k_default_framesize };
    std::atomic<int>    m_hopsize_val     { k_default_hopsize };
    std::atomic<int>    m_method_type     { 3 }; // default: yin
    std::atomic<double> m_threshold_val   { 0.0 };
    std::atomic<bool>   m_verbose_enabled { false };

    std::atomic<double> m_last_f0_hz    { 0.0 };
    std::atomic<double> m_last_tonality { 0.0 };

    std::mutex                m_swap_mutex;
    std::unique_ptr<f0_state> m_active_state;
    std::unique_ptr<f0_state> m_pending_state;
    std::unique_ptr<f0_state> m_retired_state;

    queue<> m_output_queue {
        this,
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            const double tonality = m_last_tonality.load(std::memory_order_acquire);
            const double f0_hz    = m_last_f0_hz.load(std::memory_order_acquire);
            m_out_tonality.send(tonality);
            m_out_f0.send(f0_hz);
            return {};
        }
    };

    void schedule_state_reinit(int framesize)
    {
        auto next_state = create_f0_state(framesize);
        std::unique_ptr<f0_state> to_delete;
        {
            std::lock_guard<std::mutex> lock(m_swap_mutex);
            to_delete       = std::move(m_retired_state);
            m_pending_state = std::move(next_state);
        }
    }

  public:
    attribute<symbol, threadsafe::yes> m_method {
        this,
        "method",
        "yin",
        description { "Pitch estimation algorithm: mcleod (0), cs (1), cs_biased (2), yin (3, default)." },
        range { "mcleod", "cs", "cs_biased", "yin" },
        style::enum_symbol,
        setter {
            MIN_FUNCTION {
                (void)inlet;
                static constexpr const char* k_names[4] = { "mcleod", "cs", "cs_biased", "yin" };
                int idx = 3; // default: yin
                if (!args.empty()) {
                    // Handle both direct atoms ("yin", 3) and Max "symbol yin" pairs (e.g. from live.tab/umenu outlet 1 -> prepend method).
                    const size_t val_idx = (args.size() >= 2 && args[0].a_type == c74::max::A_SYM && symbol(args[0]) == "symbol") ? 1 : 0;
                    const atom&  val     = args[val_idx];

                    if (val.a_type == c74::max::A_LONG || val.a_type == c74::max::A_FLOAT) {
                        idx = std::clamp(static_cast<int>(val), 0, 3);
                    }
                    else {
                        const symbol s = val;
                        if (s == "mcleod") {
                            idx = 0;
                        }
                        else if (s == "cs") {
                            idx = 1;
                        }
                        else if (s == "cs_biased") {
                            idx = 2;
                        }
                        else if (s == "yin") {
                            idx = 3;
                        }
                    }
                }
                m_method_type.store(idx, std::memory_order_release);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_f0~",
                    "method = ", k_names[idx], " (", idx, ")");
                return { symbol(k_names[idx]) };
            }
        }
    };

    attribute<int, threadsafe::yes> m_framesize {
        this,
        "framesize",
        k_default_framesize,
        description { "Analysis frame size in samples (clamped to [128, 16384])." },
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
                schedule_state_reinit(val);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_f0~",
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
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_f0~",
                    "hopsize = ", val);
                return { val };
            }
        }
    };

    attribute<number, threadsafe::yes> m_threshold {
        this,
        "threshold",
        0.0,
        description { "Tonality gating threshold in [0.0, 1.0]. When tonality < threshold, outputs f0 = 0.0." },
        range { 0.0, 1.0 },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                double val = args.empty() ? 0.0 : static_cast<double>(args[0]);
                if (!std::isfinite(val)) {
                    val = 0.0;
                }
                val = std::clamp(val, 0.0, 1.0);
                m_threshold_val.store(val, std::memory_order_release);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_f0~",
                    "threshold = ", val);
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
                    icst_max::log_verbose(cout, true, "icst_f0~", "verbose = 1");
                }
                return { val };
            }
        }
    };

    argument<int> m_framesize_arg {
        this,
        "framesize",
        "Optional analysis frame size in samples (default 1024, clamped to [128, 16384]).",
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

    message<threadsafe::yes> status {
        this,
        "status",
        "Print current parameter and DSP state summary to the Max Console.",
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            static constexpr const char* k_names[4] = { "mcleod", "cs", "cs_biased", "yin" };
            const int idx = std::clamp(m_method_type.load(std::memory_order_acquire), 0, 3);
            icst_max::post_status(cout, "icst_f0~",
                "method=", k_names[idx],
                " | framesize=", m_framesize_val.load(std::memory_order_acquire),
                " | hopsize=", m_hopsize_val.load(std::memory_order_acquire),
                " | threshold=", m_threshold_val.load(std::memory_order_acquire),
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
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_f0~",
                "dspsetup: sr=", sr, " Hz, vs=", vs);

            auto fresh_state = create_f0_state(m_framesize_val.load(std::memory_order_acquire));
            std::unique_ptr<f0_state> old_active;
            std::unique_ptr<f0_state> old_pending;
            std::unique_ptr<f0_state> old_retired;
            {
                std::lock_guard<std::mutex> lock(m_swap_mutex);
                old_active      = std::move(m_active_state);
                old_pending     = std::move(m_pending_state);
                old_retired     = std::move(m_retired_state);
                m_active_state  = std::move(fresh_state);
            }
            return {};
        }
    };

    void operator()(audio_bundle input, audio_bundle output) override
    {
        (void)output;
        const long num_frames = input.frame_count();
        if (input.channel_count() < 1 || num_frames <= 0) {
            return;
        }

        // Non-blocking swap if framesize was changed on the message thread.
        {
            std::unique_lock<std::mutex> lock(m_swap_mutex, std::try_to_lock);
            if (lock.owns_lock() && m_pending_state && !m_retired_state) {
                m_retired_state = std::move(m_active_state);
                m_active_state  = std::move(m_pending_state);
            }
        }

        if (!m_active_state) {
            return;
        }

        const double* in_sig      = input.samples(0);
        const double  sr          = m_samplerate_hz.load(std::memory_order_acquire);
        const int     method_type = m_method_type.load(std::memory_order_acquire);
        const double  thresh      = m_threshold_val.load(std::memory_order_acquire);
        const int     n           = m_active_state->framesize;
        const int     hop         = std::clamp(m_hopsize_val.load(std::memory_order_acquire), k_min_hopsize, n);

        f0_state& st = *m_active_state;

        for (long i = 0; i < num_frames; ++i) {
            st.ring[static_cast<size_t>(st.write_pos)] = static_cast<float>(in_sig[i]);
            st.write_pos = (st.write_pos + 1) % n;
            ++st.hop_counter;

            if (st.hop_counter >= hop) {
                st.hop_counter = 0;

                // Unwrap circular buffer chronologically into st.frame
                const int tail = n - st.write_pos;
                std::copy_n(st.ring.data() + st.write_pos, static_cast<size_t>(tail), st.frame.data());
                if (st.write_pos > 0) {
                    std::copy_n(st.ring.data(), static_cast<size_t>(st.write_pos), st.frame.data() + tail);
                }

                const icstdsp::cpx res = icstdsp::AudioAnalysis::fundamental(
                    st.frame.data(), n, method_type, st.work.data());

                const double tonality = std::isfinite(res.im)
                                            ? std::clamp(static_cast<double>(res.im), 0.0, 1.0)
                                            : 0.0;
                double f0_hz = (std::isfinite(res.re) && res.re > 0.0f)
                                   ? static_cast<double>(res.re) * sr
                                   : 0.0;
                if (tonality < thresh) {
                    f0_hz = 0.0;
                }

                m_last_tonality.store(tonality, std::memory_order_release);
                m_last_f0_hz.store(f0_hz, std::memory_order_release);
                m_output_queue.set();
            }
        }
    }
};

MIN_EXTERNAL(icst_f0);
