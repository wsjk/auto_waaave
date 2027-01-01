# Tests

Everything here runs without a camera, a MIDI controller or openFrameworks.
`mock_of/` stands in for the few openFrameworks calls the app makes and draws
through real OpenGL, so the app source itself is what gets tested.

## Did the picture change? (laptop)

    tests/run.sh test                  # all sessions, about a minute
    tests/run.sh test feedback temporal

Each session plays a script of knobs, keys and audio into two builds: the
original upload (`LEGACY_REF`, default `d15e201`) and this checkout. All output
frames are compared pixel by pixel. Needs a C++ compiler and OpenGL (macOS), or
GLES2 and EGL (Linux).

The original drew each frame with the previous frame's knob and audio values.
The current code uses the current ones, so the script reaches it one frame later
(`SHIFT=1`) to make the two line up.

Some control behavior differs from the original on purpose: motion recording,
how knobs catch stored values, smoothing, the center position and the randomizer. A full run
checks those against what they should do instead. For the pictures, `run.sh`
gives its copy of the original the new smoothing and center.

`audio.cpp` plays tones, stereo sound and a kick drum into `AudioAnalyzer` and checks the three
levels, and how soon they react. The sessions set the levels directly, because the original
heard sound differently. `mock_of/ofxFft.h` is a stand-in, so the real FFT only runs on the Pi.

## Does it compile for the Pi? (laptop, Docker)

    docker build -t aw-arm tests/arm
    docker run --rm -v "$PWD/AUTO_WAAAVE_4_5:/app:ro" aw-arm

Compiles the app with GCC 6.3 for ARM against openFrameworks 0.10.1, the
versions the committed Pi binary was built with or closest to. It does not link:
the binary itself is still built on the Pi, with `make` as before.

## How heavy are the shaders? (laptop, Docker)

    docker build -t aw-vc4 tests/vc4       # slow the first time, builds Mesa
    tests/run.sh test default              # extracts the original for comparison
    docker run --rm -v "$PWD:/repo:ro" aw-vc4

Prints instructions per pixel for the Pi 3's GPU, one number per shader the app
compiles. The Pi may use Broadcom's compiler instead of Mesa's, and memory
traffic is not counted, so compare numbers with each other, not with a clock.

## Does the app menu work? (laptop)

    tests/switch_apps.sh               # about a minute

It runs `pi/switch_apps.py` with fake apps, a fake controller and a file as the
screen. Reboot and shut down are only written down, never carried out.

## Did it get faster? (Raspberry Pi 3B only)

    tests/run.sh bench

Stop the app first. It times the old and new `draw()` on the Pi's GPU. A laptop
GPU says nothing useful about the Pi, so ignore the numbers it prints there.

Then profile the real app, with camera and controller plugged in:

    AW_PROFILE=1 bin/AUTO_WAAAVE_4_5     # CPU time per stage, and fps
    AW_PROFILE=gpu bin/AUTO_WAAAVE_4_5   # GPU time charged to each stage
