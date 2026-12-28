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

## Did it get faster? (Raspberry Pi 3B only)

    tests/run.sh bench

Stop the app first. It times the old and new `draw()` on the Pi's GPU. A laptop
GPU says nothing useful about the Pi, so ignore the numbers it prints there.

Then profile the real app, with camera and controller plugged in:

    AW_PROFILE=1 bin/AUTO_WAAAVE_4_5     # CPU time per stage, and fps
    AW_PROFILE=gpu bin/AUTO_WAAAVE_4_5   # GPU time charged to each stage
