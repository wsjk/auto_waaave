# auto_waaave

Audio and MIDI reactive video feedback for a **Raspberry Pi 3B** (openFrameworks 0.10.0, GCC 6.3, OpenGL ES 2). It must keep running
there at 30 fps. Pull requests go to this fork (`gh --repo wsjk/auto_waaave`), not to the repository it was forked from.

## Commands

| Task | Command |
|---|---|
| Test on a laptop (about a minute) | `tests/run.sh test`, or `tests/run.sh test <session>` |
| Test the app menu on a laptop (a minute) | `tests/switch_apps.sh` |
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
| `src/InputDevices.h` | picks the video and audio inputs by name, not by USB port, and notices when the microphone is unplugged |
| `src/AudioAnalyzer.h` | turns the sound into the low, mid and high levels |
| `src/FrameProfiler.h` | `AW_PROFILE=1` or `gpu` prints the time per stage |
| `bin/data/shadersES2/` | the shaders |

### On the Pi only (`pi/`)

| File | What |
|---|---|
| `pi/switch_apps.py` | starts the app at boot. Rewind, forward, stop, play and record lit together open a menu of the VSERPI apps, reboot and shut down: track moves, cycle selects |
| `pi/patch_auto_mesh.py` | makes AUTO_MESH choose the same video and audio inputs as auto_waaave |
| `pi/patch_auto_mesh_speed.py` | makes AUTO_MESH hold 30 fps: it makes noise images only when they are used |
| `pi/patch_video_input.py` | makes the other apps open the HDMI stick before a webcam |

The other apps are not in this repo. Both patch scripts copy `src/InputDevices.h` into them, so a change to that file does not reach them by itself.

## Rules

- `ofApp.cpp` and `ofApp.h` have Windows line endings (CRLF). Keep them.
- No spaces in names under `src/`: `make` on the Pi fails.
- `midibizOld()`, `ofApp-old.cpp.txt` and the committed `bin/` and `obj/` builds are leftovers. Do not edit them.
- MIDI arrives on another thread. Only touch `newMessages` with `midiMutex` held.
- Audio arrives on a thread with realtime priority. Never let it run without a pause, also when its device is gone: that can freeze the
  whole app on the Pi. `AudioInput` takes care of it, so open audio only through `openAudioSource()`.
- After a change to the inputs, unplug the microphone while the app runs on the Pi (`unplug-test` in the skill).
- A knob takes over a stored value when it reaches or passes it. New knob layers use `follow()` in `knobMoved()` to get the same.
- The five lit buttons that open the menu must not get another meaning in the app.
- The Pi boots into a desktop on console 7, and the menu switches to console 1. Never let an app print there: drawing the text delayed the
  sound input by more than 14 seconds.
- Every full-screen pass costs a few ms of the 33 ms per frame on the Pi. Add work to an existing pass instead.
- Branch `optimize` (PR #6) does not compile and breaks audio reactivity. Do not merge it.

## Controls and guide

The control map with MIDI CC numbers is in the reference tables at the end of [docs/auto-waaave-guide.md](docs/auto-waaave-guide.md).
When a control changes, edit `docs/guide/content.py` and run `docs/guide/make_guide.py` (needs Google Chrome). It writes the
Markdown, HTML and PDF guides, and stops if a page is too long for the PDF. Do not edit those three by hand.

The pictures in `docs/guide/img/` were rendered once with the real app code and a drawn test scene. A change that alters the picture
makes them out of date.
