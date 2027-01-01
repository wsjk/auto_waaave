#!/usr/bin/env python3
"""Run auto_waaave, and swap it with AUTO_MESH from the nanoKONTROL2.

The swap happens when the last of these five buttons lights up: rewind, forward, stop, play, record.
The buttons are toggles, so a button that was lit before this script started counts only once it is pressed again.
Runs on the Pi's Python 3.5.
"""
import os
import re
import subprocess
import threading
import time

APPS = ["AUTO_WAAAVE_4_5", "AUTO_MESH_0"]       # the first one runs at startup
FOLDER = os.path.expanduser("~/openFrameworks/apps/myApps")
BUTTONS = {41, 42, 43, 44, 45}
SETTLE = 5      # seconds a new app needs to appear; a gesture made before that is ignored

swap = threading.Event()
child = None


def listen():
    """Follow the five buttons. Starts over when the controller is missing."""
    while True:
        lit = set()
        dump = subprocess.Popen(["stdbuf", "-oL", "aseqdump", "-p", "nanoKONTROL2"], stdin=subprocess.DEVNULL,
                                stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, universal_newlines=True)
        for line in dump.stdout:
            m = re.search(r"Control change .*controller (\d+), value (\d+)", line)
            if not m or int(m.group(1)) not in BUTTONS:
                continue
            before = len(lit)
            (lit.add if int(m.group(2)) else lit.discard)(int(m.group(1)))
            if before < len(lit) == len(BUTTONS):
                swap.set()
        dump.wait()
        time.sleep(2)


def running(app):
    """Looks at the system, not at our own child, so that an app started by hand is found too."""
    if child:
        child.poll()        # otherwise an app that ended stays in the process list
    return subprocess.call(["pgrep", "-x", app], stdout=subprocess.DEVNULL) == 0


def stop(app):
    """Wait until it is gone: two apps cannot share the video input."""
    for signal, seconds in (("-INT", 8), ("-TERM", 2), ("-KILL", 2)):
        if running(app):
            subprocess.call(["pkill", signal, "-x", app])
        end = time.time() + seconds
        while running(app):
            if time.time() > end:
                break
            time.sleep(.1)
        else:
            return True
    return False


def start(app):
    global child
    print("switch_apps: starting " + app, flush=True)
    path = os.path.join(FOLDER, app)
    child = subprocess.Popen(["./bin/" + app], cwd=path)


def main():
    threading.Thread(target=listen, daemon=True).start()
    if not any([running(app) for app in APPS]):
        start(APPS[0])
    while True:
        swap.wait()
        target = APPS[1] if running(APPS[0]) else APPS[0]
        if all([stop(app) for app in APPS]):
            start(target)
            time.sleep(SETTLE)
        else:
            print("switch_apps: the old app does not stop", flush=True)
        swap.clear()


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:       # Ctrl-C on a keyboard reaches the app as well
        pass
