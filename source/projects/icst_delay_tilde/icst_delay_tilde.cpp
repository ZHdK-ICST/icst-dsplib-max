/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min.h"
#include "icst_max_common.h"
#include "Common.h"
#include "AudioSynth.h"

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
constexpr double k_default_delay_ms      = 100.0;
constexpr double k_default_maxdelay_ms   = 1000.0;
constexpr double k_min_maxdelay_ms       = 1.0;
constexpr double k_max_maxdelay_ms       = 60000.0;
constexpr size_t k_min_scratch_frames    = 4096;

int ms_to_int_samples(double ms, double samplerate_hz, int max_samples)
{
    if (!std::isfinite(ms) || ms <= 0.0) {
        return 0;
    }
    const long rounded = std::lround(ms * samplerate_hz * 0.001);
    return static_cast<int>(std::clamp<long>(rounded, 0L, static_cast<long>(max_samples)));
}

std::unique_ptr<icstdsp::Delay> create_delay(double maxdelay_ms, double samplerate_hz, double zlevel)
{
    const double sr          = (std::isfinite(samplerate_hz) && samplerate_hz > 0.0) ? samplerate_hz : k_default_samplerate_hz;
    const double max_ms      = std::clamp(maxdelay_ms, k_min_maxdelay_ms, k_max_maxdelay_ms);
    const double z           = std::isfinite(zlevel) ? std::clamp(zlevel, 0.0, 1.0) : 1.0;
    const int    max_samples = std::max(1, static_cast<int>(std::ceil(max_ms * sr * 0.001)));
    return std::make_unique<icstdsp::Delay>(max_samples, static_cast<float>(sr), static_cast<float>(z));
}
} // namespace

class icst_delay : public object<icst_delay>, public vector_operator<>
{
  public:
    MIN_DESCRIPTION { "Integer-sample delay line with clickless, Doppler-free 3-stage switching (20 ms fade to zlevel * dry, refill wait, 20 ms fade to new delay)." };
    MIN_TAGS        { "audio, delay, dsp, icst" };
    MIN_AUTHOR      { "ICST, Zurich University of the Arts" };
    MIN_RELATED     { "icst_vdelay~, delay~, tapin~, tapout~" };

    inlet<>  m_in_sig   { this, "(signal) audio input" };
    inlet<>  m_in_delay { this, "(float/int) discrete delay time in ms" };
    outlet<> m_out      { this, "(signal) delayed audio output", "signal" };

    icst_delay()
        : m_scratch_in(k_min_scratch_frames, 0.0f)
        , m_scratch_out(k_min_scratch_frames, 0.0f)
    {
        const double sr       = vector_operator<>::samplerate();
        const double valid_sr = (std::isfinite(sr) && sr > 0.0) ? sr : k_default_samplerate_hz;
        m_samplerate_hz.store(valid_sr, std::memory_order_release);
        m_active_delay = create_delay(k_default_maxdelay_ms, valid_sr, 1.0);
        icst_max::post_startup_banner<icst_delay>(cout, "icst_delay~");
    }

    ~icst_delay() override = default;

  private:
    std::atomic<double> m_samplerate_hz   { k_default_samplerate_hz };
    std::atomic<long>   m_vector_size     { 64 };
    std::atomic<double> m_delay_ms        { k_default_delay_ms };
    std::atomic<double> m_maxdelay_ms     { k_default_maxdelay_ms };
    std::atomic<double> m_zlevel_val      { 1.0 };
    std::atomic<bool>   m_verbose_enabled { false };

    std::mutex                      m_swap_mutex;
    std::unique_ptr<icstdsp::Delay> m_active_delay;
    std::unique_ptr<icstdsp::Delay> m_pending_delay;
    std::unique_ptr<icstdsp::Delay> m_retired_delay;
    int                             m_last_delay_samples { -1 };

    std::vector<float> m_scratch_in;
    std::vector<float> m_scratch_out;

    void schedule_delay_reinit(double maxdelay_ms)
    {
        const double sr     = m_samplerate_hz.load(std::memory_order_acquire);
        const double zlevel = m_zlevel_val.load(std::memory_order_acquire);
        auto next_delay     = create_delay(maxdelay_ms, sr, zlevel);
        std::unique_ptr<icstdsp::Delay> to_delete;
        {
            std::lock_guard<std::mutex> lock(m_swap_mutex);
            to_delete       = std::move(m_retired_delay);
            m_pending_delay = std::move(next_delay);
        }
    }

  public:
    attribute<number, threadsafe::yes> m_maxdelay {
        this,
        "maxdelay",
        k_default_maxdelay_ms,
        description { "Maximum delay time in milliseconds (clamped to [1.0, 60000.0])." },
        range { k_min_maxdelay_ms, k_max_maxdelay_ms },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                double val = args.empty() ? k_default_maxdelay_ms : static_cast<double>(args[0]);
                if (!std::isfinite(val)) {
                    val = k_default_maxdelay_ms;
                }
                val = std::clamp(val, k_min_maxdelay_ms, k_max_maxdelay_ms);
                m_maxdelay_ms.store(val, std::memory_order_release);
                if (m_delay_ms.load(std::memory_order_acquire) > val) {
                    m_delay_ms.store(val, std::memory_order_release);
                }
                schedule_delay_reinit(val);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_delay~",
                    "maxdelay = ", val, " ms");
                return { val };
            }
        }
    };

    attribute<number, threadsafe::yes> m_delay {
        this,
        "delay",
        k_default_delay_ms,
        description { "Discrete delay time in milliseconds (clamped to [0.0, maxdelay])." },
        range { 0.0, k_max_maxdelay_ms },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                const double max_ms = m_maxdelay_ms.load(std::memory_order_acquire);
                double val          = args.empty() ? 0.0 : static_cast<double>(args[0]);
                if (!std::isfinite(val)) {
                    val = 0.0;
                }
                val = std::clamp(val, 0.0, max_ms);
                m_delay_ms.store(val, std::memory_order_release);
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_delay~",
                    "delay = ", val, " ms");
                return { val };
            }
        }
    };

    attribute<number, threadsafe::yes> m_zlevel {
        this,
        "zlevel",
        1.0,
        description { "Dry-thru gain during the 3-stage delay-time transition (0.0 = mute during refill wait, 1.0 = full dry signal; clamped to [0.0, 1.0])." },
        range { 0.0, 1.0 },
        setter {
            MIN_FUNCTION {
                (void)inlet;
                double val = args.empty() ? 1.0 : static_cast<double>(args[0]);
                if (!std::isfinite(val)) {
                    val = 1.0;
                }
                val = std::clamp(val, 0.0, 1.0);
                m_zlevel_val.store(val, std::memory_order_release);
                schedule_delay_reinit(m_maxdelay_ms.load(std::memory_order_acquire));
                icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_delay~",
                    "zlevel = ", val);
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
                    icst_max::log_verbose(cout, true, "icst_delay~", "verbose = 1");
                }
                return { val };
            }
        }
    };

    argument<number> m_maxdelay_arg {
        this,
        "maxdelay",
        "Optional maximum delay time in milliseconds (default 1000.0, clamped to [1.0, 60000.0]).",
        MIN_ARGUMENT_FUNCTION {
            m_maxdelay = static_cast<double>(arg);
        }
    };

    message<threadsafe::yes> number_msg {
        this,
        "number",
        "Set discrete delay time in milliseconds via inlet 2.",
        MIN_FUNCTION {
            if (inlet == 1 && !args.empty()) {
                m_delay = static_cast<double>(args[0]);
            }
            return {};
        }
    };

    message<threadsafe::yes> int_msg {
        this,
        "integer",
        "Set discrete delay time in milliseconds via inlet 2.",
        MIN_FUNCTION {
            if (inlet == 1 && !args.empty()) {
                m_delay = static_cast<double>(args[0]);
            }
            return {};
        }
    };

    message<threadsafe::yes> clear {
        this,
        "clear",
        "Clear the internal delay buffer to zero.",
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            schedule_delay_reinit(m_maxdelay_ms.load(std::memory_order_acquire));
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_delay~",
                "clear (delay buffer zeroed)");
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
            icst_max::post_status(cout, "icst_delay~",
                "delay=", m_delay_ms.load(std::memory_order_acquire), " ms",
                " | maxdelay=", m_maxdelay_ms.load(std::memory_order_acquire), " ms",
                " | zlevel=", m_zlevel_val.load(std::memory_order_acquire),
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
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_delay~",
                "dspsetup: sr=", sr, " Hz, vs=", vs);

            const size_t required_scratch = std::max<size_t>(static_cast<size_t>(vs), k_min_scratch_frames);
            if (m_scratch_in.size() < required_scratch) {
                m_scratch_in.assign(required_scratch, 0.0f);
                m_scratch_out.assign(required_scratch, 0.0f);
            }

            auto fresh_delay = create_delay(
                m_maxdelay_ms.load(std::memory_order_acquire),
                sr,
                m_zlevel_val.load(std::memory_order_acquire));
            std::unique_ptr<icstdsp::Delay> old_active;
            std::unique_ptr<icstdsp::Delay> old_pending;
            std::unique_ptr<icstdsp::Delay> old_retired;
            {
                std::lock_guard<std::mutex> lock(m_swap_mutex);
                old_active           = std::move(m_active_delay);
                old_pending          = std::move(m_pending_delay);
                old_retired          = std::move(m_retired_delay);
                m_active_delay       = std::move(fresh_delay);
                m_last_delay_samples = -1;
            }
            return {};
        }
    };

    void operator()(audio_bundle input, audio_bundle output) override
    {
        const long num_frames = input.frame_count();
        if (output.channel_count() < 1 || num_frames <= 0) {
            return;
        }
        if (input.channel_count() < 1) {
            output.clear();
            return;
        }

        // Non-blocking swap if a fresh Delay instance is pending from maxdelay/clear.
        {
            std::unique_lock<std::mutex> lock(m_swap_mutex, std::try_to_lock);
            if (lock.owns_lock() && m_pending_delay && !m_retired_delay) {
                m_retired_delay      = std::move(m_active_delay);
                m_active_delay       = std::move(m_pending_delay);
                m_last_delay_samples = -1;
            }
        }

        const double* in_sig  = input.samples(0);
        double*       out_sig = output.samples(0);

        if (!m_active_delay) {
            std::fill(out_sig, out_sig + num_frames, 0.0);
            return;
        }

        const double sr          = m_samplerate_hz.load(std::memory_order_acquire);
        const double max_ms      = m_maxdelay_ms.load(std::memory_order_acquire);
        const int    max_samples = std::max(1, static_cast<int>(std::ceil(max_ms * sr * 0.001)));
        const double d_ms        = std::clamp(m_delay_ms.load(std::memory_order_acquire), 0.0, max_ms);
        const int    target_smp  = ms_to_int_samples(d_ms, sr, max_samples);

        if (target_smp != m_last_delay_samples) {
            m_active_delay->SetType(target_smp);
            m_last_delay_samples = target_smp;
        }

        const size_t total_frames = static_cast<size_t>(num_frames);
        const size_t scratch_cap  = m_scratch_in.size();
        size_t       offset       = 0;

        while (offset < total_frames) {
            const size_t chunk_n = std::min(total_frames - offset, scratch_cap);

            for (size_t i = 0; i < chunk_n; ++i) {
                m_scratch_in[i] = static_cast<float>(in_sig[offset + i]);
            }

            m_active_delay->Update(m_scratch_in.data(), m_scratch_out.data(), static_cast<int>(chunk_n));

            for (size_t i = 0; i < chunk_n; ++i) {
                out_sig[offset + i] = static_cast<double>(m_scratch_out[i]);
            }

            offset += chunk_n;
        }
    }
};

MIN_EXTERNAL(icst_delay);
