#include "ofMain.h"
#include <chrono>

static const int WIN_W = 720, WIN_H = 480;       // same as main.cpp
struct Target { GLuint fbo; int w, h; bool flip; };
static vector<Target> targets;
static GLuint windowFbo, defaultProgram, currentProgram;

int ofGetWidth() { return WIN_W; }
int ofGetHeight() { return WIN_H; }
uint64_t ofGetElapsedTimeMicros() {
    using namespace std::chrono;
    return duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count();
}

static void applyTarget() {
    const Target& t = targets.back();
    glBindFramebuffer(GL_FRAMEBUFFER, t.fbo);
    glViewport(0, 0, t.w, t.h);
}

static GLuint compile(GLenum type, string src) {
#if defined(HARNESS_CGL)
    // Desktop GLSL 1.10 has no precision statement; everything is highp anyway.
    for (size_t p; (p = src.find("precision highp float;")) != string::npos;) src.erase(p, 22);
#endif
    GLuint s = glCreateShader(type);
    const char* c = src.c_str();
    glShaderSource(s, 1, &c, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[4096];
        glGetShaderInfoLog(s, sizeof log, nullptr, log);
        cerr << "shader compile failed:\n" << log << endl;
        exit(2);
    }
    return s;
}

static GLuint makeFbo(GLuint tex) {
    GLuint f;
    glGenFramebuffers(1, &f);
    glBindFramebuffer(GL_FRAMEBUFFER, f);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) { cerr << "bad fbo\n"; exit(2); }
    return f;
}

namespace mock {
int frame = 0;
string dataPath;
float fftLow = 0, fftMid = 0, fftHigh = 0;
Stats& stats() { static Stats s; return s; }

GLuint makeTexture(int w, int h) {
    GLuint t;
    glActiveTexture(GL_TEXTURE0);
    glGenTextures(1, &t);
    glBindTexture(GL_TEXTURE_2D, t);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    return t;
}

void initGL() {
    ofShader s;
    s.setupShaderFromSource(GL_VERTEX_SHADER,
        "uniform mat4 modelViewProjectionMatrix; attribute vec4 position; attribute vec2 texcoord; varying vec2 uv;"
        "void main(){ uv=texcoord; gl_Position=modelViewProjectionMatrix*position; }");
    s.setupShaderFromSource(GL_FRAGMENT_SHADER,
        "precision highp float;\nuniform sampler2D tex0; varying vec2 uv; void main(){ gl_FragColor=texture2D(tex0,uv); }");
    s.bindDefaults();
    s.linkProgram();
    s.begin();
    defaultProgram = currentProgram;
    windowFbo = makeFbo(makeTexture(WIN_W, WIN_H));
    targets.assign(1, Target{windowFbo, WIN_W, WIN_H, true});
    glDisable(GL_DEPTH_TEST);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    ofEnableAlphaBlending();                      // oF's default style
    applyTarget();
}

void bindWindow() { applyTarget(); }
void pushTarget(GLuint fbo, int w, int h) { targets.push_back(Target{fbo, w, h, false}); applyTarget(); }
void popTarget() { targets.pop_back(); applyTarget(); }

void drawQuad(GLuint tex, float x, float y, float w, float h) {
    const Target& t = targets.back();
    const float sy = t.flip ? -1.f : 1.f;
    const float m[16] = {2.f / t.w, 0, 0, 0, 0, sy * 2.f / t.h, 0, 0, 0, 0, 1, 0, -1, -sy, 0, 1};
    const float v[] = {x, y, 0, 0, x + w, y, 1, 0, x, y + h, 0, 1, x + w, y + h, 1, 1};
    glUseProgram(currentProgram);
    glUniformMatrix4fv(glGetUniformLocation(currentProgram, "modelViewProjectionMatrix"), 1, GL_FALSE, m);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 16, v);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 16, v + 2);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    stats().passes++;
    stats().pixels += double(min(x + w, float(t.w))) * min(y + h, float(t.h));
}
}

void ofClear(float r, float g, float b, float a) {
    glClearColor(r / 255, g / 255, b / 255, a / 255);
    glClear(GL_COLOR_BUFFER_BIT);
}
void ofEnableAlphaBlending() { glEnable(GL_BLEND); }
void ofDisableAlphaBlending() { glDisable(GL_BLEND); }

ofBuffer ofBufferFromFile(const string& path) {
    ifstream f(mock::dataPath + "/" + path, ios::binary);
    stringstream s;
    s << f.rdbuf();
    if (!f) { cerr << "cannot read " << mock::dataPath << "/" << path << endl; exit(2); }
    return ofBuffer{s.str()};
}

void ofFbo::allocate(int w_, int h_) {
    w = w_; h = h_;
    tex.id = mock::makeTexture(w, h);
    fbo = makeFbo(tex.id);
    mock::bindWindow();
}

bool ofShader::load(const string& name) {
    return setupShaderFromSource(GL_VERTEX_SHADER, ofBufferFromFile(name + ".vert").getText())
        && setupShaderFromSource(GL_FRAGMENT_SHADER, ofBufferFromFile(name + ".frag").getText())
        && bindDefaults() && linkProgram();
}
bool ofShader::setupShaderFromSource(GLenum type, const string& source) {
    if (!program) program = glCreateProgram();
    glAttachShader(program, compile(type, source));
    return true;
}
bool ofShader::bindDefaults() {
    glBindAttribLocation(program, 0, "position");
    glBindAttribLocation(program, 1, "texcoord");
    return true;
}
bool ofShader::linkProgram() {
    glLinkProgram(program);
    GLint ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[4096];
        glGetProgramInfoLog(program, sizeof log, nullptr, log);
        cerr << "shader link failed:\n" << log << endl;
        exit(2);
    }
    return true;
}
void ofShader::begin() const { currentProgram = program; glUseProgram(program); }
void ofShader::end() const { currentProgram = defaultProgram; glUseProgram(defaultProgram); }
void ofShader::setUniformTexture(const string& n, const ofTexture& t, int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, t.id);
    setUniform1i(n, unit);
    glActiveTexture(GL_TEXTURE0);
}
GLint ofShader::loc(const string& n) const {
    auto it = cache.find(n);
    if (it == cache.end()) it = cache.emplace(n, glGetUniformLocation(program, n.c_str())).first;
    return it->second;
}

vector<ofSoundDevice> mock::microphones = {{"Mock microphone", 2, true}};
vector<mock::Camera> mock::cameras = {{"Mock camera", true}};
int mock::unplugged = 0;
vector<ofVideoDevice> ofVideoGrabber::listDevices() const {
    if (mock::unplugged > 0) { mock::unplugged--; throw std::logic_error("basic_string::_M_construct null not valid"); }
    vector<ofVideoDevice> found;
    for (auto& c : mock::cameras) found.push_back({(int)found.size(), c.name, "/dev/" + c.name});
    return found;
}
bool ofVideoGrabber::initGrabber(int w_, int h_) {
    if (device >= (int)mock::cameras.size() || !mock::cameras[device].opens) return false;
    w = w_; h = h_;
    pixels.resize(w * h * 4);
    tex = mock::makeTexture(w, h);
    return true;
}
void ofVideoGrabber::update() {
    if (!tex) return;
    // Mostly dark, so luma keying lets the feedback fill most of the picture.
    static const unsigned char bars[8][3] = {{90, 90, 90}, {80, 75, 10}, {8, 70, 75}, {230, 220, 60},
                                             {70, 12, 66}, {85, 14, 14}, {12, 16, 80}, {4, 4, 4}};
    // JITTER=1 flips the lowest bit of about 1% of the pixels, to see how much a
    // scenario amplifies differences too small to see.
    static const bool jitter = getenv("JITTER") != nullptr;
    const int f = mock::frame, bx = w / 2 + int(w * .3 * sin(f * .11)), by = h / 2 + int(h * .3 * cos(f * .07));
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            unsigned char* p = &pixels[(y * w + x) * 4];
            if (y < h / 2) {
                const unsigned char* c = bars[((x + 3 * f) / (w / 8)) & 7];
                p[0] = c[0]; p[1] = c[1]; p[2] = c[2];
            } else {
                p[0] = x * 110 / w; p[1] = y * 110 / h; p[2] = ((x + y + f * 2) & 255) / 3;
            }
            const int dx = x - bx, dy = y - by;
            if (dx * dx + dy * dy < 3600) { p[0] = 250; p[1] = 130; p[2] = 60; }
            if (jitter && (x * 7 + y * 13 + f) % 97 == 0) p[1] ^= 1;
            p[3] = 255;
        }
    }
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
}
