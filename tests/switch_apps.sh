#!/bin/sh
# Test pi/switch_apps.py on a laptop, with fake apps, a fake controller and a file as the screen. Takes about a minute.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
T=$(mktemp -d); export HOME="$T" T
A=AUTO_WAAAVE_4_5; B=AUTO_MESH_0; C=PHOSPHORM_4
if pgrep -x "$A|$B|$C" > /dev/null; then echo "an app is already running" >&2; exit 1; fi
pid=
trap 'kill $pid $(cat "$T/dump") 2>/dev/null || true; pkill -x "$A|$B|$C" || true; rm -rf "${T:?}"' EXIT
mkdir "$T/path"
for a in $A $B $C; do
    mkdir -p "$T/openFrameworks/apps/myApps/$a/bin"
    printf '#include <signal.h>\n#include <unistd.h>\nint main(){signal(SIGINT,SIG_DFL);sleep(100);}\n' |
        cc -x c - -o "$T/openFrameworks/apps/myApps/$a/bin/$a"
done
: > "$T/midi"
printf '#!/bin/sh\necho $$ > "$T/dump"\nexec tail -n +1 -f "$T/midi"\n' > "$T/path/aseqdump"
printf '#!/bin/sh\nshift\nexec "$@"\n' > "$T/path/stdbuf"
# writes down what it was asked, and refuses a reboot
printf '#!/bin/sh\necho "$*" >> "$T/sudo"\n[ "$3" != reboot ]\n' > "$T/path/sudo"
chmod +x "$T/path/"*
PATH="$T/path:$PATH" PYTHONDONTWRITEBYTECODE=1 python3 -c 'import sys; sys.path.insert(0, sys.argv[1])
import switch_apps; switch_apps.SCREEN = sys.argv[2]; switch_apps.LOG = sys.argv[2] + ".log"; switch_apps.main()' "$ROOT/pi" "$T/screen" > "$T/log" & pid=$!

press() { v=$1; shift; for c in "$@"; do printf ' 20:0   Control change          0, controller %s, value %s\n' "$c" "$v" >> "$T/midi"; done; }
fail() { echo "FAIL $1"; cat "$T/log"; exit 1; }
app() { # what, the only app that must run ("" = none)
    sleep 2; now=$(ps -axo comm | sed 's,.*/,,' | grep -xE "$A|$B|$C" || true)
    [ "$now" = "$2" ] && echo "ok   $1" || fail "$1: '$now' runs, not '$2'"
}
marked() { sleep 1.5; grep -q "> $2 " "$T/screen" && echo "ok   $1" || { cat "$T/screen"; fail "$1"; }; }
all="41 42 43 44 45"
app "starts auto_waaave" $A
press 127 $all;                 app "buttons are ignored while it starts" $A
sleep 4; press 0 41; press 127 46 58 59; app "four lit, track and cycle do nothing in an app" $A
press 127 41;                   app "the fifth stops the app" ""
marked "the menu marks the last app" "auto waaave"
press 127 59;                   marked "track right moves down" "auto mesh"
press 0 59; press 127 58; press 0 58; marked "going up, a light that goes off counts too" "auto waaave"
press 127 59 46;                app "cycle starts the marked app" $B
sleep 5; press 0 $all;          app "turning the five off does nothing" $B
press 127 $all; sleep 2; press 0 58 58 58 58 58 46; app "the list wraps around" $C
sleep 5; pkill -x $C; sleep 1;  marked "an app that ends brings the menu" "phosphorm"
"$T/openFrameworks/apps/myApps/$B/bin/$B" & sleep 2; press 0 46 59 46
app "an app started by hand closes the menu" $B
sleep 4; press 0 $all; press 127 $all; sleep 2; press 0 59 46; sleep 6
marked "an app that is not installed brings the menu" "generic geometry utility"
press 0 59 46;                  marked "a refused reboot goes back to the menu" "reboot"
grep -q "systemctl reboot" "$T/sudo" || fail "reboot was not asked for"
press 0 59 46; sleep 2; grep -q "systemctl poweroff" "$T/sudo" && grep -q "Shutting down" "$T/screen" && echo "ok   shut down" || fail "shut down"
