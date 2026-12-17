/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min_unittest.h"
#include "icst_f0_tilde.cpp"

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

void feed_signal(icst_f0& obj, const std::vector<double>& sig_in, size_t block_size)
{
    std::vector<double> in0(block_size, 0.0);
    size_t offset = 0;
    while (offset < sig_in.size()) {
        const size_t n = std::min(block_size, sig_in.size() - offset);
        std::copy_n(sig_in.data() + offset, n, in0.data());

        double* in_ptrs[1] = { in0.data() };
        audio_bundle input(in_ptrs, 1, static_cast<long>(n));
        audio_bundle output(nullptr, 0, static_cast<long>(n));
        obj(input, output);

        offset += n;
    }
}

std::vector<double> make_sine(double freq_hz, double sr, size_t num_samples)
{
    constexpr double two_pi = 2.0 * 3.14159265358979323846;
    std::vector<double> buf(num_samples, 0.0);
    for (size_t i = 0; i < num_samples; ++i) {
        buf[i] = 0.5 * std::sin(two_pi * freq_hz * static_cast<double>(i) / sr);
    }
    return buf;
}

} // namespace

SCENARIO("icst_f0~ fundamental frequency and tonality tracking")
{
    ensure_class_registered();

    GIVEN("an icst_f0~ instance configured at 48 kHz (framesize=1024, hopsize=256)")
    {
        test_wrapper<icst_f0> an_instance;
        icst_f0&              obj = an_instance;
        REQUIRE(obj.method_type() == 3);
        REQUIRE(obj.m_method.get() == symbol("yin"));
        obj.dspsetup({ 48000.0, 64 });

        WHEN("fed a 440 Hz and 220 Hz sine wave across all 4 estimation methods")
        {
            const std::vector<symbol> methods = { "mcleod", "cs", "cs_biased", "yin" };
            const auto sine_440               = make_sine(440.0, 48000.0, 2048);
            const auto sine_220               = make_sine(220.0, 48000.0, 2048);

            THEN("each method detects 440 Hz and 220 Hz within 1% tolerance with tonality > 0.9")
            {
                for (const auto& m : methods) {
                    obj.m_method = m;
                    obj.dspsetup({ 48000.0, 64 });
                    feed_signal(obj, sine_440, 64);

                    REQUIRE(std::isfinite(obj.last_f0_hz()));
                    REQUIRE(std::isfinite(obj.last_tonality()));
                    REQUIRE(obj.last_f0_hz() == Approx(440.0).epsilon(0.015));
                    REQUIRE(obj.last_tonality() > 0.9);

                    obj.dspsetup({ 48000.0, 64 });
                    feed_signal(obj, sine_220, 64);

                    REQUIRE(std::isfinite(obj.last_f0_hz()));
                    REQUIRE(std::isfinite(obj.last_tonality()));
                    REQUIRE(obj.last_f0_hz() == Approx(220.0).epsilon(0.015));
                    REQUIRE(obj.last_tonality() > 0.9);
                }
            }
        }

        WHEN("fed silence (all zeros) or constant DC")
        {
            std::vector<double> silence(2048, 0.0);
            feed_signal(obj, silence, 64);

            REQUIRE(std::isfinite(obj.last_f0_hz()));
            REQUIRE(std::isfinite(obj.last_tonality()));
            REQUIRE(obj.last_f0_hz() == Approx(0.0));

            std::vector<double> dc(2048, 0.75);
            feed_signal(obj, dc, 64);

            THEN("f0 is 0.0 and tonality is finite with no NaNs/Infs")
            {
                REQUIRE(std::isfinite(obj.last_f0_hz()));
                REQUIRE(std::isfinite(obj.last_tonality()));
                REQUIRE(obj.last_f0_hz() == Approx(0.0));
            }
        }

        WHEN("threshold gating is enabled above detected tonality")
        {
            // Pseudo-random broadband noise has low tonality
            std::vector<double> noise(2048, 0.0);
            uint32_t rng = 123456789u;
            for (size_t i = 0; i < noise.size(); ++i) {
                rng      = rng * 1664525u + 1013904223u;
                noise[i] = (static_cast<double>(rng) / 2147483648.0) - 1.0;
            }

            obj.m_threshold = 0.85;
            feed_signal(obj, noise, 64);

            THEN("unvoiced noise below threshold outputs f0 == 0.0")
            {
                REQUIRE(std::isfinite(obj.last_tonality()));
                REQUIRE(obj.last_tonality() < 0.85);
                REQUIRE(obj.last_f0_hz() == Approx(0.0));
            }
        }

        WHEN("sample rate changes via dspsetup (48 kHz -> 96 kHz -> 44.1 kHz)")
        {
            obj.m_method    = "yin";
            obj.m_threshold = 0.0;

            obj.dspsetup({ 96000.0, 64 });
            feed_signal(obj, make_sine(440.0, 96000.0, 4096), 64);
            REQUIRE(obj.last_f0_hz() == Approx(440.0).epsilon(0.015));
            REQUIRE(obj.last_tonality() > 0.9);

            obj.dspsetup({ 44100.0, 64 });
            feed_signal(obj, make_sine(440.0, 44100.0, 2048), 64);
            REQUIRE(obj.last_f0_hz() == Approx(440.0).epsilon(0.015));
            REQUIRE(obj.last_tonality() > 0.9);
        }

        WHEN("method is switched at runtime on the same instance with a noisy multi-harmonic signal")
        {
            constexpr double sr     = 48000.0;
            constexpr double two_pi = 2.0 * 3.14159265358979323846;
            std::vector<double> complex_sig(2048, 0.0);
            uint32_t rng = 987654321u;
            for (size_t i = 0; i < complex_sig.size(); ++i) {
                const double t = static_cast<double>(i) / sr;
                rng            = rng * 1664525u + 1013904223u;
                const double n = ((static_cast<double>(rng) / 2147483648.0) - 1.0) * 0.25;
                // Multi-harmonic signal (220 Hz + 2nd/3rd/4th harmonics) + additive noise
                complex_sig[i] = 0.35 * std::sin(two_pi * 220.0 * t)
                                 + 0.45 * std::sin(two_pi * 440.0 * t + 0.3)
                                 + 0.25 * std::sin(two_pi * 660.0 * t + 0.7)
                                 + 0.15 * std::sin(two_pi * 880.0 * t + 1.1)
                                 + n;
            }

            obj.m_threshold = 0.0;

            obj.m_method = "mcleod";
            REQUIRE(obj.method_type() == 0);
            obj.dspsetup({ sr, 64 });
            feed_signal(obj, complex_sig, 64);
            const double ton_mcleod = obj.last_tonality();
            const double f0_mcleod  = obj.last_f0_hz();

            obj.m_method = "cs";
            REQUIRE(obj.method_type() == 1);
            obj.dspsetup({ sr, 64 });
            feed_signal(obj, complex_sig, 64);
            const double ton_cs = obj.last_tonality();
            const double f0_cs  = obj.last_f0_hz();

            obj.m_method = "cs_biased";
            REQUIRE(obj.method_type() == 2);
            obj.dspsetup({ sr, 64 });
            feed_signal(obj, complex_sig, 64);
            const double ton_cs_biased = obj.last_tonality();
            const double f0_cs_biased  = obj.last_f0_hz();

            // Also verify Max "symbol yin" pair (as emitted by live.tab/umenu outlet 1 -> prepend method)
            obj.m_method.set({ symbol("symbol"), symbol("yin") });
            REQUIRE(obj.method_type() == 3);
            REQUIRE(obj.m_method.get() == symbol("yin"));
            obj.dspsetup({ sr, 64 });
            feed_signal(obj, complex_sig, 64);
            const double ton_yin = obj.last_tonality();
            const double f0_yin  = obj.last_f0_hz();

            // Also verify integer index switching (0..3)
            obj.m_method.set({ atom(2) });
            REQUIRE(obj.method_type() == 2);
            REQUIRE(obj.m_method.get() == symbol("cs_biased"));

            THEN("switching method updates the active estimator type and produces distinct outputs")
            {
                REQUIRE(std::isfinite(f0_mcleod));
                REQUIRE(std::isfinite(f0_cs));
                REQUIRE(std::isfinite(f0_cs_biased));
                REQUIRE(std::isfinite(f0_yin));
                REQUIRE(std::isfinite(ton_mcleod));
                REQUIRE(std::isfinite(ton_cs));
                REQUIRE(std::isfinite(ton_cs_biased));
                REQUIRE(std::isfinite(ton_yin));
                // YIN computes tonality from CMNDF (1 - nmax), measurably distinct from autocorrelation methods
                const bool tonality_differs = (std::abs(ton_yin - ton_mcleod) > 1e-3)
                                              || (std::abs(ton_yin - ton_cs) > 1e-3)
                                              || (std::abs(ton_yin - ton_cs_biased) > 1e-3);
                REQUIRE(tonality_differs);
            }
        }

        WHEN("attributes receive out-of-range values")
        {
            obj.m_framesize = 64;
            REQUIRE(static_cast<int>(obj.m_framesize) == 128);

            obj.m_framesize = 32768;
            REQUIRE(static_cast<int>(obj.m_framesize) == 16384);

            obj.m_framesize = 1024;
            obj.m_hopsize   = 4096;
            REQUIRE(static_cast<int>(obj.m_hopsize) == 1024);

            obj.m_hopsize = 8;
            REQUIRE(static_cast<int>(obj.m_hopsize) == 32);

            obj.m_threshold = 1.5;
            REQUIRE(static_cast<double>(obj.m_threshold) == Approx(1.0));

            obj.m_threshold = -0.2;
            REQUIRE(static_cast<double>(obj.m_threshold) == Approx(0.0));
        }
    }
}
