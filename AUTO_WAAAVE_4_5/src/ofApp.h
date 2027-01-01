/*
 * Copyright (c) 2013 Dan Wilcox <danomatika@gmail.com>
 *
 * BSD Simplified License.
 * For information on usage and redistribution, and for a DISCLAIMER OF ALL
 * WARRANTIES, see the file, "LICENSE.txt," in this distribution.
 *
 * See https://github.com/danomatika/ofxMidi for documentation
 *
 */
#pragma once

#include <mutex>
#include "ofMain.h"
#include "ofxMidi.h"
//#include "ofxOMXVideoGrabber.h"
#include "FrameProfiler.h"
#include "MixerShader.h"
#include "InputDevices.h"
#include "AudioAnalyzer.h"

class ofApp : public ofBaseApp, public ofxMidiListener {
	
public:
	
	void setup();
	void update();
	void draw();
	void exit();
	
	void keyPressed(int key);
	void keyReleased(int key);
	/*
	void omx_settings();
	void omx_updates();
	ofxOMXCameraSettings settings;
    ofxOMXVideoGrabber videoGrabber;
	*/
	void midibiz();
	void midibizOld();
	void newMidiMessage(ofxMidiMessage& eventArgs);
	void midiSetup();
	ofxMidiIn midiIn;
	std::vector<ofxMidiMessage> midiMessages; //< arrived since the last frame
	std::mutex midiMutex; //< guards midiMessages

	MixerShader shader_mixer;
	SharpenShader shaderSharpen;
	FrameProfiler profiler;

	void fbDeclareAndAllocate();
	void clearFrames();
	void drawInput();
	MixerParams mixerParams() const;
    
    void inputSetup();
    void inputUpdate();
    bool findVideoDevices(ofVideoGrabber& grabber);
    void openVideoSource(bool next);
    ofVideoGrabber cam1;
    std::string videoSource; //< device that cam1 has open, empty if none
    std::vector<ofVideoDevice> videoDevices; //< all that were found
    void openAudioSource();
    AudioAnalyzer audioAnalyzer;
    AudioInput audioInput; //< hands the sound to audioAnalyzer
    ofSoundStream audioStream; //< last of the three, so it closes before they go away
    void closeLostAudio();
    int audioRetries=4;     //< searches left while a device is busy
    int audioRetryFrames=0; //< frames until the next one, 0 if none
    void retryBusyAudio();
    void switchSource();
    std::string audioSource; //< name of the audio input, empty if none
    
    void p_lockClear();
    void p_lockUpdate();
    void knobMoved(int i,int position);
    void bandButton(int band,int value);

    void fftAssignValues();
    
    void parametersAssign();
    void midiLatchClear();
};
