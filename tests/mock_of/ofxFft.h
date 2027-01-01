#pragma once
// A small FFT with the same scale as the real addon: a sine of amplitude 1 in the middle of a bin gives about 1.
#include <complex>
#include "ofMain.h"
enum fftWindowType { OF_FFT_WINDOW_HAMMING = 3 };
enum fftImplementation { OF_FFT_BASIC };
class ofxFft {
public:
    static ofxFft* create(int size, fftWindowType, fftImplementation) { return new ofxFft(size); }
    void setSignal(const float* s) {
        const int n = size;
        for (int i = 0, j = 0; i < n; i++) {
            x[j] = s[i] * window[i];
            int bit = n >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
        }
        for (int len = 2; len <= n; len *= 2)
            for (int k = 0; k < len / 2; k++) {
                const complex<float> w = polar(1.f, float(-2 * M_PI * k / len));
                for (int i = k; i < n; i += len) {
                    const complex<float> a = x[i], b = x[i + len / 2] * w;
                    x[i] = a + b;
                    x[i + len / 2] = a - b;
                }
            }
        for (int i = 0; i <= n / 2; i++) amplitude[i] = abs(x[i]) * 2 / windowSum;
    }
    float* getAmplitude() { return amplitude.data(); }
private:
    ofxFft(int n) : size(n), window(n), amplitude(n / 2 + 1), x(n) {
        for (int i = 0; i < n; i++) windowSum += window[i] = .54 - .46 * cos(2 * M_PI * i / (n - 1));
    }
    int size;
    float windowSum = 0;
    vector<float> window, amplitude;
    vector<complex<float>> x;
};
