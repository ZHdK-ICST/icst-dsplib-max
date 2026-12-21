# icst-dsplib-max

[![CI](https://github.com/ZHdK-ICST/icst-dsplib-max/actions/workflows/ci.yml/badge.svg)](https://github.com/ZHdK-ICST/icst-dsplib-max/actions/workflows/ci.yml)
[![Release](https://github.com/ZHdK-ICST/icst-dsplib-max/actions/workflows/release.yml/badge.svg)](https://github.com/ZHdK-ICST/icst-dsplib-max/releases)

Max 8/9 externals (`v0.2.0`) wrapping [ZHdK-ICST/icst-dsplib](https://github.com/ZHdK-ICST/icst-dsplib) (`v1.3.2`) via Cycling '74's [`min-api`](https://github.com/Cycling74/min-api) and CMake.

## Externals

| External | `icst-dsplib` Class | Description |
| --- | --- | --- |
| **`icst_delay~`** | `icstdsp::Delay` | Integer-sample delay line with clickless, Doppler-free 3-stage switching (20 ms fade to `zlevel * dry`, refill wait, 20 ms fade to new delay). |
| **`icst_vdelay~`** | `icstdsp::VarDelay` | Fractional 1st-order allpass delay line with smooth block gliding, for sub-sample / sub-millisecond static tuning (tuned comb) and continuous modulation (chorus, vibrato, Doppler). |
| **`icst_f0~`** | `icstdsp::AudioAnalysis::fundamental` | Real-time pitch and uncalibrated per-method tonality tracker supporting four autocorrelation-based estimators (`yin` default, `cs_biased`, `mcleod`, `cs`). |
| **`icst_hilbert~`** | `icstdsp::Hilbert` | Wideband 90-degree phase-splitting Hilbert transformer (< 0.017 deg quadrature error, ~76 dB image rejection, Max-compatible `I`/`Q` polarity) for SSB frequency shifting and pseudo-stereo. |
| **`icst_lpc_analyze~`** | `icstdsp::AudioAnalysis` (`lpdurbin`, `lpanalyze`, `lpctolsf`) | Real-time LPC analyzer extracting spectral envelope models as Line Spectral Frequencies (LSF, in `(0, 0.5)` fs) or lattice reflection coefficients, plus the unnormalized prediction residual. |
| **`icst_lpc_synth~`** | `icstdsp::AudioAnalysis` (`lpssynth`, `lplsynth`) | Real-time all-pole LPC resynthesizer with smooth block-gliding LSF or lattice interpolation, `@usegain` control, and envelope freeze for cross-synthesis and vocal morphing. |
| **`icst_nlms~`** | `icstdsp::AudioAnalysis::nlms` | Real-time Normalized Least Mean Squares (NLMS) adaptive FIR filter (time-domain, practical up to 1024 taps) for system identification, reference-based interference/echo cancellation, and Adaptive Line Enhancement (ALE). |

All externals print a once-per-class version banner on first load, support `@verbose 1` for control-thread parameter/DSP logging, and respond to the `status` message with a one-line state summary in the Max Console.

## Quick Install (Prebuilt Release)

1. Download `icst-dsplib-max-vX.Y.Z.zip` from [GitHub Releases](https://github.com/ZHdK-ICST/icst-dsplib-max/releases).
2. Unzip the `icst-dsplib-max/` folder into `~/Documents/Max 9/Packages/` (macOS) or `%USERPROFILE%\Documents\Max 9\Packages\` (Windows). Use `Max 8` in place of `Max 9` for Max 8.
3. **macOS Gatekeeper note:** because CI builds are ad-hoc signed (not Apple notarized), run the following if macOS blocks loading the `.mxo` externals:
   ```bash
   xattr -dr com.apple.quarantine ~/Documents/Max\ 9/Packages/icst-dsplib-max
   ```
4. Restart Max and open **`Extras → ICST DSP Library Overview`**.

## Build from Source

```bash
git clone --recursive https://github.com/ZHdK-ICST/icst-dsplib-max.git
cd icst-dsplib-max
```

### macOS (Apple Silicon `arm64`, local build)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

### macOS Universal Binary (`x86_64;arm64`)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64" -DICSTDSP_USE_SSE2=OFF
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

Compiled `.mxo` externals are written to `externals/` and automatically ad-hoc code-signed during the post-build step.

### Windows (MSVC `x64`)

```powershell
cmake -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Compiled `.mxe64` externals are written to `externals/`.

## Install into Max 8 / Max 9

Place or symlink the repository inside your Max `Packages` directory:

- **macOS (Max 9):**
  ```bash
  ln -s /path/to/icst-dsplib-max "$HOME/Documents/Max 9/Packages/icst-dsplib"
  ```
  (Use `Max 8` in place of `Max 9` for Max 8.)
- **Windows:** Copy or create a directory junction (`mklink /J`) to `icst-dsplib-max` inside `%USERPROFILE%\Documents\Max 9\Packages\icst-dsplib` (or `Max 8`).

Restart Max, then open **`Extras -> ICST DSP Library Overview`** to browse all externals and launch their interactive `.maxhelp` patches directly.

## License

2-clause BSD License — see [LICENSE](LICENSE).
