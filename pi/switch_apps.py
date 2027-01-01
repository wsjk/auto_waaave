#!/usr/bin/env python3
"""Run auto_waaave on the Pi, and choose another VSERPI app from a menu, with only the nanoKONTROL2.

Menu: light rewind, forward, stop, play and record, all five. The app stops and the list appears on the screen.
Track left and right move, cycle selects. The list ends with reboot and shut down. The menu also appears when an app ends by itself.
The buttons are toggles: in the menu every press counts, whether the light goes on or off.
Runs on the Pi's Python 3.5.
"""
import os
import queue
import re
import subprocess
import threading
import time

APPS = ["AUTO_WAAAVE_4_5", "AUTO_MESH_0", "SPECTRAL_MESH_4_5", "WAAAVE_POOL_4_5", "ARTIFICIAL_LIFE_4_5",
        "TEMPORAL_VORTEX_4_5", "CHROMATIC_ABERRATION_4_5", "CONVOLUTIONAL_CHAOS_0", "PHOSPHORM_4",
        "GENERIC_GEOMETRY_UTILITY_0"]       # the first one runs at startup
POWER = ["reboot", "shut down"]
ENTRIES = APPS + POWER
FOLDER = os.path.expanduser("~/openFrameworks/apps/myApps")
LOG = "/tmp/switch_apps.log"     # of the last app. They print so much that the visible console slows them down
SCREEN = "/dev/tty1"        # the apps draw over it
FONT = "Lat15-TerminusBold28x14"        # 17 lines of 51 letters at 720x480
OPEN = {41, 42, 43, 44, 45}
PRESS = {58: "previous", 59: "next", 46: "select"}
SETTLE = 5      # seconds a new app needs to appear; buttons pressed before that are ignored
NAMES = "|".join(app[:15] for app in APPS)      # Linux keeps 15 letters of a program's name

events = queue.Queue()
child = None


def listen():
    """Turn the controller into events. Starts over when the controller is missing."""
    while True:
        lit = set()
        dump = subprocess.Popen(["stdbuf", "-oL", "aseqdump", "-p", "nanoKONTROL2"], stdin=subprocess.DEVNULL,
                                stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, universal_newlines=True)
        for line in dump.stdout:
            m = re.search(r"Control change .*controller (\d+), value (\d+)", line)
            if not m:
                continue
            control, value = int(m.group(1)), int(m.group(2))
            if control in PRESS:
                events.put(PRESS[control])
            elif control in OPEN:
                before = len(lit)
                (lit.add if value else lit.discard)(control)
                if before < len(lit) == len(OPEN):
                    events.put("open")
        dump.wait()
        time.sleep(2)


def clear_events():
    while not events.empty():
        events.get()


def next_event():
    try:
        return events.get(timeout=1)
    except queue.Empty:
        return None


def running():
    """Any of the apps, also one that was started by hand."""
    if child and child.poll() is None:
        return True
    return subprocess.call(["pgrep", "-x", NAMES], stdout=subprocess.DEVNULL) == 0


def stop():
    """Wait until it is gone: two apps cannot share the video input."""
    for signal, seconds in (("-INT", 8), ("-TERM", 2), ("-KILL", 2)):
        if not running():
            return
        subprocess.call(["pkill", signal, "-x", NAMES])
        end = time.time() + seconds
        while running() and time.time() < end:
            time.sleep(.1)


def start(app):
    global child
    print("switch_apps: starting " + app, flush=True)
    try:
        with open(LOG, "w") as log:
            child = subprocess.Popen(["./bin/" + app], cwd=os.path.join(FOLDER, app), stdout=log, stderr=log)
    except OSError as e:        # not installed: nothing runs, so the menu comes back
        print("switch_apps: %s" % e, flush=True)


def show(lines):
    with open(SCREEN, "w") as screen:       # no cursor, never blank, clear
        screen.write("\033[?25l\033[9;0]\033[13]\033[0m\033[2J\033[H" + "\r\n".join(lines))


def draw(chosen, note):
    lines = ["", "%-24sTRACK: move  CYCLE: select" % ("  VSERPI" + note), ""]
    for entry in ENTRIES:
        if entry == POWER[0]:
            lines.append("")
        text = re.sub(r"(_\d+)+$", "", entry).replace("_", " ").lower()
        lines.append("  \033[7m> %-28s\033[0m" % text if entry == chosen else "    " + text)
    show(lines)


def power(entry):
    """Returns only if it was refused."""
    print("switch_apps: " + entry, flush=True)
    if entry == "reboot":
        show(["", "  Rebooting..."])
        command = "reboot"
    else:
        show(["", "  Shutting down...", "", "  Unplug the power when the green light on the", "  Pi has stopped blinking."])
        command = "poweroff"
    if subprocess.call(["sudo", "-n", "systemctl", command]) == 0:
        while True:
            time.sleep(60)      # until the system stops this script


def menu(chosen, note):
    """The chosen app, or None when somebody started one by hand meanwhile."""
    print("switch_apps: menu" + note, flush=True)
    # The Pi boots into a desktop on console 7. Show console 1 instead. Both commands need root.
    subprocess.call(["sudo", "-n", "chvt", "1"])
    subprocess.call(["sudo", "-n", "setfont", "-C", SCREEN, FONT])
    clear_events()
    i = ENTRIES.index(chosen)
    while True:
        draw(ENTRIES[i], note)
        event = next_event()
        if running():
            return None
        if event == "select":
            if ENTRIES[i] not in POWER:
                return ENTRIES[i]
            power(ENTRIES[i])
            note = ": refused"
        i = (i + {"previous": -1, "next": 1}.get(event, 0)) % len(ENTRIES)


def main():
    threading.Thread(target=listen, daemon=True).start()
    app = APPS[0]
    if not running():
        start(app)
    while True:
        time.sleep(SETTLE)
        clear_events()
        note = ""
        while next_event() != "open":
            if not running():
                note = ": the app ended"
                break
        stop()
        picked = menu(app, note)
        if picked:
            app = picked
            start(app)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:       # Ctrl-C on a keyboard reaches the app as well
        pass
