# Runs in the container, /repo mounted read only, after tests/run.sh made the
# legacy copy. Prints instructions per pixel for every fragment shader compiled.
set -e
L=/opt/mesa/lib64 A=/repo/AUTO_WAAAVE_4_5 G=/repo/tests/build/legacy
b() { g++ -std=c++14 -O1 -w -I/opt/mesa/include -I/repo/tests/mock_of -I"$2" /repo/tests/harness.cpp \
      /repo/tests/mock_of/mock_of.cpp $3 -L$L -lEGL -lGLESv2 -Wl,-rpath,$L -o /tmp/$1; }
b old $G/src $G/src/ofApp.cpp & b new $A/src "$A/src/ofApp.cpp $A/src/MixerShader.cpp"; wait
export EGL_PLATFORM=surfaceless LD_PRELOAD=$L/libvc4_noop_drm_shim.so VC4_DEBUG=shaderdb
export LIBGL_DRIVERS_PATH=$L/dri
for v in old new; do
    d=$G/data; [ $v = new ] && d=$A/bin/data
    printf '%s ' $v
    /tmp/$v $d bench "${1:-sharpen}" 2>&1 | awk '/SDB.*FRAG/ {printf "%s ", $6} END {print ""}'
done
