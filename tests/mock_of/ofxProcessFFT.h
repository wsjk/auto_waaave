#pragma once
#include "ofMain.h"
struct ofxEasyFft : ofBaseSoundInput { ofSoundStream stream; };
class ProcessFFT {
public:
    ofxEasyFft fft;
    void setup() {}
    void setNormalize(bool) {}
    // Latched in update(), like the real addon, so skipping update() shows up.
    void update() { low = mock::fftLow; mid = mock::fftMid; high = mock::fftHigh; }
    float getLowVal() { return low; }
    float getMidVal() { return mid; }
    float getHighVal() { return high; }
private:
    float low = 0, mid = 0, high = 0;
};
