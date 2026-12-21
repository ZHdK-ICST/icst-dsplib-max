/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min_unittest.h"
#include "icst_lpc_analyze_tilde.cpp"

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

std::vector<double> make_resonant_vowel(size_t total, double sr)
{
    // Glottal-like sawtooth excitation at 140 Hz filtered by two vowel-like formants (700 Hz, 1800 Hz)
    std::vector<double> sig(total, 0.0);
    const double f0 = 140.0;
    const double w1 = k_two_pi * 700.0 / sr;
    const double r1 = 0.94;
    const double w2 = k_two_pi * 1800.0 / sr;
    const double r2 = 0.92;

    double y1a = 0.0, y1b = 0.0;
    double y2a = 0.0, y2b = 0.0;
    double phase = 0.0;
    const double inc = f0 / sr;

    for (size_t i = 0; i < total; ++i) {
        const double exc = 2.0 * phase - 1.0;
        phase += inc;
        if (phase >= 1.0) {
            phase -= 1.0;
        }
        const double y1 = 0.12 * exc + 2.0 * r1 * std::cos(w1) * y1a - (r1 * r1) * y1b;
        y1b = y1a;
        y1a = y1;

        const double y2 = y1 + 2.0 * r2 * std::cos(w2) * y2a - (r2 * r2) * y2b;
        y2b = y2a;
        y2a = y2;

        sig[i] = std::clamp(0.15 * y2, -0.9, 0.9);
    }
    return sig;
}

std::vector<double> process_blocks(icst_lpc_analyze& obj, const std::vector<double>& sig_in, size_t block_size)
{
    std::vector<double> out(sig_in.size(), 0.0);
    std::vector<double> in_buf(block_size, 0.0);
    std::vector<double> out_buf(block_size, 0.0);

    size_t offset = 0;
    while (offset < sig_in.size()) {
        const size_t n = std::min(block_size, sig_in.size() - offset);
        std::copy_n(sig_in.data() + offset, n, in_buf.data());

        double* in_ptrs[1]  = { in_buf.data() };
        double* out_ptrs[1] = { out_buf.data() };

        audio_bundle input(in_ptrs, 1, static_cast<long>(n));
        audio_bundle output(out_ptrs, 1, static_cast<long>(n));
        obj(input, output);

        std::copy_n(out_buf.data(), n, out.data() + offset);
        offset += n;
    }
    return out;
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

double rms_range(const std::vector<double>& v, size_t start)
{
    if (start >= v.size()) {
        return 0.0;
    }
    double sum = 0.0;
    const size_t count = v.size() - start;
    for (size_t i = start; i < v.size(); ++i) {
        sum += v[i] * v[i];
    }
    return std::sqrt(sum / static_cast<double>(count));
}

} // namespace

SCENARIO("icst_lpc_analyze~ extracts valid LSF and lattice models plus residual")
{
    ensure_class_registered();

    GIVEN("an icst_lpc_analyze~ instance at 48 kHz")
    {
        test_wrapper<icst_lpc_analyze> an_instance;
        icst_lpc_analyze&              obj = an_instance;
        obj.dspsetup({ 48000.0, 64 });

        WHEN("configured with odd or out-of-range orders")
        {
            obj.m_order = 15;
            REQUIRE(obj.current_order() == 14);
            obj.m_order = 2;
            REQUIRE(obj.current_order() == 4);
            obj.m_order = 99;
            REQUIRE(obj.current_order() == 64);
            obj.m_order = 16;
            REQUIRE(obj.current_order() == 16);
        }

        WHEN("analyzing a resonant vocal-like signal in LSF and lattice modes")
        {
            const auto sig = make_resonant_vowel(4096, 48000.0);

            obj.m_mode = symbol("lsf");
            REQUIRE(obj.mode_index() == 0);
            const auto res_lsf = process_blocks(obj, sig, 64);
            const auto pkt_lsf = obj.last_packet();

            REQUIRE(all_finite(res_lsf));
            REQUIRE(rms_range(res_lsf, 1024) > 1e-4);
            REQUIRE(rms_range(res_lsf, 1024) < 1.0);
            REQUIRE(pkt_lsf.size() == 17);
            REQUIRE(pkt_lsf[0] > 1e-4);
            for (size_t i = 1; i < pkt_lsf.size(); ++i) {
                REQUIRE(pkt_lsf[i] > 0.0);
                REQUIRE(pkt_lsf[i] < 0.5);
                if (i > 1) {
                    REQUIRE(pkt_lsf[i] > pkt_lsf[i - 1]);
                }
            }

            // Switch to lattice via Max "symbol lattice" convention and int index
            obj.m_mode.set({ atom(1) });
            REQUIRE(obj.mode_index() == 1);
            obj.m_mode.set({ symbol("symbol"), symbol("lsf") });
            REQUIRE(obj.mode_index() == 0);
            obj.m_mode.set({ symbol("symbol"), symbol("lattice") });
            REQUIRE(obj.mode_index() == 1);
            const auto res_lat = process_blocks(obj, sig, 64);
            const auto pkt_lat = obj.last_packet();

            REQUIRE(all_finite(res_lat));
            REQUIRE(rms_range(res_lat, 1024) > 1e-4);
            REQUIRE(rms_range(res_lat, 1024) < 1.0);
            REQUIRE(pkt_lat.size() == 17);
            REQUIRE(pkt_lat[0] > 1e-4);
            bool any_nonzero_k = false;
            for (size_t i = 1; i < pkt_lat.size(); ++i) {
                REQUIRE(std::abs(pkt_lat[i]) <= 0.995);
                if (std::abs(pkt_lat[i]) > 1e-3) {
                    any_nonzero_k = true;
                }
            }
            REQUIRE(any_nonzero_k);
        }

        WHEN("fed silence and constant DC")
        {
            std::vector<double> silence(2048, 0.0);
            const auto res_sil = process_blocks(obj, silence, 64);
            const auto pkt_sil = obj.last_packet();
            REQUIRE(all_finite(res_sil));
            REQUIRE(rms_range(res_sil, 1024) == Approx(0.0).margin(1e-9));
            REQUIRE(pkt_sil.size() == 17);
            REQUIRE(pkt_sil[0] == Approx(0.0).margin(1e-9));

            std::vector<double> dc(2048, 0.5);
            const auto res_dc = process_blocks(obj, dc, 64);
            const auto pkt_dc = obj.last_packet();
            REQUIRE(all_finite(res_dc));
            REQUIRE(pkt_dc.size() == 17);
            REQUIRE(pkt_dc[0] == Approx(0.0).margin(1e-9));
            for (size_t i = 1; i < pkt_dc.size(); ++i) {
                REQUIRE(pkt_dc[i] > 0.0);
                REQUIRE(pkt_dc[i] < 0.5);
            }
        }

        WHEN("fed a bursty speech-like signal with quiet pauses and a sharp transient impulse")
        {
            obj.m_mode = symbol("lsf");
            obj.dspsetup({ 48000.0, 64 });

            const auto vowel = make_resonant_vowel(1024, 48000.0);
            std::vector<double> bursty(3584, 0.0);
            // [0..1023]: voiced vowel burst
            std::copy(vowel.begin(), vowel.end(), bursty.begin());
            // [1024..2047]: low-level speech pause floor (1e-4)
            for (size_t i = 1024; i < 2048; ++i) {
                bursty[i] = 1e-4 * std::sin(0.1 * static_cast<double>(i));
            }
            // [2048]: sharp transient impulse (+0.8)
            bursty[2048] = 0.8;
            // [2049..3583]: trailing silence

            const auto res = process_blocks(obj, bursty, 64);
            REQUIRE(all_finite(res));

            // Pause must remain quiet (never blown up to full-scale noise)
            double pause_sq = 0.0;
            for (size_t i = 1536; i < 2048; ++i) {
                pause_sq += res[i] * res[i];
            }
            const double pause_rms = std::sqrt(pause_sq / 512.0);
            REQUIRE(pause_rms < 0.01);

            // Sharp transient impulse must be preserved cleanly without runaway spikes
            REQUIRE(res[2048] > 0.6);
            REQUIRE(res[2048] < 1.0);

            // Trailing silence decays cleanly
            REQUIRE(rms_range(res, 2560) < 1e-4);
        }

        WHEN("analyzing a band-limited voiced signal (strictly < 7 kHz at 48 kHz SR, mimicking cherokee.aif)")
        {
            constexpr double sr    = 48000.0;
            constexpr size_t total = 4096;
            std::vector<double> bl_sig(total, 0.0);
            for (size_t i = 0; i < total; ++i) {
                const double t = static_cast<double>(i) / sr;
                double v = 0.0;
                // Harmonics 1..49 of 140 Hz -> strictly band-limited to < 7 kHz (zero energy 7..24 kHz)
                for (int h = 1; h < 50; ++h) {
                    const double f = 140.0 * static_cast<double>(h);
                    const double g = 1.0 / (1.0 + std::pow((f - 700.0) / 100.0, 2.0))
                                     + 0.7 / (1.0 + std::pow((f - 1200.0) / 120.0, 2.0))
                                     + 0.4 / (1.0 + std::pow((f - 2600.0) / 180.0, 2.0));
                    v += (g / static_cast<double>(h)) * std::sin(k_two_pi * f * t + 0.3 * static_cast<double>(h));
                }
                bl_sig[i] = v;
            }
            const double in_rms = rms_range(bl_sig, 0);
            for (double& x : bl_sig) {
                x *= (0.25 / in_rms);
            }

            obj.m_order = 16;
            obj.m_mode  = symbol("lsf");
            obj.dspsetup({ sr, 64 });

            const auto res = process_blocks(obj, bl_sig, 64);
            const auto pkt = obj.last_packet();

            REQUIRE(all_finite(res));
            REQUIRE(pkt.size() == 17);
            // Regularized lpdurbin must succeed cleanly (never fall back to gain == 0 bypass)
            REQUIRE(pkt[0] > 1e-4);
            for (size_t i = 1; i < pkt.size(); ++i) {
                REQUIRE(pkt[i] > 0.0);
                REQUIRE(pkt[i] < 0.5);
                if (i > 1) {
                    REQUIRE(pkt[i] > pkt[i - 1]);
                }
            }

            // Raw residual must be genuinely whitened (much lower RMS than input) and free of spikes
            const double res_rms = rms_range(res, 1536);
            REQUIRE(res_rms > 1e-4);
            REQUIRE(res_rms < 0.25 * 0.25);

            double max_res = 0.0;
            for (size_t i = 1536; i < res.size(); ++i) {
                max_res = std::max(max_res, std::abs(res[i]));
            }
            REQUIRE(max_res < 0.3);

            // Verify round-trip reconstruction through gliding lpssynth (unity gain, matching @usegain 0)
            std::vector<float> lsf(16, 0.0f);
            for (size_t i = 0; i < 16; ++i) {
                lsf[i] = static_cast<float>(pkt[i + 1]);
            }
            std::vector<float> recon_f(res.size() - 1536, 0.0f);
            for (size_t i = 1536; i < res.size(); ++i) {
                recon_f[i - 1536] = static_cast<float>(res[i]);
            }
            std::vector<double> c(33, 0.0);
            std::vector<double> work(static_cast<size_t>(icstdsp::AudioAnalysis::lpssynth_worksize(16)), 0.0);
            icstdsp::AudioAnalysis::lpssynth(
                recon_f.data(), lsf.data(), lsf.data(), c.data(),
                static_cast<int>(recon_f.size()), 16, work.data());

            std::vector<double> recon(recon_f.size(), 0.0);
            for (size_t i = 0; i < recon_f.size(); ++i) {
                recon[i] = static_cast<double>(recon_f[i]);
            }
            REQUIRE(all_finite(recon));
            const double recon_rms = rms_range(recon, 512);
            REQUIRE(recon_rms > 0.15);
            REQUIRE(recon_rms < 0.40);
        }

        WHEN("clear and dspsetup sample-rate changes occur")
        {
            const auto sig = make_resonant_vowel(2048, 48000.0);
            process_blocks(obj, sig, 64);
            obj.clear();
            obj.dspsetup({ 96000.0, 128 });

            const auto sig96 = make_resonant_vowel(4096, 96000.0);
            const auto res96 = process_blocks(obj, sig96, 128);
            const auto pkt96 = obj.last_packet();
            REQUIRE(all_finite(res96));
            REQUIRE(pkt96.size() == 17);
            REQUIRE(pkt96[0] > 1e-4);
        }
    }
}
