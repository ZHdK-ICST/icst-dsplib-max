# icst-dsplib-max

Max 8/9 externals wrapping [ZHdK-ICST/icst-dsplib](https://github.com/ZHdK-ICST/icst-dsplib) (`v1.3.1`) via Cycling '74's [`min-api`](https://github.com/Cycling74/min-api) and CMake.

## Externals

- **`icst_vdelay~`** — Time-varying fractional delay line using 1st-order allpass interpolation (`icstdsp::VarDelay`), supporting both control-rate block gliding and audio-rate delay modulation.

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
