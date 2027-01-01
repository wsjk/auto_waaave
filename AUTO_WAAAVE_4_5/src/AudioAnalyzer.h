#pragma once

// Turns the sound input into three levels: low, mid and high. Uses the FFT of ofxFft, but not its ProcessFFT: that looks
// at the last 372 ms of sound, so the picture reacted about 200 ms late, and it mixes up the two channels of a stereo input.

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <mutex>
#include "ofMain.h"
#include "ofxFft.h"

class AudioAnalyzer : public ofBaseSoundInput {
public:
    // At 44.1 kHz this is 46 ms of sound, in steps of 21.5 Hz. Longer reacts later, shorter cannot tell the low band apart.
    static constexpr int size = 2048;

    struct Band { float from, to, gain; };            // Hz. The app treats a level of 200 as full.

    // The gains keep the average level of music about where it was with ProcessFFT. Single hits peak about twice as high,
    // because they no longer share the analysis with the quiet around them.
    static Band lowBand()  { return {30, 150, 300}; }
    static Band midBand()  { return {150, 2000, 350}; }
    static Band highBand() { return {2000, 10000, 600}; }

    float low = 0, mid = 0, high = 0;

    void setup() { fft.reset(ofxFft::create(size, OF_FFT_WINDOW_HAMMING, OF_FFT_BASIC)); }

    // Silence until new sound arrives. Without it the levels would stay where they were when the microphone was unplugged.
    void clear() {
        std::lock_guard<std::mutex> lock(mutex);
        recent.fill(0);
    }

    // On the audio thread.
    void audioIn(ofSoundBuffer& buffer) {
        const size_t channels = buffer.getNumChannels();
        if (channels == 0) return;
        // The capture stick only has 96 kHz. Averaging pairs halves that.
        const size_t step = buffer.getSampleRate() > 50000 ? 2 : 1;
        const size_t perSample = step * channels;
        const size_t count = buffer.getNumFrames() / step;
        std::lock_guard<std::mutex> lock(mutex);
        sampleRate = buffer.getSampleRate() / float(step);
        for (size_t i = 0; i < count; i++) {
            float sum = 0;
            for (size_t j = 0; j < perSample; j++) sum += buffer[i * perSample + j];
            recent[next] = sum / perSample;
            next = (next + 1) % size;
        }
    }

    void update() {
        {
            std::lock_guard<std::mutex> lock(mutex);
            std::rotate_copy(recent.begin(), recent.begin() + next, recent.end(), ordered.begin());
            hzPerBin = sampleRate / size;
        }
        fft->setSignal(ordered.data());
        const float* amplitude = fft->getAmplitude();
        low = level(amplitude, lowBand());
        mid = level(amplitude, midBand());
        high = level(amplitude, highBand());
    }

private:
    float level(const float* amplitude, const Band& band) const {
        const int first = std::ceil(band.from / hzPerBin);
        const int end = std::min<int>(std::ceil(band.to / hzPerBin), size / 2 + 1);
        float power = 0;
        for (int i = first; i < end; i++) power += amplitude[i] * amplitude[i];
        return band.gain * std::sqrt(power);
    }

    std::unique_ptr<ofxFft> fft;
    std::mutex mutex;                                 // guards recent, next and sampleRate
    std::array<float, size> recent{};                 // a ring: the oldest sample is at next
    int next = 0;
    float sampleRate = 44100;
    std::array<float, size> ordered{};                // main thread only
    float hzPerBin = 1;
};
