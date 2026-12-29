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
#include "ofxProcessFFT.h"
#include "FrameProfiler.h"
#include "MixerShader.h"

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
    ofVideoGrabber cam1;
    
    void p_lockClear();
    void p_lockUpdate();
    void knobMoved(int i,int position);
<<<<<<< HEAD
    void bandButton(int band,int value);
    void p_lockHold();
=======
>>>>>>> perf-passes

    ProcessFFT fft;
    void fftAssignValues();
    
    void parametersAssign();
    void midiLatchClear();
};
