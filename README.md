# icst-dsplib-max

Max 8/9 externals wrapping [ZHdK-ICST/icst-dsplib](https://github.com/ZHdK-ICST/icst-dsplib) (`v1.3.2`) via Cycling '74's [`min-api`](https://github.com/Cycling74/min-api) and CMake.

## Externals

| External | `icst-dsplib` Class | Description |
| --- | --- | --- |
| **`icst_delay~`** | `icstdsp::Delay` | Integer-sample delay line with clickless, Doppler-free 3-stage switching (20 ms fade to `zlevel * dry`, refill wait, 20 ms fade to new delay). |
| **`icst_vdelay~`** | `icstdsp::VarDelay` | Fractional 1st-order allpass delay line with smooth block gliding, for sub-sample / sub-millisecond static tuning (tuned comb) and continuous modulation (chorus, vibrato, Doppler). |
| **`icst_f0~`** | `icstdsp::AudioAnalysis::fundamental` | Real-time pitch and uncalibrated per-method tonality tracker supporting four autocorrelation-based estimators (`yin` default, `cs_biased`, `mcleod`, `cs`). |
| **`icst_hilbert~`** | `icstdsp::Hilbert` | Wideband 90-degree phase-splitting Hilbert transformer (< 0.017 deg quadrature error, ~76 dB image rejection) for SSB frequency shifting, phase rotation, and pseudo-stereo. |

All externals print a once-per-class version banner on first load, support `@verbose 1` for control-thread parameter/DSP logging, and respond to the `status` message with a one-line state summary in the Max Console.

## Clone & Build

```bash
git clone --recursive https://github.com/ZHdK-ICST/icst-dsplib-max.git
cd icst-dsplib-max
```

Configure and build (macOS Apple Silicon `arm64`, Release):

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64
cmake --build build --config Release
```

Run unit tests via CTest:

```bash
ctest --test-dir build --output-on-failure
```

Compiled `.mxo` externals are written to `externals/`, and on macOS are automatically ad-hoc code-signed during the post-build step.

## Install into Max 9

Symlink the repository into your Max 9 Packages folder:

```bash
ln -s /Users/spapetti/_LAVORO_ZH/DSP/ICST-DSP/icst-dsplib-max "$HOME/Documents/Max 9/Packages/icst-dsplib"
```

Then restart Max 9 and open `help/icst_vdelay~.maxhelp` (or create `[icst_vdelay~ 1000]`).

## License

2-clause BSD License — see [LICENSE](LICENSE).
