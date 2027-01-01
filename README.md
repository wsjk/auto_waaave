# auto_waaave
audio reactive version of waaave_pool

## How to use it

An illustrated guide to the controls, with example patches, audio reactivity, the motion looper, the randomizer and reference tables:

- [Read it here](docs/auto-waaave-guide.md)
- [PDF](docs/auto-waaave-guide.pdf), to print
- [HTML](docs/auto-waaave-guide.html), one file to download and open in a browser

## App menu on the Pi

`pi/switch_apps.py` starts auto_waaave at boot and switches to other VSERPI apps with only the nanoKONTROL2. Light the five buttons
rewind, forward, stop, play and record to open the menu. Track left and right move, cycle selects. The menu also has reboot and shut down.

It lists the apps in `APPS` at the top of the script and expects them, already built, in `~/openFrameworks/apps/myApps`. To install it, copy
it to `/home/pi` and put this at the end of `~/.bashrc`, in place of any lines that start an app. The Pi must log in to its console by itself:

```bash
if [ "$(tty)" = /dev/tty1 ]; then
    python3 /home/pi/switch_apps.py
fi
```
