// Minimal stand-in for the parts of openFrameworks that ofApp uses, drawing
// through real OpenGL (ES). It lets the unmodified app source run on a laptop
// or headless on the Pi. Test use only: it is not a general oF replacement.
#pragma once

#if defined(HARNESS_CGL)
#define GL_SILENCE_DEPRECATION
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#else
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#endif

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

namespace mock {
struct Stats { long passes = 0; double pixels = 0; };
Stats& stats();
extern int frame;                                  // frame currently simulated
extern string dataPath;                            // bin/data directory
extern float fftLow, fftMid, fftHigh;              // what ProcessFFT reports
void initGL();                                     // after the context exists
void bindWindow();
void drawQuad(GLuint tex, float x, float y, float w, float h);
void pushTarget(GLuint fbo, int w, int h);
void popTarget();
GLuint makeTexture(int w, int h);
}

struct ofVec3f { float x, y, z; ofVec3f(float a, float b, float c) : x(a), y(b), z(c) {} };

inline float ofClamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }
template <class T> string ofToString(const T& v) { ostringstream s; s << v; return s.str(); }
template <class T> string ofToString(const T& v, int) { return ofToString(v); }

int ofGetWidth();
int ofGetHeight();
inline float ofGetFrameRate() { return 30; }
inline void ofSetFrameRate(int) {}
inline void ofBackground(int) {}
inline void ofHideCursor() {}
inline void ofSetColor(int) {}
void ofClear(float r, float g, float b, float a);
void ofEnableAlphaBlending();
void ofDisableAlphaBlending();
uint64_t ofGetElapsedTimeMicros();

struct ofLogNotice { ofLogNotice(const string& = "") {} ~ofLogNotice() { cerr << endl; }
    template <class T> ofLogNotice& operator<<(const T& v) { cerr << v; return *this; } };
struct ofLogError { ofLogError(const string& = "") {} ~ofLogError() { cerr << endl; }
    template <class T> ofLogError& operator<<(const T& v) { cerr << v; return *this; } };

struct ofBuffer { string text; string getText() const { return text; } };
ofBuffer ofBufferFromFile(const string& path);

class ofTexture {
public:
    GLuint id = 0;
};

class ofFbo {
public:
    void allocate(int w, int h);
    void begin() const { mock::pushTarget(fbo, w, h); }
    void end() const { mock::popTarget(); }
    void draw(float x, float y) const { draw(x, y, w, h); }
    void draw(float x, float y, float dw, float dh) const { mock::drawQuad(tex.id, x, y, dw, dh); }
    ofTexture& getTexture() { return tex; }
private:
    GLuint fbo = 0;
    int w = 0, h = 0;
    ofTexture tex;
};

class ofShader {
public:
    bool load(const string& name);
    bool setupShaderFromSource(GLenum type, const string& source);
    bool bindDefaults();
    bool linkProgram();
    void begin() const;
    void end() const;
    void setUniform1f(const string& n, float v) const { glUniform1f(loc(n), v); }
    void setUniform2f(const string& n, float a, float b) const { glUniform2f(loc(n), a, b); }
    void setUniform3f(const string& n, const ofVec3f& v) const { glUniform3f(loc(n), v.x, v.y, v.z); }
    void setUniform3f(const string& n, float a, float b, float c) const { glUniform3f(loc(n), a, b, c); }
    void setUniform1i(const string& n, int v) const { glUniform1i(loc(n), v); }
    void setUniformTexture(const string& n, const ofTexture& t, int unit) const;
private:
    GLint loc(const string& n) const;
    GLuint program = 0;
    mutable map<string, GLint> cache;
};

// Synthetic, deterministic camera: moving colour bars, a gradient and a ball.
struct ofVideoDevice {
    int id;
    string deviceName, hardwareName;
};
namespace mock {
struct Camera { string name; bool opens; };
extern vector<Camera> cameras;
extern int unplugged; // this many searches fail, like openFrameworks when a device goes away meanwhile
}
struct ofSoundDevice {
    string name;
    unsigned int inputChannels;
    bool opens;
    vector<unsigned int> sampleRates;
};
namespace mock { extern vector<ofSoundDevice> microphones; }
class ofSoundBuffer {
public:
    ofSoundBuffer() {}
    ofSoundBuffer(vector<float> samples, size_t channels, unsigned int rate) : samples(move(samples)), channels(channels), rate(rate) {}
    float& operator[](size_t i) { return samples[i]; }
    size_t getNumFrames() const { return samples.size() / channels; }
    size_t getNumChannels() const { return channels; }
    unsigned int getSampleRate() const { return rate; }
private:
    vector<float> samples;
    size_t channels = 1;
    unsigned int rate = 44100;
};
struct ofBaseSoundInput { virtual void audioIn(ofSoundBuffer&) {} };
struct ofSoundStreamSettings {
    ofSoundDevice device;
    size_t sampleRate, bufferSize, numBuffers, numInputChannels;
    void setInDevice(const ofSoundDevice& d) { device = d; }
    template <class Listener> void setInListener(Listener*) {}
};
struct ofSoundStream {
    vector<ofSoundDevice> getDeviceList() const { return mock::microphones; }
    bool setup(const ofSoundStreamSettings& s) { return s.device.opens; }
    void close() {}
};

class ofVideoGrabber {
public:
    vector<ofVideoDevice> listDevices() const;
    void setDeviceID(int id) { device = id; }
    void setDesiredFrameRate(int) {}
    bool initGrabber(int w, int h);
    void update();
    bool isFrameNew() const { return true; }
    void draw(float x, float y, float w, float h) const { mock::drawQuad(tex, x, y, w, h); }
private:
    int w = 0, h = 0, device = 0;
    GLuint tex = 0;
    vector<unsigned char> pixels;
};

class ofBaseApp {
public:
    virtual ~ofBaseApp() {}
    virtual void setup() {}
    virtual void update() {}
    virtual void draw() {}
    virtual void exit() {}
    virtual void keyPressed(int) {}
    virtual void keyReleased(int) {}
};
