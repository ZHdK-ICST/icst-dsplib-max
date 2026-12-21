/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#include "c74_min_unittest.h"
#include "icst_lpc_synth_tilde.cpp"
#include "BlkDsp.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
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

std::vector<double> make_resonant_vowel(size_t total, double sr, double f1_hz, double f2_hz)
{
    std::vector<double> sig(total, 0.0);
    const double f0 = 140.0;
    const double w1 = k_two_pi * f1_hz / sr;
    const double r1 = 0.94;
    const double w2 = k_two_pi * f2_hz / sr;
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

std::vector<double> make_white_noise(size_t total)
{
    std::vector<double> out(total, 0.0);
    uint32_t state = 0x12345678u;
    for (size_t i = 0; i < total; ++i) {
        state = state * 1664525u + 1013904223u;
        const double u = static_cast<double>(state) / 4294967296.0;
        out[i] = 2.0 * u - 1.0;
    }
    return out;
}

std::vector<double> make_sawtooth(size_t total, double freq_hz, double sr)
{
    std::vector<double> out(total, 0.0);
    double phase = 0.0;
    const double inc = freq_hz / sr;
    for (size_t i = 0; i < total; ++i) {
        out[i] = 2.0 * phase - 1.0;
        phase += inc;
        if (phase >= 1.0) {
            phase -= 1.0;
        }
    }
    return out;
}

std::vector<double> process_blocks(icst_lpc_synth& obj, const std::vector<double>& exc, size_t block_size)
{
    std::vector<double> out(exc.size(), 0.0);
    std::vector<double> in_buf(block_size, 0.0);
    std::vector<double> out_buf(block_size, 0.0);

    size_t offset = 0;
    while (offset < exc.size()) {
        const size_t n = std::min(block_size, exc.size() - offset);
        std::copy_n(exc.data() + offset, n, in_buf.data());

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

struct analysis_result {
    atoms               lsf_packet;
    atoms               lat_packet;
    std::vector<double> raw_residual;
};

analysis_result analyze_offline(const std::vector<double>& sig, int order)
{
    const int n = static_cast<int>(sig.size());
    std::vector<float> win_frame(static_cast<size_t>(n), 0.0f);
    double w_sum = 0.0;
    for (int i = 0; i < n; ++i) {
        const double w = 0.5 * (1.0 - std::cos(k_two_pi * static_cast<double>(i) / static_cast<double>(n - 1)));
        win_frame[static_cast<size_t>(i)] = static_cast<float>(sig[static_cast<size_t>(i)] * w);
        w_sum += w * w;
    }

    std::vector<float> acorr(static_cast<size_t>(order + 1), 0.0f);
    std::vector<double> a(static_cast<size_t>(order + 1), 0.0);
    std::vector<double> k(static_cast<size_t>(order), 0.0);
    std::vector<float> lsf(static_cast<size_t>(order), 0.0f);
    std::vector<float> lsf_work(static_cast<size_t>(icstdsp::AudioAnalysis::lpctolsf_worksize(order, 1024)), 0.0f);

    icstdsp::BlkDsp::bacorr(acorr.data(), win_frame.data(), order + 1, n);
    const icstdsp::cpx dur = icstdsp::AudioAnalysis::lpdurbin(a.data(), k.data(), acorr.data(), order);
    const double gain      = std::sqrt(std::max(0.0, static_cast<double>(acorr[0]) * static_cast<double>(dur.im) / w_sum));
    const bool ok          = icstdsp::AudioAnalysis::lpctolsf(lsf.data(), a.data(), order, 1024, lsf_work.data());
    REQUIRE(ok);

    // Compute normalized residual via lpanalyze
    std::vector<float> res_f(static_cast<size_t>(n), 0.0f);
    for (int i = 0; i < n; ++i) {
        res_f[static_cast<size_t>(i)] = static_cast<float>(sig[static_cast<size_t>(i)]);
    }
    std::vector<float> c_fir(static_cast<size_t>(order), 0.0f);
    std::vector<float> fir_work(static_cast<size_t>(icstdsp::AudioAnalysis::lpanalyze_worksize(order)), 0.0f);
    icstdsp::AudioAnalysis::lpanalyze(res_f.data(), c_fir.data(), a.data(), n, order, fir_work.data());

    analysis_result out;
    out.lsf_packet.push_back(gain);
    out.lat_packet.push_back(gain);
    for (int i = 0; i < order; ++i) {
        out.lsf_packet.push_back(static_cast<double>(lsf[static_cast<size_t>(i)]));
        out.lat_packet.push_back(k[static_cast<size_t>(i)]);
    }
    out.raw_residual.resize(static_cast<size_t>(n), 0.0);
    for (int i = 0; i < n; ++i) {
        out.raw_residual[static_cast<size_t>(i)] = static_cast<double>(res_f[static_cast<size_t>(i)]);
    }
    return out;
}

bool all_finite_bounded(const std::vector<double>& v, double bound)
{
    for (double x : v) {
        if (!std::isfinite(x) || std::abs(x) > bound) {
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

SCENARIO("icst_lpc_synth~ resynthesizes LSF and lattice models stably")
{
    ensure_class_registered();

    GIVEN("an icst_lpc_synth~ instance at 48 kHz")
    {
        test_wrapper<icst_lpc_synth> an_instance;
        icst_lpc_synth&              obj = an_instance;
        obj.dspsetup({ 48000.0, 64 });

        WHEN("performing round-trip resynthesis with unnormalized residual (@usegain 0) in LSF and lattice modes")
        {
            const auto target = make_resonant_vowel(4096, 48000.0, 700.0, 1800.0);
            const auto model  = analyze_offline(target, 16);
            const double target_rms = rms_range(target, 1024);

            obj.m_usegain = false;

            // LSF mode
            obj.m_mode = symbol("lsf");
            obj.list_msg(model.lsf_packet, 1);
            const auto out_lsf = process_blocks(obj, model.raw_residual, 64);
            REQUIRE(all_finite_bounded(out_lsf, 1.0));
            const double lsf_rms = rms_range(out_lsf, 1024);
            REQUIRE(lsf_rms > 0.7 * target_rms);
            REQUIRE(lsf_rms < 1.3 * target_rms);

            // Lattice mode
            obj.m_mode = symbol("lattice");
            obj.list_msg(model.lat_packet, 1);
            const auto out_lat = process_blocks(obj, model.raw_residual, 64);
            REQUIRE(all_finite_bounded(out_lat, 1.0));
            const double lat_rms = rms_range(out_lat, 1024);
            REQUIRE(lat_rms > 0.7 * target_rms);
            REQUIRE(lat_rms < 1.3 * target_rms);

            obj.m_usegain = true;
        }

        WHEN("round-tripping a bursty signal with silent pauses and sharp transient (@usegain 0)")
        {
            const auto vowel = make_resonant_vowel(2048, 48000.0, 700.0, 1800.0);
            const auto model = analyze_offline(vowel, 16);

            // Build bursty signal: vowel -> silent gap -> sharp +0.8 transient -> trailing silence
            std::vector<double> bursty(4096, 0.0);
            std::copy(vowel.begin(), vowel.end(), bursty.begin());
            bursty[3072] = 0.8;

            // Compute continuous unnormalized residual for bursty signal
            std::vector<float> res_f(bursty.size(), 0.0f);
            for (size_t i = 0; i < bursty.size(); ++i) {
                res_f[i] = static_cast<float>(bursty[i]);
            }
            // Extract AR polynomial from vowel for lpanalyze
            const int n_v = static_cast<int>(vowel.size());
            std::vector<float> win_v(static_cast<size_t>(n_v), 0.0f);
            for (int i = 0; i < n_v; ++i) {
                const double w = 0.5 * (1.0 - std::cos(k_two_pi * static_cast<double>(i) / static_cast<double>(n_v - 1)));
                win_v[static_cast<size_t>(i)] = static_cast<float>(vowel[static_cast<size_t>(i)] * w);
            }
            std::vector<float> acorr(17, 0.0f);
            std::vector<double> a(17, 0.0);
            std::vector<double> k(16, 0.0);
            icstdsp::BlkDsp::bacorr(acorr.data(), win_v.data(), 17, n_v);
            icstdsp::AudioAnalysis::lpdurbin(a.data(), k.data(), acorr.data(), 16);

            std::vector<float> c_fir(16, 0.0f);
            std::vector<float> fir_work(static_cast<size_t>(icstdsp::AudioAnalysis::lpanalyze_worksize(16)), 0.0f);
            icstdsp::AudioAnalysis::lpanalyze(res_f.data(), c_fir.data(), a.data(), static_cast<int>(bursty.size()), 16, fir_work.data());

            std::vector<double> bursty_res(bursty.size(), 0.0);
            for (size_t i = 0; i < bursty.size(); ++i) {
                bursty_res[i] = static_cast<double>(res_f[i]);
            }

            obj.m_usegain = false;
            obj.m_mode    = symbol("lattice");
            obj.dspsetup({ 48000.0, 64 });
            obj.list_msg(model.lat_packet, 1);

            const auto recon = process_blocks(obj, bursty_res, 64);
            REQUIRE(all_finite_bounded(recon, 1.0));

            // Silent gap [2560..3071] stays cleanly silent (no noise bursts)
            double gap_sq = 0.0;
            for (size_t i = 2560; i < 3072; ++i) {
                gap_sq += recon[i] * recon[i];
            }
            REQUIRE(std::sqrt(gap_sq / 512.0) < 1e-3);

            // Sharp transient at sample 3072 is preserved accurately (~0.8)
            REQUIRE(recon[3072] == Approx(0.8).margin(0.05));

            obj.m_usegain = true;
        }

        WHEN("performing cross-synthesis with noise and sawtooth excitation")
        {
            const auto target = make_resonant_vowel(4096, 48000.0, 650.0, 1900.0);
            const auto model  = analyze_offline(target, 16);

            obj.m_mode = symbol("lsf");
            obj.list_msg(model.lsf_packet, 1);

            const auto noise_out = process_blocks(obj, make_white_noise(4096), 64);
            REQUIRE(all_finite_bounded(noise_out, 10.0));
            REQUIRE(rms_range(noise_out, 512) > 0.02);

            const auto saw_out = process_blocks(obj, make_sawtooth(4096, 110.0, 48000.0), 64);
            REQUIRE(all_finite_bounded(saw_out, 10.0));
            REQUIRE(rms_range(saw_out, 512) > 0.02);
        }

        WHEN("freeze is enabled")
        {
            const auto target_a = make_resonant_vowel(2048, 48000.0, 700.0, 1800.0);
            const auto model_a  = analyze_offline(target_a, 16);

            obj.m_mode   = symbol("lsf");
            obj.m_freeze = false;
            obj.list_msg(model_a.lsf_packet, 1);
            const double gain_a = obj.last_accepted_gain();
            REQUIRE(gain_a > 1e-4);

            obj.m_freeze = true;
            atoms zero_packet(17, 0.0);
            obj.list_msg(zero_packet, 1);
            REQUIRE(obj.last_accepted_gain() == Approx(gain_a));

            const auto frozen_out = process_blocks(obj, make_sawtooth(1024, 150.0, 48000.0), 64);
            REQUIRE(all_finite_bounded(frozen_out, 10.0));
            REQUIRE(rms_range(frozen_out, 256) > 0.01);

            // Unfreeze and accept zero gain packet -> output decays to silence
            obj.m_freeze = false;
            obj.list_msg(zero_packet, 1);
            REQUIRE(obj.last_accepted_gain() == Approx(0.0).margin(1e-9));
            const auto unfrozen_out = process_blocks(obj, make_sawtooth(2048, 150.0, 48000.0), 64);
            REQUIRE(all_finite_bounded(unfrozen_out, 10.0));
            REQUIRE(rms_range(unfrozen_out, 1536) < 1e-3);
        }

        WHEN("receiving malformed, out-of-range, unsorted, or NaN/Inf coefficient packets")
        {
            const double nan_v = std::numeric_limits<double>::quiet_NaN();
            const double inf_v = std::numeric_limits<double>::infinity();

            // Pathological LSF packet
            obj.m_mode = symbol("lsf");
            atoms bad_lsf;
            bad_lsf.push_back(0.5);
            for (int i = 0; i < 16; ++i) {
                if (i == 0) {
                    bad_lsf.push_back(nan_v);
                }
                else if (i == 1) {
                    bad_lsf.push_back(inf_v);
                }
                else if (i % 2 == 0) {
                    bad_lsf.push_back(0.95); // out of (0, 0.5)
                }
                else {
                    bad_lsf.push_back(-0.2); // negative & unsorted
                }
            }
            obj.list_msg(bad_lsf, 1);
            const auto san_lsf = obj.last_accepted_coeffs();
            REQUIRE(san_lsf.size() == 16);
            for (size_t i = 0; i < san_lsf.size(); ++i) {
                REQUIRE(std::isfinite(san_lsf[i]));
                REQUIRE(san_lsf[i] >= 0.001 - 1e-9);
                REQUIRE(san_lsf[i] <= 0.499 + 1e-9);
                if (i > 0) {
                    REQUIRE(san_lsf[i] >= san_lsf[i - 1] + 0.001 - 1e-9);
                }
            }
            const auto out_bad_lsf = process_blocks(obj, make_white_noise(4096), 64);
            REQUIRE(all_finite_bounded(out_bad_lsf, 100.0));

            // Pathological lattice packet
            obj.m_mode = symbol("lattice");
            atoms bad_lat;
            bad_lat.push_back(0.2);
            for (int i = 0; i < 16; ++i) {
                if (i == 0) {
                    bad_lat.push_back(nan_v);
                }
                else if (i == 1) {
                    bad_lat.push_back(inf_v);
                }
                else {
                    bad_lat.push_back((i % 2 == 0) ? 2.5 : -3.0);
                }
            }
            obj.list_msg(bad_lat, 1);
            const auto san_lat = obj.last_accepted_coeffs();
            REQUIRE(san_lat.size() == 16);
            for (double v : san_lat) {
                REQUIRE(std::isfinite(v));
                REQUIRE(std::abs(v) <= 0.995 + 1e-9);
            }
            const auto out_bad_lat = process_blocks(obj, make_white_noise(4096), 64);
            REQUIRE(all_finite_bounded(out_bad_lat, 100.0));
        }

        WHEN("linearly morphing between two distinct vocal LSF snapshots (t = 0.0 .. 1.0) and closely spaced LSFs")
        {
            const auto vowel_a = make_resonant_vowel(4096, 48000.0, 730.0, 1090.0);
            const auto vowel_i = make_resonant_vowel(4096, 48000.0, 300.0, 2250.0);
            const auto model_a = analyze_offline(vowel_a, 16);
            const auto model_i = analyze_offline(vowel_i, 16);

            obj.m_mode   = symbol("lsf");
            obj.m_freeze = false;

            const auto saw = make_sawtooth(256, 120.0, 48000.0);
            for (int step = 0; step <= 20; ++step) {
                const double t = static_cast<double>(step) / 20.0;
                atoms morphed;
                morphed.reserve(17);
                for (size_t k = 0; k < 17; ++k) {
                    const double va = static_cast<double>(model_a.lsf_packet[k]);
                    const double vi = static_cast<double>(model_i.lsf_packet[k]);
                    morphed.push_back(va * (1.0 - t) + vi * t);
                }
                obj.list_msg(morphed, 1);
                const auto out = process_blocks(obj, saw, 64);
                REQUIRE(all_finite_bounded(out, 1.0));
                REQUIRE(rms_range(out, 64) > 0.005);
            }

            // Closely spaced LSF pairs (0.0002 apart) must be sanitized and stay bounded below 0 dBFS
            atoms tight_lsf;
            tight_lsf.push_back(0.25);
            for (int i = 0; i < 16; ++i) {
                tight_lsf.push_back(0.01 + 0.0002 * static_cast<double>(i));
            }
            obj.list_msg(tight_lsf, 1);
            const auto san = obj.last_accepted_coeffs();
            for (size_t i = 1; i < san.size(); ++i) {
                REQUIRE(san[i] - san[i - 1] >= 0.001 - 1e-9);
            }
            const auto out_tight = process_blocks(obj, make_sawtooth(2048, 110.0, 48000.0), 64);
            REQUIRE(all_finite_bounded(out_tight, 1.0));
        }

        WHEN("morphing the exact preloaded /a/ and /i/ help-patch presets in both LSF and lattice modes (@usegain 1)")
        {
            const std::vector<double> lsf_a = {
                0.018, 0.015, 0.0227, 0.0509, 0.0699, 0.1261, 0.1663, 0.1971, 0.2284,
                0.2608, 0.2893, 0.3197, 0.3497, 0.3826, 0.41, 0.4417, 0.4703
            };
            const std::vector<double> lsf_i = {
                0.012, 0.0067, 0.0252, 0.0559, 0.0672, 0.1202, 0.1639, 0.196, 0.227,
                0.2601, 0.2885, 0.3193, 0.3491, 0.3823, 0.4097, 0.4416, 0.4702
            };
            const std::vector<double> lat_a = {
                0.018, -0.9836, 0.0593, 0.4128, 0.3682, 0.2695, 0.0969, -0.0489, -0.0896,
                -0.0864, -0.0541, 0.0537, 0.1197, 0.1257, 0.1290, 0.0558, 0.0668
            };
            const std::vector<double> lat_i = {
                0.012, -0.9932, 0.0054, 0.3514, 0.2692, 0.1102, -0.0893, -0.1927, -0.1678,
                -0.1026, -0.0229, 0.1002, 0.1542, 0.1395, 0.1257, 0.0476, 0.0685
            };

            // Sawtooth excitation at 110 Hz, amplitude 0.7 (matching help patch)
            auto saw = make_sawtooth(4096, 110.0, 48000.0);
            for (double& s : saw) {
                s *= 0.7;
            }

            const std::vector<double> morph_points = { 0.0, 0.5, 1.0 };

            // 1. LSF presets
            obj.m_mode    = symbol("lsf");
            obj.m_usegain = true;
            obj.m_freeze  = false;
            obj.dspsetup({ 48000.0, 64 });
            std::vector<double> lsf_rms_vals;
            for (double t : morph_points) {
                atoms pkt;
                pkt.reserve(17);
                for (size_t k = 0; k < 17; ++k) {
                    pkt.push_back(lsf_a[k] * (1.0 - t) + lsf_i[k] * t);
                }
                obj.list_msg(pkt, 1);
                const auto out = process_blocks(obj, saw, 64);
                REQUIRE(all_finite_bounded(out, 1.0));
                double peak = 0.0;
                for (size_t i = 512; i < out.size(); ++i) {
                    peak = std::max(peak, std::abs(out[i]));
                }
                REQUIRE(peak > 0.05);
                REQUIRE(peak < 0.85);
                lsf_rms_vals.push_back(rms_range(out, 512));
            }
            REQUIRE(std::abs(lsf_rms_vals[0] - lsf_rms_vals[2]) > 0.02);

            // 2. Lattice presets
            obj.m_mode    = symbol("lattice");
            obj.m_usegain = true;
            obj.m_freeze  = false;
            obj.dspsetup({ 48000.0, 64 });
            std::vector<double> lat_rms_vals;
            for (double t : morph_points) {
                atoms pkt;
                pkt.reserve(17);
                for (size_t k = 0; k < 17; ++k) {
                    pkt.push_back(lat_a[k] * (1.0 - t) + lat_i[k] * t);
                }
                obj.list_msg(pkt, 1);
                const auto out = process_blocks(obj, saw, 64);
                REQUIRE(all_finite_bounded(out, 1.0));
                double peak = 0.0;
                for (size_t i = 512; i < out.size(); ++i) {
                    peak = std::max(peak, std::abs(out[i]));
                }
                REQUIRE(peak > 0.05);
                REQUIRE(peak < 0.85);
                lat_rms_vals.push_back(rms_range(out, 512));
            }
            REQUIRE(std::abs(lat_rms_vals[0] - lat_rms_vals[2]) > 0.02);
        }

        WHEN("performing dynamic multi-hop round-trip resynthesis at order 24 in both LSF and lattice modes")
        {
            // Dynamic percussive + tonal signal (mimicking drumLoop / anton) with hop-by-hop model updates
            constexpr double sr    = 48000.0;
            constexpr size_t total = 8192;
            constexpr int    order = 24;
            constexpr int    n     = 1024;
            constexpr int    hop   = 256;

            std::vector<double> sig(total, 0.0);
            for (size_t i = 0; i < total; ++i) {
                const double t   = static_cast<double>(i) / sr;
                const double env = std::exp(-static_cast<double>(i % 2048) / 350.0);
                const double thump = 0.65 * env * std::sin(k_two_pi * (75.0 + 180.0 * env) * t);
                const double tone  = 0.20 * std::sin(k_two_pi * 440.0 * t) + 0.12 * std::sin(k_two_pi * 1320.0 * t);
                sig[i] = thump + tone;
            }

            std::vector<float> win(n, 0.0f);
            for (int i = 0; i < n; ++i) {
                win[static_cast<size_t>(i)] = static_cast<float>(0.5 * (1.0 - std::cos(k_two_pi * static_cast<double>(i) / static_cast<double>(n - 1))));
            }
            std::vector<float> lag_w(order + 1, 1.0f);
            for (int l = 1; l <= order; ++l) {
                const double x = k_two_pi * 60.0 * static_cast<double>(l) / sr;
                lag_w[static_cast<size_t>(l)] = static_cast<float>(std::exp(-0.5 * x * x));
            }

            for (const char* mode_name : { "lsf", "lattice" }) {
                obj.m_order   = order;
                obj.m_mode    = symbol(mode_name);
                obj.m_usegain = false;
                obj.m_freeze  = false;
                obj.dspsetup({ sr, 64 });

                std::vector<float>  ring(n, 0.0f), frame(n, 0.0f), acorr(order + 1, 0.0f), fir_c(order, 0.0f);
                std::vector<double> a(order + 1, 0.0), k_vec(order, 0.0);
                a[0] = 1.0;
                std::vector<float> lsf(order, 0.0f);
                std::vector<float> fir_work(static_cast<size_t>(icstdsp::AudioAnalysis::lpanalyze_worksize(order)), 0.0f);
                std::vector<float> lsf_work(static_cast<size_t>(icstdsp::AudioAnalysis::lpctolsf_worksize(order, 1024)), 0.0f);

                std::vector<double> recon(total, 0.0);
                int wpos = 0, hopc = 0;

                for (size_t pos = 0; pos + 64 <= total; pos += 64) {
                    std::vector<float> res_f(64, 0.0f);
                    for (int i = 0; i < 64; ++i) {
                        const float xf = static_cast<float>(sig[pos + static_cast<size_t>(i)]);
                        res_f[static_cast<size_t>(i)] = xf;
                        ring[static_cast<size_t>(wpos)] = xf;
                        wpos = (wpos + 1) % n;
                    }
                    icstdsp::AudioAnalysis::lpanalyze(res_f.data(), fir_c.data(), a.data(), 64, order, fir_work.data());

                    std::vector<double> res_d(64, 0.0);
                    for (int i = 0; i < 64; ++i) {
                        res_d[static_cast<size_t>(i)] = static_cast<double>(res_f[static_cast<size_t>(i)]);
                    }
                    const auto block_out = process_blocks(obj, res_d, 64);
                    std::copy(block_out.begin(), block_out.end(), recon.begin() + static_cast<ptrdiff_t>(pos));

                    hopc += 64;
                    if (hopc >= hop) {
                        hopc = 0;
                        const int tail = n - wpos;
                        std::copy_n(ring.data() + wpos, static_cast<size_t>(tail), frame.data());
                        if (wpos > 0) {
                            std::copy_n(ring.data(), static_cast<size_t>(wpos), frame.data() + tail);
                        }
                        double mu = 0.0;
                        for (float v : frame) mu += static_cast<double>(v);
                        mu /= static_cast<double>(n);
                        for (int i = 0; i < n; ++i) {
                            frame[static_cast<size_t>(i)] = static_cast<float>(static_cast<double>(frame[static_cast<size_t>(i)]) - mu) * win[static_cast<size_t>(i)];
                        }
                        icstdsp::BlkDsp::bacorr(acorr.data(), frame.data(), order + 1, n);
                        acorr[0] *= 1.001f;
                        for (int l = 1; l <= order; ++l) {
                            acorr[static_cast<size_t>(l)] *= lag_w[static_cast<size_t>(l)];
                        }
                        icstdsp::AudioAnalysis::lpdurbin(a.data(), k_vec.data(), acorr.data(), order);

                        atoms pkt;
                        pkt.reserve(static_cast<size_t>(order + 1));
                        pkt.push_back(0.05);
                        if (std::string(mode_name) == "lsf") {
                            if (icstdsp::AudioAnalysis::lpctolsf(lsf.data(), a.data(), order, 1024, lsf_work.data())) {
                                for (int i = 0; i < order; ++i) pkt.push_back(static_cast<double>(lsf[static_cast<size_t>(i)]));
                                obj.list_msg(pkt, 1);
                            }
                        }
                        else {
                            for (int i = 0; i < order; ++i) pkt.push_back(k_vec[static_cast<size_t>(i)]);
                            obj.list_msg(pkt, 1);
                        }
                    }
                }

                REQUIRE(all_finite_bounded(recon, 1.0));
                double err_sq = 0.0, ref_sq = 0.0;
                for (size_t i = 2048; i < total; ++i) {
                    const double d = recon[i] - sig[i];
                    err_sq += d * d;
                    ref_sq += sig[i] * sig[i];
                }
                const double snr_db = 10.0 * std::log10(ref_sq / std::max(err_sq, 1e-12));
                REQUIRE(snr_db > 12.0);
            }

            obj.m_order   = 16;
            obj.m_usegain = true;
        }

        WHEN("clear and dspsetup sample-rate changes occur")
        {
            const auto target = make_resonant_vowel(2048, 48000.0, 700.0, 1800.0);
            const auto model  = analyze_offline(target, 16);
            obj.m_mode = symbol("lsf");
            obj.list_msg(model.lsf_packet, 1);
            process_blocks(obj, make_white_noise(1024), 64);

            obj.clear();
            const auto sil_out = process_blocks(obj, std::vector<double>(512, 0.0), 64);
            REQUIRE(all_finite_bounded(sil_out, 1e-6));

            obj.dspsetup({ 96000.0, 128 });
            obj.list_msg(model.lsf_packet, 1);
            const auto out96 = process_blocks(obj, make_sawtooth(2048, 120.0, 96000.0), 128);
            REQUIRE(all_finite_bounded(out96, 10.0));
            REQUIRE(rms_range(out96, 512) > 0.01);
        }
    }
}
