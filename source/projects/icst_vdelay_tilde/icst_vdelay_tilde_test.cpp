/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min_unittest.h"
#include "icst_vdelay_tilde.cpp"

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
    icst_vdelay&               obj,
    const std::vector<double>& sig_in,
    const std::vector<double>* delay_sig_in,
    size_t                     block_size)
{
    std::vector<double> sig_out(sig_in.size(), 0.0);
    std::vector<double> in0(block_size, 0.0);
    std::vector<double> in1(block_size, 0.0);
    std::vector<double> out0(block_size, 0.0);

    size_t offset = 0;
    while (offset < sig_in.size()) {
        const size_t n = std::min(block_size, sig_in.size() - offset);
        std::copy_n(sig_in.data() + offset, n, in0.data());
        if (delay_sig_in != nullptr) {
            std::copy_n(delay_sig_in->data() + offset, n, in1.data());
        }

        double* in_ptrs[2]  = { in0.data(), in1.data() };
        double* out_ptrs[1] = { out0.data() };

        audio_bundle input(in_ptrs, delay_sig_in != nullptr ? 2 : 1, static_cast<long>(n));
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

} // namespace

SCENARIO("icst_vdelay~ impulse delay accuracy and DSP behavior")
{
    ensure_class_registered();

    GIVEN("an icst_vdelay~ instance configured at 48 kHz")
    {
        test_wrapper<icst_vdelay> an_instance;
        icst_vdelay&              obj = an_instance;
        obj.dspsetup({ 48000.0, 64 });

        WHEN("delay is set to integer milliseconds (1.0 ms = 48 samples)")
        {
            obj.m_delay = 1.0;
            // Warm up one block so VarDelay's block glide settles at 1.0 ms.
            std::vector<double> warmup(64, 0.0);
            process_blocks(obj, warmup, nullptr, 64);

            std::vector<double> impulse(128, 0.0);
            impulse[0] = 1.0;
            auto out   = process_blocks(obj, impulse, nullptr, 64);

            THEN("the impulse peak appears at 48 samples and all samples are finite")
            {
                REQUIRE(all_finite(out));
                REQUIRE(find_peak_index(out) == 48);
                REQUIRE(out[48] > 0.9);
            }
        }

        WHEN("delay is set to 10.0 ms (480 samples)")
        {
            obj.m_delay = 10.0;
            std::vector<double> warmup(64, 0.0);
            process_blocks(obj, warmup, nullptr, 64);

            std::vector<double> impulse(640, 0.0);
            impulse[0] = 1.0;
            auto out   = process_blocks(obj, impulse, nullptr, 64);

            THEN("the impulse peak appears at 480 samples")
            {
                REQUIRE(all_finite(out));
                REQUIRE(find_peak_index(out) == 480);
                REQUIRE(out[480] > 0.9);
            }
        }

        WHEN("delay is set to fractional milliseconds (0.5 ms = 24 samples, and 0.1 ms = 4.8 samples)")
        {
            obj.m_delay = 0.5;
            std::vector<double> warmup(64, 0.0);
            process_blocks(obj, warmup, nullptr, 64);

            std::vector<double> impulse_half(128, 0.0);
            impulse_half[0] = 1.0;
            auto out_half   = process_blocks(obj, impulse_half, nullptr, 64);

            REQUIRE(all_finite(out_half));
            REQUIRE(find_peak_index(out_half) == 24);
            REQUIRE(out_half[24] > 0.9);

            obj.m_delay = 0.1;
            process_blocks(obj, warmup, nullptr, 64);

            std::vector<double> impulse_frac(128, 0.0);
            impulse_frac[0] = 1.0;
            auto out_frac   = process_blocks(obj, impulse_frac, nullptr, 64);

            THEN("fractional-sample delay (4.8 samples) peaks around samples 4-5 cleanly")
            {
                REQUIRE(all_finite(out_frac));
                const size_t peak = find_peak_index(out_frac);
                REQUIRE((peak == 4 || peak == 5));
                REQUIRE(out_frac[peak] > 0.5);
            }
        }

        WHEN("ramping delay down to 0.0 ms with vector size 48 (control-rate block gliding)")
        {
            obj.dspsetup({ 48000.0, 48 });
            obj.m_delay = 10.0;

            std::vector<double> block_in(48, 0.0);
            for (size_t i = 0; i < 48; ++i) {
                block_in[i] = 0.5 * std::sin(2.0 * 3.14159265358979323846 * 440.0 * static_cast<double>(i) / 48000.0);
            }
            // Initial block at 10.0 ms
            auto out0 = process_blocks(obj, block_in, nullptr, 48);
            REQUIRE(all_finite(out0));

            // Glide step-by-step down to 0.0 ms across 48-sample vectors
            for (int step = 9; step >= 0; --step) {
                obj.m_delay = static_cast<double>(step);
                auto out    = process_blocks(obj, block_in, nullptr, 48);
                REQUIRE(all_finite(out));
                for (double s : out) {
                    REQUIRE(std::abs(s) < 2.0);
                }
            }
        }

        WHEN("sample rate changes via dspsetup")
        {
            obj.m_delay = 1.0;

            obj.dspsetup({ 96000.0, 64 });
            std::vector<double> warmup(64, 0.0);
            process_blocks(obj, warmup, nullptr, 64);

            std::vector<double> impulse_96k(256, 0.0);
            impulse_96k[0] = 1.0;
            auto out_96k   = process_blocks(obj, impulse_96k, nullptr, 64);
            REQUIRE(all_finite(out_96k));
            REQUIRE(find_peak_index(out_96k) == 96);

            obj.dspsetup({ 44100.0, 64 });
            process_blocks(obj, warmup, nullptr, 64);

            std::vector<double> impulse_44k(128, 0.0);
            impulse_44k[0] = 1.0;
            auto out_44k   = process_blocks(obj, impulse_44k, nullptr, 64);
            REQUIRE(all_finite(out_44k));
            const size_t peak_44k = find_peak_index(out_44k);
            REQUIRE((peak_44k == 44 || peak_44k == 45));
        }

        WHEN("clear is called while a delayed impulse is in flight")
        {
            obj.m_delay = 10.0;
            std::vector<double> warmup(64, 0.0);
            process_blocks(obj, warmup, nullptr, 64);

            std::vector<double> impulse(64, 0.0);
            impulse[0] = 1.0;
            process_blocks(obj, impulse, nullptr, 64);

            obj.clear();

            std::vector<double> silence(640, 0.0);
            auto out = process_blocks(obj, silence, nullptr, 64);

            THEN("the delayed impulse tail is zeroed")
            {
                REQUIRE(all_finite(out));
                for (double s : out) {
                    REQUIRE(std::abs(s) < 1e-6);
                }
            }
        }

        WHEN("attributes receive out-of-range values")
        {
            obj.m_maxdelay = 500000.0;
            REQUIRE(static_cast<double>(obj.m_maxdelay) == Approx(60000.0));

            obj.m_maxdelay = 0.1;
            REQUIRE(static_cast<double>(obj.m_maxdelay) == Approx(1.0));

            obj.m_maxdelay = 100.0;
            obj.m_delay    = 250.0;
            REQUIRE(static_cast<double>(obj.m_delay) == Approx(100.0));

            obj.m_delay = -5.0;
            REQUIRE(static_cast<double>(obj.m_delay) == Approx(0.0));
        }
    }

    GIVEN("an icst_vdelay~ instance with signal-rate delay modulation connected")
    {
        auto* wrap = wrapper_new<icst_vdelay>(symbol("dummy"), 0, nullptr);
        REQUIRE(wrap != nullptr);

        short counts[3] = { 1, 1, 1 };
        min_dsp64_io(wrap, counts);
        icst_vdelay& obj = wrap->m_min_object;
        obj.dspsetup({ 48000.0, 48 });

        REQUIRE(obj.m_in_delay.has_signal_connection());

        WHEN("delay time signal ramps from 10.0 ms down to 0.0 ms across 48-sample blocks")
        {
            constexpr size_t total = 480;
            std::vector<double> audio(total, 0.0);
            std::vector<double> dmod(total, 0.0);
            for (size_t i = 0; i < total; ++i) {
                audio[i] = 0.5 * std::sin(2.0 * 3.14159265358979323846 * 330.0 * static_cast<double>(i) / 48000.0);
                dmod[i]  = 10.0 * (1.0 - static_cast<double>(i) / static_cast<double>(total - 1));
            }

            auto out = process_blocks(obj, audio, &dmod, 48);

            THEN("output contains zero NaNs/Infs and remains bounded")
            {
                REQUIRE(all_finite(out));
                for (double s : out) {
                    REQUIRE(std::abs(s) < 2.0);
                }
            }
        }

        WHEN("inlet 2 carries a constant delay signal differing from the delay attribute")
        {
            // Attribute is set to 20.0 ms (960 samples), while inlet 2 drives 2.0 ms (96 samples) then 5.0 ms (240 samples).
            obj.m_delay = 20.0;

            std::vector<double> warmup_sig(64, 0.0);
            std::vector<double> dmod_2ms_warm(64, 2.0);
            process_blocks(obj, warmup_sig, &dmod_2ms_warm, 64);

            std::vector<double> impulse_2ms(256, 0.0);
            impulse_2ms[0] = 1.0;
            std::vector<double> dmod_2ms(256, 2.0);
            auto out_2ms = process_blocks(obj, impulse_2ms, &dmod_2ms, 64);

            std::vector<double> dmod_5ms_warm(64, 5.0);
            process_blocks(obj, warmup_sig, &dmod_5ms_warm, 64);

            std::vector<double> impulse_5ms(384, 0.0);
            impulse_5ms[0] = 1.0;
            std::vector<double> dmod_5ms(384, 5.0);
            auto out_5ms = process_blocks(obj, impulse_5ms, &dmod_5ms, 64);

            THEN("the output delay follows inlet 2 signal rather than the attribute value")
            {
                REQUIRE(all_finite(out_2ms));
                REQUIRE(find_peak_index(out_2ms) == 96);
                REQUIRE(out_2ms[96] > 0.9);

                REQUIRE(all_finite(out_5ms));
                REQUIRE(find_peak_index(out_5ms) == 240);
                REQUIRE(out_5ms[240] > 0.9);
            }
        }

        c74::max::object_free(wrap);
    }
}
