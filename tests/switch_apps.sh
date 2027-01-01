#!/bin/sh
# Test pi/switch_apps.py on a laptop, with two fake apps and a fake controller. Takes about 20 seconds.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
T=$(mktemp -d); export HOME="$T" T
A=AUTO_WAAAVE_4_5; B=AUTO_MESH_0
if pgrep -x $A > /dev/null || pgrep -x $B > /dev/null; then echo "an app is already running" >&2; exit 1; fi
pid=
trap 'kill $pid $(cat "$T/dump") 2>/dev/null || true; pkill -x $A || true; pkill -x $B || true; rm -rf "${T:?}"' EXIT
mkdir "$T/path"
for a in $A $B; do
    mkdir -p "$T/openFrameworks/apps/myApps/$a/bin"
    printf '#include <signal.h>\n#include <unistd.h>\nint main(){signal(SIGINT,SIG_DFL);sleep(100);}\n' | cc -x c - -o "$T/openFrameworks/apps/myApps/$a/bin/$a"
done
: > "$T/midi"
printf '#!/bin/sh\necho $$ > "$T/dump"\nexec tail -n +1 -f "$T/midi"\n' > "$T/path/aseqdump"
printf '#!/bin/sh\nshift\nexec "$@"\n' > "$T/path/stdbuf"
chmod +x "$T/path/"*
PATH="$T/path:$PATH" python3 "$ROOT/pi/switch_apps.py" > "$T/log" & pid=$!

press() { v=$1; shift; for c in "$@"; do printf ' 20:0   Control change          0, controller %s, value %s\n' "$c" "$v" >> "$T/midi"; done; }
expect() { # name, app that must run, app that must not
    sleep 2
    if pgrep -x "$2" > /dev/null && ! pgrep -x "$3" > /dev/null; then echo "ok   $1"; else echo "FAIL $1"; cat "$T/log"; exit 1; fi
}
expect "starts auto_waaave" $A $B
press 127 41 42 43 44 46 60;    expect "four of the five do nothing" $A $B
press 127 45;                   expect "the fifth swaps to AUTO_MESH" $B $A
press 0 45; press 127 45;       expect "a gesture during the swap is ignored" $B $A
sleep 3;                        expect "lit buttons do not swap again" $B $A
press 0 41 42 43 44 45;         expect "turning them off does nothing" $B $A
press 127 45 43 41 44 42;       expect "swaps back, in any order" $A $B
sleep 4; pkill -x $A; press 0 41; press 127 41; expect "brings an app back after a crash" $A $B
