/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min_unittest.h"
#include "icst_hilbert_tilde.cpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

namespace {

constexpr double k_two_pi = 2.0 * 3.14159265358979323846;

void ensure_class_registered()
{
    static const bool registered = []() {
        ext_main(nullptr);
        return true;
    }();
    (void)registered;
}

std::pair<std::vector<double>, std::vector<double>> process_blocks(
    icst_hilbert&              obj,
    const std::vector<double>& sig_in,
    size_t                     block_size)
{
    std::vector<double> out_i(sig_in.size(), 0.0);
    std::vector<double> out_q(sig_in.size(), 0.0);
    std::vector<double> in0(block_size, 0.0);
    std::vector<double> buf_i(block_size, 0.0);
    std::vector<double> buf_q(block_size, 0.0);

    size_t offset = 0;
    while (offset < sig_in.size()) {
        const size_t n = std::min(block_size, sig_in.size() - offset);
        std::copy_n(sig_in.data() + offset, n, in0.data());

        double* in_ptrs[1]  = { in0.data() };
        double* out_ptrs[2] = { buf_i.data(), buf_q.data() };

        audio_bundle input(in_ptrs, 1, static_cast<long>(n));
        audio_bundle output(out_ptrs, 2, static_cast<long>(n));
        obj(input, output);

        std::copy_n(buf_i.data(), n, out_i.data() + offset);
        std::copy_n(buf_q.data(), n, out_q.data() + offset);
        offset += n;
    }
    return { out_i, out_q };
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

double mag(double a, double b)
{
    return std::sqrt(a * a + b * b);
}

double dft_tone_magnitude(const std::vector<double>& sig, size_t start, size_t count, double freq_hz, double sr)
{
    double sum_cos = 0.0;
    double sum_sin = 0.0;
    for (size_t i = 0; i < count; ++i) {
        const double x = sig[start + i];
        // Hann window for clean spectral leakage suppression
        const double w     = 0.5 * (1.0 - std::cos(k_two_pi * static_cast<double>(i) / static_cast<double>(count - 1)));
        const double phase = k_two_pi * freq_hz * static_cast<double>(start + i) / sr;
        sum_cos += x * w * std::cos(phase);
        sum_sin += x * w * std::sin(phase);
    }
    return mag(sum_cos, sum_sin) * (4.0 / static_cast<double>(count));
}

} // namespace

SCENARIO("icst_hilbert~ wideband 90-degree phase splitting and SSB rejection")
{
    ensure_class_registered();

    GIVEN("an icst_hilbert~ instance configured at 48 kHz")
    {
        test_wrapper<icst_hilbert> an_instance;
        icst_hilbert&              obj = an_instance;
        obj.dspsetup({ 48000.0, 64 });

        WHEN("fed low (25 Hz), mid (1000 Hz), and high (18000 Hz) sine waves")
        {
            constexpr double sr         = 48000.0;
            constexpr size_t settle     = 32768;
            constexpr size_t measure    = 16384;
            constexpr size_t total      = settle + measure;
            const std::vector<double> freqs = { 25.0, 1000.0, 18000.0 };

            THEN("the analytic envelope sqrt(I^2 + Q^2) is ~1.0 and I/Q are orthogonal")
            {
                for (double f : freqs) {
                    obj.dspsetup({ sr, 64 });
                    std::vector<double> sig(total, 0.0);
                    for (size_t i = 0; i < total; ++i) {
                        sig[i] = std::cos(k_two_pi * f * static_cast<double>(i) / sr);
                    }

                    auto [out_i, out_q] = process_blocks(obj, sig, 64);
                    REQUIRE(all_finite(out_i));
                    REQUIRE(all_finite(out_q));

                    double min_env = 10.0;
                    double max_env = 0.0;
                    double iq_dot  = 0.0;
                    double lead_metric = 0.0;
                    for (size_t i = settle; i < total; ++i) {
                        const double env = mag(out_i[i], out_q[i]);
                        min_env          = std::min(min_env, env);
                        max_env          = std::max(max_env, env);
                        iq_dot += out_i[i] * out_q[i];
                        if (i > settle && i + 1 < total) {
                            // For I = cos(wt + phi) and Q = -sin(wt + phi) (+90 deg lead, matching Max hilbert~),
                            // dI/dt = -w*sin(wt + phi) = +w*Q, so Q[i] * (I[i+1] - I[i-1]) > 0.
                            lead_metric += out_q[i] * (out_i[i + 1] - out_i[i - 1]);
                        }
                    }
                    iq_dot /= static_cast<double>(measure);

                    REQUIRE(min_env == Approx(1.0).margin(0.01));
                    REQUIRE(max_env == Approx(1.0).margin(0.01));
                    REQUIRE(std::abs(iq_dot) < 1e-2);
                    REQUIRE(lead_metric > 0.0);
                }
            }
        }

        WHEN("performing SSB upper-sideband shift of a 30 Hz sine by +10 Hz (target 40 Hz, image 20 Hz)")
        {
            constexpr double sr      = 48000.0;
            constexpr double f_in    = 30.0;
            constexpr double f_shift = 10.0;
            constexpr size_t settle  = 32768;
            constexpr size_t measure = 48000; // exact 1.0 s -> integer cycles for 20 Hz & 40 Hz
            constexpr size_t total   = settle + measure;

            std::vector<double> sig(total, 0.0);
            for (size_t i = 0; i < total; ++i) {
                sig[i] = std::cos(k_two_pi * f_in * static_cast<double>(i) / sr);
            }

            auto [out_i, out_q] = process_blocks(obj, sig, 64);
            std::vector<double> ssb(total, 0.0);
            for (size_t i = 0; i < total; ++i) {
                const double ph = k_two_pi * f_shift * static_cast<double>(i) / sr;
                // Native Max hilbert~ convention: USB = I*cos + Q*sin
                ssb[i]          = out_i[i] * std::cos(ph) + out_q[i] * std::sin(ph);
            }

            const double mag_wanted = dft_tone_magnitude(ssb, settle, measure, 40.0, sr);
            const double mag_image  = dft_tone_magnitude(ssb, settle, measure, 20.0, sr);
            const double rej_db     = 20.0 * std::log10(mag_wanted / std::max(mag_image, 1e-12));

            std::cout << "[icst_hilbert~ test] 30 Hz + 10 Hz SSB image rejection (40 Hz vs 20 Hz): " << rej_db << " dB" << std::endl;

            THEN("the 40 Hz upper sideband dominates and residual 20 Hz image is suppressed by > 70 dB")
            {
                REQUIRE(all_finite(ssb));
                REQUIRE(mag_wanted > 0.9);
                REQUIRE(rej_db > 70.0);
            }
        }

        WHEN("clear is called and fed silence/DC or sample rate changes")
        {
            std::vector<double> impulse(512, 0.0);
            impulse[0] = 1.0;
            process_blocks(obj, impulse, 64);

            obj.clear();
            std::vector<double> silence(1024, 0.0);
            auto [si, sq] = process_blocks(obj, silence, 64);
            REQUIRE(all_finite(si));
            REQUIRE(all_finite(sq));
            for (size_t i = 0; i < si.size(); ++i) {
                REQUIRE(std::abs(si[i]) < 1e-6);
                REQUIRE(std::abs(sq[i]) < 1e-6);
            }

            std::vector<double> dc(1024, 0.5);
            auto [di, dq] = process_blocks(obj, dc, 64);
            REQUIRE(all_finite(di));
            REQUIRE(all_finite(dq));

            obj.dspsetup({ 96000.0, 128 });
            std::vector<double> s96(49152, 0.0);
            for (size_t i = 0; i < s96.size(); ++i) {
                s96[i] = std::cos(k_two_pi * 1000.0 * static_cast<double>(i) / 96000.0);
            }
            auto [i96, q96] = process_blocks(obj, s96, 128);
            REQUIRE(all_finite(i96));
            REQUIRE(all_finite(q96));
            REQUIRE(mag(i96.back(), q96.back()) == Approx(1.0).margin(0.01));
        }
    }
}
