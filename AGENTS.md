# auto_waaave

Audio and MIDI reactive video feedback for a **Raspberry Pi 3B** (openFrameworks 0.10.0, GCC 6.3, OpenGL ES 2). It must keep running
there at 30 fps. Pull requests go to this fork (`gh --repo wsjk/auto_waaave`), not to the repository it was forked from.

## Commands

| Task | Command |
|---|---|
| Test on a laptop (about a minute) | `tests/run.sh test`, or `tests/run.sh test <session>` |
| Check that it compiles for the Pi | see [tests/README.md](tests/README.md) |
| Try or install it on the Pi | the `auto-waaave-hw-test` skill, on the maintainer's laptop |

Run the full test before every push. It compares pictures with the original upload, and checks knobs, looper and randomizer.
If a change alters the picture on purpose, say so in the PR and give the original the same rule in `tests/run.sh`. Do not loosen the limits.

## Where things are (`AUTO_WAAAVE_4_5/`)

| File | What |
|---|---|
| `src/ofApp.cpp` | everything else: `midibiz()` reads MIDI, `knobs` maps the knobs, `parametersAssign()` combines knobs and audio, `draw()` runs the passes |
| `src/MixerShader.*` | picks one of 18 variants of `shader_mixer.frag`, so each frame only pays for what is on |
| `src/Randomizer.h` | the step randomizer |
| `src/FrameProfiler.h` | `AW_PROFILE=1` or `gpu` prints the time per stage |
| `bin/data/shadersES2/` | the shaders |

## Rules

- `ofApp.cpp` and `ofApp.h` have Windows line endings (CRLF). Keep them.
- No spaces in names under `src/`: `make` on the Pi fails.
- `midibizOld()`, `ofApp-old.cpp.txt` and the committed `bin/` and `obj/` builds are leftovers. Do not edit them.
- MIDI arrives on another thread. Only touch `newMessages` with `midiMutex` held.
- A knob takes over a stored value when it reaches or passes it. New knob layers use `follow()` in `knobMoved()` to get the same.
- Every full-screen pass costs a few ms of the 33 ms per frame on the Pi. Add work to an existing pass instead.
- Branch `optimize` (PR #6) does not compile and breaks audio reactivity. Do not merge it.

## Controls (Korg nanoKONTROL2, MIDI CC numbers)

Knobs 16-23: luma key, mix, hue, saturation, brightness, temporal mix, temporal resonance, sharpen.
Sliders 120-127: x, y, z, rotate, hue mod, hue offset, hue LFO, delay.

| Button | Does |
|---|---|
| 32-38, 48-54, 64-70 (S, M, R under sliders 1-7) | range of that slider: x2, x5, x10 for 1-4, and x2, x4, x8 for 6-7. Slider 5 is widest with none lit |
| 39 | knobs set video reactive amounts |
| 55 | looper: on records, off plays the recording from its start |
| 71 | feedforward: the delay line keeps the input instead of the output |
| 43, 44, 42 | knobs set how much low, mid or high audio drives each parameter |
| 43 + 44 | knobs set how random each parameter is |
| 44 + 42 | randomizer settings: 16 steps, 17 slide, 23 pattern (fully left is off) |
| 46 | toroid wrap |
| 41, 45 | horizontal, vertical mirror |
| 58, 59 | clear the picture, reset all parameters |
| 60 | luma key invert **and** brightness invert |
| 61 | mirror wrap **and** saturation invert |
| 62 | hue invert **and** HD crop |

The buttons are toggles: 127 when lit, 0 when not.
