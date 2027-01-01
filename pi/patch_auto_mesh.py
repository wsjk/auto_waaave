#!/usr/bin/env python3
"""Give AUTO_MESH_0 the same choice of video and audio input as auto_waaave.

  patch_auto_mesh.py <AUTO_MESH_0 folder> <InputDevices.h of auto_waaave>

AUTO_MESH is not in this repo. As it is, it opens whichever camera comes first, and asks audio device 1 for two
channels, which fails on an HDMI stick. Build it with "make" afterwards.
"""
import os
import shutil
import sys

folder, header = sys.argv[1:]
src = os.path.join(folder, "src")


def edit(name, changes):
    path = os.path.join(src, name)
    with open(path, newline="") as f:
        text = f.read()
    for old, new in changes:
        old, new = [s.replace("\n", "\r\n") for s in (old, new)]
        if text.count(old) != 1:
            sys.exit("%s: expected this once, nothing changed: %r" % (name, old))
        text = text.replace(old, new)
    return path, text


edits = [
    edit("ofApp.h", [
        ('#include "ofxProcessFFT.h"', '#include "ofxProcessFFT.h"\n#include "InputDevices.h"'),
        ("    ProcessFFT fft;", "    AudioInput audioInput;\n    ProcessFFT fft;\n    void openAudioSource();"),
    ]),
    edit("ofApp.cpp", [
        ("\tcameraSetup(640,480);\n", "\tcameraSetup(640,480);\n\topenAudioSource();\n"),
        ("\t\tcam1.initGrabber(w,h);\n", """\
\t\tfor(const ofVideoDevice& source:videoSources(cam1.listDevices())){
\t\t\tcam1.setDeviceID(source.id);
\t\t\tif(cam1.initGrabber(w,h)){cout<<"video source: "<<source.deviceName<<endl; break;}
\t\t}
"""),
        ("void ofApp::cameraSetup(int w, int h){\n", """\
//ofxFft always opens audio device 1, whatever that is. this replaces it with the best one
void ofApp::openAudioSource(){
\tofSoundStream& stream=fft.fft.stream;
\tstream.close();
\taudioInput.start(fft.fft);
\tfor(const ofSoundDevice& source:audioSources(stream.getDeviceList(),cam1.listDevices())){
\t\tofSoundStreamSettings settings;
\t\tsettings.setInDevice(source);
\t\tsettings.setInListener(&audioInput);
\t\tsettings.numInputChannels=std::min(source.inputChannels,2u);
\t\tsettings.sampleRate=44100;
\t\tsettings.bufferSize=128;
\t\tsettings.numBuffers=2;
\t\tif(stream.setup(settings)){cout<<"audio source: "<<source.name<<endl; return;}
\t\tstream.close();
\t}
\tcout<<"audio source: none found"<<endl;
}

//--------------------------------------------------------------
void ofApp::cameraSetup(int w, int h){
"""),
    ]),
]
for path, text in edits:
    with open(path, "w", newline="") as f:
        f.write(text)
shutil.copy(header, src)
print("patched " + src)
