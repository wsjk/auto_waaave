#pragma once
#include "ofMain.h"
enum MidiStatus { MIDI_CONTROL_CHANGE = 0xB0, MIDI_SYSEX = 0xF0 };
struct ofxMidiMessage { MidiStatus status = MIDI_CONTROL_CHANGE; int channel = 1, control = 0, value = 0; };
class ofxMidiListener { public: virtual ~ofxMidiListener() {} virtual void newMidiMessage(ofxMidiMessage&) = 0; };
class ofxMidiIn {
public:
    void listInPorts() {}
    void openPort(int) {}
    void closePort() {}
    void ignoreTypes(bool, bool, bool) {}
    void addListener(ofxMidiListener*) {}
    void removeListener(ofxMidiListener*) {}
    void setVerbose(bool) {}
};
