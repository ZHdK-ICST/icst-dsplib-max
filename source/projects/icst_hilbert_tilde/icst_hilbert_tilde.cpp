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
#include <vector>

using namespace c74::min;

namespace {
constexpr double k_default_samplerate_hz = 48000.0;
constexpr size_t k_min_scratch_frames    = 4096;
} // namespace

class icst_hilbert : public object<icst_hilbert>, public vector_operator<>
{
  public:
    MIN_DESCRIPTION { "Wideband 90-degree phase-splitting Hilbert transformer (< 0.017 deg quadrature error down to ~0.00015 fs, ~76 dB image rejection). Outlet 2 (Q) leads Outlet 1 (I) by +90 deg to match native Max hilbert~ (upper sideband = I*cos + Q*sin)." };
    MIN_TAGS        { "audio, filter, phase, hilbert, dsp, icst" };
    MIN_AUTHOR      { "ICST, Zurich University of the Arts" };
    MIN_RELATED     { "hilbert~, freqshift~" };

    inlet<>  m_in_sig { this, "(signal) audio input" };
    outlet<> m_out_i  { this, "(signal) real / in-phase (I) output", "signal" };
    outlet<> m_out_q  { this, "(signal) imaginary / quadrature (Q, +90 deg lead, matches Max hilbert~)", "signal" };

    icst_hilbert()
        : m_scratch_in(k_min_scratch_frames, 0.0f)
        , m_scratch_re(k_min_scratch_frames, 0.0f)
        , m_scratch_im(k_min_scratch_frames, 0.0f)
    {
        const double sr       = vector_operator<>::samplerate();
        const double valid_sr = (std::isfinite(sr) && sr > 0.0) ? sr : k_default_samplerate_hz;
        m_samplerate_hz.store(valid_sr, std::memory_order_release);
        icst_max::post_startup_banner<icst_hilbert>(cout, "icst_hilbert~");
    }

    ~icst_hilbert() override = default;

  private:
    std::atomic<double> m_samplerate_hz   { k_default_samplerate_hz };
    std::atomic<long>   m_vector_size     { 64 };
    std::atomic<bool>   m_verbose_enabled { false };
    std::atomic<bool>   m_clear_requested { false };

    icstdsp::Hilbert   m_hilbert;
    std::vector<float> m_scratch_in;
    std::vector<float> m_scratch_re;
    std::vector<float> m_scratch_im;

  public:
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
                    icst_max::log_verbose(cout, true, "icst_hilbert~", "verbose = 1");
                }
                return { val };
            }
        }
    };

    message<threadsafe::yes> clear {
        this,
        "clear",
        "Reset internal allpass filter states to zero.",
        MIN_FUNCTION {
            (void)args;
            (void)inlet;
            m_clear_requested.store(true, std::memory_order_release);
            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_hilbert~",
                "clear (filter state reset requested)");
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
            icst_max::post_status(cout, "icst_hilbert~",
                "sr=", m_samplerate_hz.load(std::memory_order_acquire), " Hz",
                " | vs=", m_vector_size.load(std::memory_order_acquire),
                " | verbose=", (m_verbose_enabled.load(std::memory_order_acquire) ? 1 : 0));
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

            const size_t required_scratch = std::max<size_t>(static_cast<size_t>(vs), k_min_scratch_frames);
            if (m_scratch_in.size() < required_scratch) {
                m_scratch_in.assign(required_scratch, 0.0f);
                m_scratch_re.assign(required_scratch, 0.0f);
                m_scratch_im.assign(required_scratch, 0.0f);
            }

            m_hilbert = icstdsp::Hilbert();
            m_clear_requested.store(false, std::memory_order_release);

            icst_max::log_verbose(cout, m_verbose_enabled.load(std::memory_order_acquire), "icst_hilbert~",
                "dspsetup: sr=", sr, " Hz, vs=", vs);
            return {};
        }
    };

    void operator()(audio_bundle input, audio_bundle output) override
    {
        const long num_frames = input.frame_count();
        if (output.channel_count() < 2 || num_frames <= 0) {
            return;
        }
        if (input.channel_count() < 1) {
            output.clear();
            return;
        }

        if (m_clear_requested.exchange(false, std::memory_order_acq_rel)) {
            m_hilbert = icstdsp::Hilbert();
        }

        const double* in_sig = input.samples(0);
        double*       out_i  = output.samples(0);
        double*       out_q  = output.samples(1);

        const size_t total_frames = static_cast<size_t>(num_frames);
        const size_t scratch_cap  = m_scratch_in.size();
        size_t       offset       = 0;

        while (offset < total_frames) {
            const size_t chunk_n = std::min(total_frames - offset, scratch_cap);

            for (size_t i = 0; i < chunk_n; ++i) {
                m_scratch_in[i] = static_cast<float>(in_sig[offset + i]);
            }

            // Hilbert::Update(in, out1, out2, samples): out2 leads out1 by +90 degrees.
            // Map out1 -> I (outlet 0) and out2 -> Q (outlet 1) so Q leads I by +90 deg,
            // matching native Max hilbert~ (for I = cos(wt), Q = -sin(wt), USB = I*cos + Q*sin).
            m_hilbert.Update(
                m_scratch_in.data(),
                m_scratch_re.data(),
                m_scratch_im.data(),
                static_cast<int>(chunk_n));

            for (size_t i = 0; i < chunk_n; ++i) {
                out_i[offset + i] = static_cast<double>(m_scratch_re[i]);
                out_q[offset + i] = static_cast<double>(m_scratch_im[i]);
            }

            offset += chunk_n;
        }
    }
};

MIN_EXTERNAL(icst_hilbert);
