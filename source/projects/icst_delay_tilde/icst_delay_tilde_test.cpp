/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min_unittest.h"
#include "icst_delay_tilde.cpp"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {

void ensure_class_registered()
{
    static const bool registered = []() {
        ext_main(nullptr);
        return true;
    }();
    (void)registered;
}

std::vector<double> process_blocks(
    icst_delay&                obj,
    const std::vector<double>& sig_in,
    size_t                     block_size)
{
    std::vector<double> sig_out(sig_in.size(), 0.0);
    std::vector<double> in0(block_size, 0.0);
    std::vector<double> out0(block_size, 0.0);

    size_t offset = 0;
    while (offset < sig_in.size()) {
        const size_t n = std::min(block_size, sig_in.size() - offset);
        std::copy_n(sig_in.data() + offset, n, in0.data());

        double* in_ptrs[1]  = { in0.data() };
        double* out_ptrs[1] = { out0.data() };

        audio_bundle input(in_ptrs, 1, static_cast<long>(n));
        audio_bundle output(out_ptrs, 1, static_cast<long>(n));
        obj(input, output);

        std::copy_n(out0.data(), n, sig_out.data() + offset);
        offset += n;
    }
    return sig_out;
}

size_t find_peak_index(const std::vector<double>& buf)
{
    size_t best_idx = 0;
    double best_val = -1.0;
    for (size_t i = 0; i < buf.size(); ++i) {
        const double mag = std::abs(buf[i]);
        if (mag > best_val) {
            best_val = mag;
            best_idx = i;
        }
    }
    return best_idx;
}

bool all_finite(const std::vector<double>& buf)
{
    for (double v : buf) {
        if (!std::isfinite(v)) {
            return false;
        }
    }
    return true;
}

// icstdsp::Delay crossfade transition takes 20 ms fade-out + target_samples + 20 ms fade-in.
size_t settle_samples(double delay_ms, double sr)
{
    return static_cast<size_t>(std::ceil((delay_ms + 60.0) * 0.001 * sr));
}

} // namespace

SCENARIO("icst_delay~ integer delay accuracy and clickless crossfade behavior")
{
    ensure_class_registered();

    GIVEN("an icst_delay~ instance configured at 48 kHz")
    {
        test_wrapper<icst_delay> an_instance;
        icst_delay&              obj = an_instance;
        obj.dspsetup({ 48000.0, 64 });

        WHEN("delay is set to 10.0 ms (480 samples) and settled")
        {
            obj.m_delay = 10.0;
            std::vector<double> warmup(settle_samples(10.0, 48000.0), 0.0);
            process_blocks(obj, warmup, 64);

            std::vector<double> impulse(768, 0.0);
            impulse[0] = 1.0;
            auto out   = process_blocks(obj, impulse, 64);

            THEN("the impulse appears at exact sample 480 with unity amplitude")
            {
                REQUIRE(all_finite(out));
                REQUIRE(find_peak_index(out) == 480);
                REQUIRE(out[480] == Approx(1.0).margin(1e-6));
            }
        }

        WHEN("jumping delay time from 10.0 ms to 50.0 ms during a continuous sine wave")
        {
            constexpr double sr   = 48000.0;
            constexpr double freq = 440.0;
            constexpr double two_pi = 2.0 * 3.14159265358979323846;

            obj.m_delay = 10.0;
            const size_t n_warm = settle_samples(10.0, sr);
            std::vector<double> s_warm(n_warm, 0.0);
            for (size_t i = 0; i < n_warm; ++i) {
                s_warm[i] = 0.5 * std::sin(two_pi * freq * static_cast<double>(i) / sr);
            }
            process_blocks(obj, s_warm, 64);

            // Jump instantaneously from 10 ms to 50 ms
            obj.m_delay = 50.0;
            const size_t n_trans = settle_samples(50.0, sr);
            std::vector<double> s_trans(n_trans, 0.0);
            for (size_t i = 0; i < n_trans; ++i) {
                s_trans[i] = 0.5 * std::sin(two_pi * freq * static_cast<double>(n_warm + i) / sr);
            }
            auto out = process_blocks(obj, s_trans, 64);

            THEN("the 20 ms crossfade transition is finite, bounded, and free of large click steps")
            {
                REQUIRE(all_finite(out));
                double max_diff = 0.0;
                for (size_t i = 0; i < out.size(); ++i) {
                    REQUIRE(std::abs(out[i]) <= 1.05);
                    if (i > 0) {
                        max_diff = std::max(max_diff, std::abs(out[i] - out[i - 1]));
                    }
                }
                // A 440 Hz sine of amplitude 0.5 has max sample-to-sample step ~0.029;
                // a clickless crossfade stays far below a discontinuous jump (~1.0).
                REQUIRE(max_diff < 0.1);
            }
        }

        WHEN("sample rate changes via dspsetup")
        {
            obj.m_delay = 10.0;

            obj.dspsetup({ 96000.0, 64 });
            std::vector<double> warmup_96k(settle_samples(10.0, 96000.0), 0.0);
            process_blocks(obj, warmup_96k, 64);

            std::vector<double> impulse_96k(1280, 0.0);
            impulse_96k[0] = 1.0;
            auto out_96k   = process_blocks(obj, impulse_96k, 64);
            REQUIRE(all_finite(out_96k));
            REQUIRE(find_peak_index(out_96k) == 960);
            REQUIRE(out_96k[960] == Approx(1.0).margin(1e-6));

            obj.dspsetup({ 44100.0, 64 });
            std::vector<double> warmup_44k(settle_samples(10.0, 44100.0), 0.0);
            process_blocks(obj, warmup_44k, 64);

            std::vector<double> impulse_44k(640, 0.0);
            impulse_44k[0] = 1.0;
            auto out_44k   = process_blocks(obj, impulse_44k, 64);
            REQUIRE(all_finite(out_44k));
            REQUIRE(find_peak_index(out_44k) == 441);
            REQUIRE(out_44k[441] == Approx(1.0).margin(1e-6));
        }

        WHEN("clear is called while a delayed impulse is in flight")
        {
            obj.m_delay = 10.0;
            std::vector<double> warmup(settle_samples(10.0, 48000.0), 0.0);
            process_blocks(obj, warmup, 64);

            std::vector<double> impulse(64, 0.0);
            impulse[0] = 1.0;
            process_blocks(obj, impulse, 64);

            obj.clear();

            std::vector<double> silence(768, 0.0);
            auto out = process_blocks(obj, silence, 64);

            THEN("the delayed impulse tail is zeroed")
            {
                REQUIRE(all_finite(out));
                for (double s : out) {
                    REQUIRE(std::abs(s) < 1e-6);
                }
            }
        }

        WHEN("jumping delay time with zlevel = 0.0 vs zlevel = 1.0")
        {
            constexpr double sr     = 48000.0;
            constexpr double freq   = 440.0;
            constexpr double two_pi = 2.0 * 3.14159265358979323846;

            // Stage 1: 20 ms fade-out (960 smp). Stage 2: 50 ms refill wait (2400 smp, idx ~960..3360).
            // Probe the middle of Stage 2 (idx 1500..2800).
            constexpr size_t probe_start = 1500;
            constexpr size_t probe_end   = 2800;

            auto measure_stage2 = [&](double zlev) {
                obj.m_zlevel = zlev;
                obj.m_delay  = 10.0;
                obj.dspsetup({ sr, 64 });

                const size_t n_warm = settle_samples(10.0, sr);
                std::vector<double> s_warm(n_warm, 0.0);
                for (size_t i = 0; i < n_warm; ++i) {
                    s_warm[i] = 0.5 * std::sin(two_pi * freq * static_cast<double>(i) / sr);
                }
                process_blocks(obj, s_warm, 64);

                obj.m_delay = 50.0;
                const size_t n_trans = settle_samples(50.0, sr);
                std::vector<double> s_trans(n_trans, 0.0);
                for (size_t i = 0; i < n_trans; ++i) {
                    s_trans[i] = 0.5 * std::sin(two_pi * freq * static_cast<double>(n_warm + i) / sr);
                }
                auto out = process_blocks(obj, s_trans, 64);

                double max_abs = 0.0;
                double sum_sq  = 0.0;
                for (size_t i = probe_start; i < probe_end; ++i) {
                    max_abs = std::max(max_abs, std::abs(out[i]));
                    sum_sq += out[i] * out[i];
                }
                return std::pair<double, double>{ max_abs, std::sqrt(sum_sq / static_cast<double>(probe_end - probe_start)) };
            };

            const auto [mute_max, mute_rms] = measure_stage2(0.0);
            const auto [dry_max, dry_rms]   = measure_stage2(1.0);
            (void)mute_rms;
            (void)dry_max;

            THEN("zlevel = 0.0 mutes Stage 2 and zlevel = 1.0 passes full dry signal")
            {
                REQUIRE(mute_max < 1e-5);
                REQUIRE(dry_rms > 0.3);
            }
        }

        WHEN("attributes receive out-of-range values")
        {
            obj.m_maxdelay = 500000.0;
            REQUIRE(static_cast<double>(obj.m_maxdelay) == Approx(60000.0));

            obj.m_maxdelay = 0.1;
            REQUIRE(static_cast<double>(obj.m_maxdelay) == Approx(1.0));

            obj.m_maxdelay = 200.0;
            obj.m_delay    = 500.0;
            REQUIRE(static_cast<double>(obj.m_delay) == Approx(200.0));

            obj.m_delay = -10.0;
            REQUIRE(static_cast<double>(obj.m_delay) == Approx(0.0));

            obj.m_zlevel = 2.5;
            REQUIRE(static_cast<double>(obj.m_zlevel) == Approx(1.0));

            obj.m_zlevel = -0.5;
            REQUIRE(static_cast<double>(obj.m_zlevel) == Approx(0.0));
        }
    }
}
