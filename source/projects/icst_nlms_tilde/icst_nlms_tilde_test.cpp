/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min_unittest.h"
#include "icst_nlms_tilde.cpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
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

std::vector<double> make_white_noise(size_t total, uint32_t seed = 0x12345678u)
{
    std::vector<double> out(total, 0.0);
    uint32_t state = seed;
    for (size_t i = 0; i < total; ++i) {
        state = state * 1664525u + 1013904223u;
        const double u = static_cast<double>(state) / 4294967296.0;
        out[i] = 2.0 * u - 1.0;
    }
    return out;
}

std::vector<double> apply_fir(const std::vector<double>& x, const std::vector<double>& ir)
{
    std::vector<double> y(x.size(), 0.0);
    for (size_t i = 0; i < x.size(); ++i) {
        double acc = 0.0;
        for (size_t k = 0; k < ir.size() && k <= i; ++k) {
            acc += ir[k] * x[i - k];
        }
        y[i] = acc;
    }
    return y;
}

std::pair<std::vector<double>, std::vector<double>> process_blocks(
    icst_nlms&                 obj,
    const std::vector<double>& ref_in,
    const std::vector<double>& des_in,
    size_t                     block_size)
{
    const size_t total = std::min(ref_in.size(), des_in.size());
    std::vector<double> out_err(total, 0.0);
    std::vector<double> out_est(total, 0.0);
    std::vector<double> in0(block_size, 0.0);
    std::vector<double> in1(block_size, 0.0);
    std::vector<double> out0(block_size, 0.0);
    std::vector<double> out1(block_size, 0.0);

    size_t offset = 0;
    while (offset < total) {
        const size_t n = std::min(block_size, total - offset);
        std::copy_n(ref_in.data() + offset, n, in0.data());
        std::copy_n(des_in.data() + offset, n, in1.data());

        double* in_ptrs[2]  = { in0.data(), in1.data() };
        double* out_ptrs[2] = { out0.data(), out1.data() };

        audio_bundle input(in_ptrs, 2, static_cast<long>(n));
        audio_bundle output(out_ptrs, 2, static_cast<long>(n));
        obj(input, output);

        std::copy_n(out0.data(), n, out_err.data() + offset);
        std::copy_n(out1.data(), n, out_est.data() + offset);
        offset += n;
    }
    return { out_err, out_est };
}

bool all_finite(const std::vector<double>& v)
{
    for (double x : v) {
        if (!std::isfinite(x)) {
            return false;
        }
    }
    return true;
}

double rms_slice(const std::vector<double>& v, size_t start, size_t end)
{
    if (start >= end || end > v.size()) {
        return 0.0;
    }
    double sum = 0.0;
    for (size_t i = start; i < end; ++i) {
        sum += v[i] * v[i];
    }
    return std::sqrt(sum / static_cast<double>(end - start));
}

} // namespace

SCENARIO("icst_nlms~ adapts accurately for system identification and interference cancellation")
{
    ensure_class_registered();

    GIVEN("an icst_nlms~ instance configured at 48 kHz")
    {
        test_wrapper<icst_nlms> an_instance;
        icst_nlms&              obj = an_instance;
        obj.dspsetup({ 48000.0, 64 });

        WHEN("identifying a known 8-tap FIR filter driven by white noise")
        {
            const std::vector<double> true_ir = { 0.25, -0.40, 0.70, 0.15, -0.35, 0.20, -0.10, 0.05 };
            obj.m_order  = 16;
            obj.m_mu     = 0.5;
            obj.m_freeze = false;
            obj.dspsetup({ 48000.0, 64 });

            const auto noise = make_white_noise(8192);
            const auto des   = apply_fir(noise, true_ir);

            auto [err, est] = process_blocks(obj, noise, des, 64);
            REQUIRE(all_finite(err));
            REQUIRE(all_finite(est));

            const double des_rms   = rms_slice(des, 6144, 8192);
            const double err_rms   = rms_slice(err, 6144, 8192);
            const double drop_db   = 20.0 * std::log10(des_rms / std::max(err_rms, 1e-12));
            REQUIRE(drop_db > 40.0);

            // Verify error + estimate == desired
            for (size_t i = 6144; i < 6200; ++i) {
                REQUIRE(err[i] + est[i] == Approx(des[i]).margin(1e-5));
            }

            // Dump weights while frozen so feeding a trigger vector doesn't un-learn weights
            obj.m_freeze = true;
            obj.dump();
            process_blocks(obj, std::vector<double>(64, 0.0), std::vector<double>(64, 0.0), 64);
            obj.m_freeze = false;
            const auto weights = obj.last_dumped_weights();
            REQUIRE(weights.size() == 16);
            for (size_t k = 0; k < true_ir.size(); ++k) {
                REQUIRE(weights[k] == Approx(true_ir[k]).margin(0.01));
            }
            for (size_t k = true_ir.size(); k < weights.size(); ++k) {
                REQUIRE(std::abs(weights[k]) < 0.01);
            }
        }

        WHEN("cancelling correlated filtered noise interference from a target sine wave")
        {
            constexpr double sr    = 48000.0;
            constexpr size_t total = 24576;
            const std::vector<double> leak_ir = { 0.0, 0.0, 0.6, -0.35, 0.2, 0.1 };

            const auto ref_noise = make_white_noise(total, 0xCAFEBABEu);
            const auto interf    = apply_fir(ref_noise, leak_ir);

            std::vector<double> target_sine(total, 0.0);
            std::vector<double> desired(total, 0.0);
            for (size_t i = 0; i < total; ++i) {
                target_sine[i] = 0.25 * std::sin(k_two_pi * 440.0 * static_cast<double>(i) / sr);
                desired[i]     = target_sine[i] + interf[i];
            }

            obj.m_order  = 16;
            obj.m_mu     = 0.03;
            obj.m_freeze = false;
            obj.dspsetup({ sr, 64 });

            auto [err, est] = process_blocks(obj, ref_noise, desired, 64);
            REQUIRE(all_finite(err));
            REQUIRE(all_finite(est));

            // Compare residual (err) against clean target_sine after convergence
            double diff_sq = 0.0, sine_sq = 0.0;
            for (size_t i = 20480; i < total; ++i) {
                const double d = err[i] - target_sine[i];
                diff_sq += d * d;
                sine_sq += target_sine[i] * target_sine[i];
            }
            const double snr_db = 10.0 * std::log10(sine_sq / std::max(diff_sq, 1e-12));
            REQUIRE(snr_db > 15.0);
        }

        WHEN("freeze, clear, silence/impulse-to-silence, and sample-rate changes are tested")
        {
            const std::vector<double> ir = { 0.5, -0.25, 0.125 };
            obj.m_order  = 8;
            obj.m_mu     = 0.5;
            obj.m_freeze = false;
            obj.dspsetup({ 48000.0, 64 });

            const auto noise = make_white_noise(4096);
            const auto des   = apply_fir(noise, ir);
            process_blocks(obj, noise, des, 64);

            obj.dump();
            process_blocks(obj, std::vector<double>(64, 0.0), std::vector<double>(64, 0.0), 64);
            const auto w_before = obj.last_dumped_weights();

            // Freeze adaptation and feed opposite-polarity desired -> weights must NOT change
            obj.m_freeze = true;
            std::vector<double> neg_des(2048, 0.0);
            for (size_t i = 0; i < 2048; ++i) {
                neg_des[i] = -des[i];
            }
            auto [fr_err, fr_est] = process_blocks(obj, std::vector<double>(noise.begin(), noise.begin() + 2048), neg_des, 64);
            REQUIRE(all_finite(fr_err));
            REQUIRE(all_finite(fr_est));
            REQUIRE(rms_slice(fr_est, 256, 2048) > 0.1); // still filtering x[n]

            obj.dump();
            process_blocks(obj, std::vector<double>(64, 0.0), std::vector<double>(64, 0.0), 64);
            const auto w_frozen = obj.last_dumped_weights();
            for (size_t i = 0; i < w_before.size(); ++i) {
                REQUIRE(w_frozen[i] == Approx(w_before[i]).margin(1e-6));
            }

            // Clear zeroes all weights and delay line
            obj.m_freeze = false;
            obj.clear();
            auto [sil_err, sil_est] = process_blocks(obj, std::vector<double>(512, 0.0), std::vector<double>(512, 0.0), 64);
            REQUIRE(all_finite(sil_err));
            REQUIRE(all_finite(sil_est));
            REQUIRE(rms_slice(sil_est, 0, 512) == Approx(0.0).margin(1e-9));

            // Impulse-to-silence stability (zero NaNs/Infs)
            std::vector<double> imp_x(1024, 0.0), imp_y(1024, 0.0);
            imp_x[0] = 1.0;
            imp_y[0] = 0.8;
            auto [ie, iy] = process_blocks(obj, imp_x, imp_y, 64);
            REQUIRE(all_finite(ie));
            REQUIRE(all_finite(iy));

            // dspsetup sample-rate change
            obj.dspsetup({ 96000.0, 128 });
            auto [e96, y96] = process_blocks(obj, noise, des, 128);
            REQUIRE(all_finite(e96));
            REQUIRE(all_finite(y96));
        }
    }
}
