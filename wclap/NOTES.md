# Chameleon

A WCLAP port of [Chameleon](https://github.com/GuitarML/Chameleon) by GuitarML (GPL-3.0, version 1.2.0). It is not an official build.

Build: `scripts/build-port.sh ../chameleon` in `circuit-forge`, after
`git submodule update --init modules/{RTNeural,json,libsamplerate}` and the same for `modules/xsimd` in `modules/RTNeural`.

## What works

Tried by script in the kit's test page: all knobs, the tone switch, states with the editor open and after reopening, with the audio running
and suspended.

The sound was compared with the unchanged original, built natively with its own JUCE: 51 renders with the three tones, moving knobs and
switching while playing, at 44.1 to 192 kHz with blocks of 1 to 1000 samples. These sources, also built natively, gave the same
samples before the resampler was changed. With it they are one sample later at 44.1 and 48 kHz and differ by -77 dB, as much as the original
from itself when its input changes in the last bit. At 96 and 192 kHz the original drops blocks.
`module.wasm` differs from it by -78 dB on average, as much as the original from itself when its input changes in the last bit: these
networks feed their output back.

As in the original, the filter against direct current only runs on the left channel.

## What was changed

- The equaliser follows its knobs with the editor closed, too. In the original only the editor set it.
- Switching the tone builds new networks while the old ones play, and exchanges them. The original wrote into the ones that were playing.
- A state with a tone that doesn't exist gets the first one, and a parameter that isn't a number its default.
- `Eq4Band` is written anew. The original's is based on 4BandEQ by Michael Gruhn, whose terms are no free licence. The same three
  filters and gains, and the same samples.
- `myLookAndFeel`, which draws the knobs, is written anew: it named another author and no licence.
- Input samples that are no numbers become 0, and the rest is limited to +40 dBFS. In the original one such sample silenced the plugin for good.
  A reset clears networks, filters and resampler.
- `Resampler.h` takes the place of `chowdsp::ResampledProcess`, which runs the network at 44.1 kHz: at 88.2 kHz and more that one dropped whole
  blocks. The converter is the same, libsamplerate. The delay is constant now, reported to the host (41 samples at 44.1, 44 at 48, 87 at 96 and 173 at 192 kHz),
  and the same when switched off.
- With `CHAMELEON_HEADLESS` there is no editor: `module.wasm` plays, `ui.wasm` holds a second processor that is only edited and shown.

The README tells of a folder with models to replace. That is of an earlier version, 1.2.0 doesn't read one either.

xsimd's SSE code runs on WebAssembly's 128 bit SIMD through Emscripten's headers.
