#!/bin/sh
# Compare this checkout's ofApp with the legacy one, or time both on this GPU.
#   tests/run.sh test  [scenario...]   pixel comparison (laptop, or Linux + EGL)
#   tests/run.sh bench [scenario...]   ms of GPU work per frame; run on the Pi
# LEGACY_REF picks the reference commit (default: original upload).
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
APP=$ROOT/AUTO_WAAAVE_4_5
OUT=${OUT:-$ROOT/tests/build}
LEGACY_REF=${LEGACY_REF:-d15e201}
MODE=${1:-test}
[ $# -gt 0 ] && shift

if [ "$(uname)" = Darwin ]; then
    GL="-DHARNESS_CGL"; LIBS="-framework OpenGL"
elif [ -d /opt/vc/include ]; then
    GL="-DHARNESS_RPI -I/opt/vc/include -I/opt/vc/include/interface/vcos/pthreads -I/opt/vc/include/interface/vmcs_host/linux"
    LIBS="-L/opt/vc/lib -lbrcmGLESv2 -lbrcmEGL -lbcm_host"
else
    GL=""; LIBS="-lGLESv2 -lEGL"
fi

mkdir -p "$OUT/legacy/src" "$OUT/legacy/data/shadersES2"
for f in src/ofApp.cpp src/ofApp.h; do
    git -C "$ROOT" show "$LEGACY_REF:AUTO_WAAAVE_4_5/$f" > "$OUT/legacy/$f"
done
for f in shader_mixer.vert shader_mixer.frag shaderSharpen.vert shaderSharpen.frag; do
    git -C "$ROOT" show "$LEGACY_REF:AUTO_WAAAVE_4_5/bin/data/shadersES2/$f" > "$OUT/legacy/data/shadersES2/$f"
done

build() { # name, source dir, sources
    # shellcheck disable=SC2086
    c++ -std=c++14 -O2 -w $GL -I"$ROOT/tests/mock_of" -I"$2" "$ROOT/tests/harness.cpp" \
        "$ROOT/tests/mock_of/mock_of.cpp" $3 $LIBS -o "$OUT/$1"
}
build old "$OUT/legacy/src" "$OUT/legacy/src/ofApp.cpp"
build new "$APP/src" "$APP/src/ofApp.cpp $APP/src/MixerShader.cpp"
c++ -std=c++14 -O2 "$ROOT/tests/compare.cpp" -o "$OUT/compare"

[ "$MODE" = bench ] || [ $# -gt 0 ] || "$OUT/new" "$APP/bin/data" recording
[ $# -gt 0 ] || set -- $("$OUT/new" list)
if [ "$MODE" = bench ]; then                      # one at a time, or timings lie
    for s in "$@"; do
        printf 'old '; "$OUT/old" "$OUT/legacy/data" bench "$s"
        printf 'new '; "$OUT/new" "$APP/bin/data" bench "$s"
    done
    exit
fi

# Frames go through FIFOs: a dump is 150 MB per run and nobody reads it.
export OUT APP SHIFT="${SHIFT:-1}"
printf '%s\n' "$@" | xargs -P 4 -n 1 sh -c '
    d=$(mktemp -d "${OUT:?}/fifo.XXXXXX")
    mkfifo "$d/old" "$d/new"
    "$OUT/old" "$OUT/legacy/data" dump "$1" "$d/old" 0 &
    "$OUT/new" "$APP/bin/data" dump "$1" "$d/new" "$SHIFT" &
    # Sharpened feedback is chaotic: flipping one low camera bit in 1% of pixels
    # (JITTER=1) moves the legacy app itself by 3.7%, so allow a bit under that.
    case $1 in sharpen) limits="0.5 3";; *) limits="0.5 1";; esac
    r=$("$OUT/compare" "$d/old" "$d/new" $limits); s=$?
    rm -f "${d:?}/old" "${d:?}/new"; rmdir "$d"
    printf "%-20s %s\n" "$1" "$r"; exit $s' _
