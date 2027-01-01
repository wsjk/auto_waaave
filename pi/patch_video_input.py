#!/usr/bin/env python3
"""Make the other VSERPI apps open the HDMI stick when a webcam is plugged in too, like auto_waaave.

  patch_video_input.py <InputDevices.h of auto_waaave> <app folder>...

These apps are not in this repo. As they are, they open whichever camera comes first. Build each with "make" afterwards.
AUTO_MESH_0 needs its audio input fixed as well: see patch_auto_mesh.py.
"""
import os
import re
import shutil
import sys

header, folders = sys.argv[1], sys.argv[2:]
for folder in folders:
    src = os.path.join(folder, "src")
    path = os.path.join(src, "ofApp.cpp")
    with open(path, newline="") as f:
        text = f.read()
    if "InputDevices.h" in text:
        sys.exit(path + " is patched already")
    text, includes = re.subn(r'(?m)^#include "ofApp\.h"(\r?\n)', r'#include "ofApp.h"\1#include "InputDevices.h"\1', text)
    text, calls = re.subn(r"(?m)^([ \t]*)(\w+)\.initGrabber\((.+)\);[ \t]*(\r?\n)",
                          r"\1for(const ofVideoDevice& source:videoSources(\2.listDevices())){\4"
                          r"\1\t\2.setDeviceID(source.id);\4"
                          r'\1\tif(\2.initGrabber(\3)){cout<<"video source: "<<source.deviceName<<endl; break;}\4'
                          r"\1}\4", text)
    if (includes, calls) != (1, 1):
        sys.exit("%s: expected one include and one initGrabber, found %d and %d" % (path, includes, calls))
    with open(path, "w", newline="") as f:
        f.write(text)
    shutil.copy(header, src)
    print("patched " + path)
