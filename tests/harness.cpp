// Runs ofApp (whichever one it was compiled with) through scripted sessions.
//   harness DATA_DIR dump SCENARIO OUT SHIFT   write every output frame as RGB
//   harness DATA_DIR bench                     time draw() on the real GPU
//   harness DATA_DIR stats                     passes and pixels per frame
//   harness list
//
// SHIFT delays knob, key and audio input by that many frames. The legacy
// draw() rendered with the previous frame's parameters; the new one uses the
// current ones. Feeding the new app its input one frame later makes the two
// line up exactly, so they can be compared.
#include "ofApp.h"

#if !defined(HARNESS_CGL)
#if defined(HARNESS_RPI)
#include <bcm_host.h>
#endif
#endif

static void makeContext() {
#if defined(HARNESS_CGL)
    CGLPixelFormatAttribute attrs[] = {kCGLPFAAccelerated, kCGLPFAColorSize, (CGLPixelFormatAttribute)24, (CGLPixelFormatAttribute)0};
    CGLPixelFormatObj pf = nullptr;
    GLint n = 0;
    CGLContextObj ctx = nullptr;
    CGLChoosePixelFormat(attrs, &pf, &n);
    if (!pf) {                                    // no GPU access: software GL
        attrs[0] = (CGLPixelFormatAttribute)kCGLPFAColorSize;
        attrs[1] = (CGLPixelFormatAttribute)24;
        attrs[2] = (CGLPixelFormatAttribute)0;
        CGLChoosePixelFormat(attrs, &pf, &n);
    }
    if (!pf || CGLCreateContext(pf, nullptr, &ctx) || CGLSetCurrentContext(ctx)) { cerr << "no GL context\n"; exit(2); }
#else
#if defined(HARNESS_RPI)
    bcm_host_init();
#endif
    EGLDisplay d = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (!eglInitialize(d, nullptr, nullptr)) { cerr << "eglInitialize failed\n"; exit(2); }
    const EGLint cfgAttrs[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
                               EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8, EGL_NONE};
    EGLConfig cfg;
    EGLint n = 0;
    eglChooseConfig(d, cfgAttrs, &cfg, 1, &n);
    if (!n) { cerr << "no EGL config\n"; exit(2); }
    eglBindAPI(EGL_OPENGL_ES_API);
    const EGLint ctxAttrs[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};
    const EGLint pbAttrs[] = {EGL_WIDTH, 16, EGL_HEIGHT, 16, EGL_NONE};
    EGLContext ctx = eglCreateContext(d, cfg, EGL_NO_CONTEXT, ctxAttrs);
    EGLSurface surf = eglCreatePbufferSurface(d, cfg, pbAttrs);
    if (!eglMakeCurrent(d, surf, surf, ctx)) { cerr << "eglMakeCurrent failed\n"; exit(2); }
#endif
}

// ---- scenario scripting ----------------------------------------------------
struct Event { bool shifted; function<void(ofApp&)> fire; };
struct Script {
    multimap<int, Event> events;
    function<void(int)> audio = [](int) { mock::fftLow = mock::fftMid = mock::fftHigh = 0; };
    int cursor = 0;                               // next free frame for knobs

    void key(int f, int k, int times = 1) {
        events.emplace(f, Event{true, [=](ofApp& a) { for (int i = 0; i < times; i++) a.keyPressed(k); }});
    }
    static void send(ofApp& a, int cc, int v) {
        ofxMidiMessage m;
        m.control = cc;
        m.value = v;
        a.newMidiMessage(m);
    }
    // immediate: applies in the same frame in both apps (affects what is written)
    void cc(int f, int c, int v, bool immediate = false) {
        events.emplace(f, Event{!immediate, [=](ofApp& a) { send(a, c, v); }});
    }
    void button(int c, bool immediate = false) { cc(cursor++, c, 127, immediate); }
    void release(int c) { cc(cursor++, c, 0); }
    // Sweep from the latch point to the target, as a hand on a knob would.
    // The first message has to land on the latch point or the app ignores the rest.
    void knob(int c, int from, int to) {
        cc(cursor++, c, from);
        for (int v = from; v != to;) {
            v += max(-4, min(4, to - v));
            cc(cursor, c, v);
            if (v != to) { v += max(-4, min(4, to - v)); cc(cursor, c, v); }
            cursor++;
        }
    }
    void bipolar(int c, int to) { knob(c, 64, to); }
    void unipolar(int c, int to) { knob(c, 0, to); }
};

static void beat(int f) {
    mock::fftLow = f % 15 < 4 ? 180 : 10;
    mock::fftMid = 60 + 50 * sin(f * .2);
    mock::fftHigh = f % 7 < 2 ? 140 : 5;
}

static map<string, function<void(Script&)>> scenarios() {
    map<string, function<void(Script&)>> s;
    s["default"] = [](Script&) {};
    s["feedback"] = [](Script& c) {
        c.key(0, 'k', 45); c.key(0, 'a', 150); c.key(0, 'q', 300); c.key(0, 's', 40);
        c.key(0, 'f', 30); c.key(0, 'n', 30); c.key(0, 'j', 20); c.key(0, 't', 5); c.key(0, 'r', 200);
        c.unipolar(127, 60);
    };
    s["temporal"] = [](Script& c) { c.key(0, 'o', 60); c.key(0, ';', 40); c.key(0, 'k', 30); c.key(0, 'z', 100); };
    // Negative temporal mix is the manual's strobing effect.
    s["temporal_negative"] = [](Script& c) { c.key(0, 'p', 50); c.key(0, 'k', 30); };
    s["mix_negative"] = [](Script& c) { c.key(0, 'm', 60); };
    s["sharpen"] = [](Script& c) { c.key(0, 'l', 20); c.key(0, 'k', 40); c.key(0, 'q', 100); };
    s["sharpen_negative"] = [](Script& c) { c.key(0, '.', 20); c.key(0, 'k', 40); };
    s["fractal_toroid"] = [](Script& c) {
        c.key(0, 'k', 50); c.button(46); c.button(35); c.button(66);
        c.bipolar(122, 100); c.bipolar(123, 90); c.bipolar(120, 110); c.bipolar(121, 30);
    };
    s["mirror_wrap"] = [](Script& c) {
        c.key(0, 'k', 50); c.button(61); c.button(67); c.bipolar(123, 80); c.bipolar(122, 110); c.bipolar(120, 20);
    };
    s["axis_mirrors"] = [](Script& c) { c.key(0, 'k', 50); c.button(41); c.button(45); c.key(0, 'q', 800); c.key(0, 's', 200); };
    s["inverts"] = [](Script& c) { c.key(0, 'k', 50); c.key(0, 'n', 100); c.key(0, '2'); c.key(0, '3'); c.key(0, '4'); };
    s["feedforward"] = [](Script& c) {
        c.cc(0, 71, 127, true); c.cursor = 1; c.key(1, 'j', 50); c.key(1, 'o', 40); c.unipolar(127, 40); c.bipolar(122, 80);
    };
    s["feedforward_sharpen"] = [](Script& c) { c.cc(0, 71, 127, true); c.key(1, 'l', 20); c.key(1, 'j', 40); c.key(1, 'o', 30); };
    s["feedforward_hd"] = [](Script& c) { c.cc(0, 62, 127, true); c.cc(0, 71, 127, true); c.key(1, 'j', 50); };
    s["hd_aspect"] = [](Script& c) { c.cc(0, 62, 127, true); c.key(1, 'k', 40); };
    s["max_delay"] = [](Script& c) { c.key(0, 'k', 50); c.unipolar(127, 127); };
    s["video_reactive"] = [](Script& c) {
        c.key(0, 'k', 60); c.button(39);
        c.bipolar(120, 100); c.bipolar(121, 40); c.bipolar(122, 90); c.bipolar(123, 100);
        c.bipolar(18, 90); c.bipolar(20, 40);
    };
    s["video_reactive_mix"] = [](Script& c) {
        c.key(0, 'j', 20); c.button(39); c.bipolar(17, 90); c.bipolar(21, 85); c.unipolar(22, 60); c.unipolar(23, 50);
        c.unipolar(16, 60); c.unipolar(124, 50); c.bipolar(125, 80); c.bipolar(126, 90);
    };
    // Map bands to parameters, then leave mapping mode. Audio must keep driving.
    s["audio_reactive"] = [](Script& c) {
        c.audio = beat; c.key(0, 'k', 40);
        c.button(43); c.bipolar(122, 75); c.unipolar(16, 12); c.release(43);
        c.button(44); c.bipolar(123, 72); c.bipolar(18, 70); c.release(44);
        c.button(42); c.unipolar(23, 12); c.bipolar(20, 60); c.unipolar(127, 30); c.release(42);
    };
    s["motion_record"] = [](Script& c) {
        c.key(0, 'k', 50); c.unipolar(127, 30); c.button(55); c.bipolar(123, 90); c.bipolar(120, 80); c.bipolar(120, 30);
    };
    s["clear"] = [](Script& c) { c.key(0, 'k', 60); c.key(0, 'a', 300); c.cc(40, 58, 127, true); };
    return s;
}

static void step(ofApp& app, Script& s, int f, int shift) {
    mock::frame = f;
    s.audio(max(0, f - shift));
    auto run = [&](int at, bool shifted) {
        auto r = s.events.equal_range(at);
        for (auto i = r.first; i != r.second; ++i) if (i->second.shifted == shifted) i->second.fire(app);
    };
    run(f, false);
    run(f - shift, true);
    app.update();
}

static const int FRAMES = 150;

int main(int argc, char** argv) {
    auto all = scenarios();
    if (argc > 1 && string(argv[1]) == "list") {
        for (auto& s : all) cout << s.first << "\n";
        return 0;
    }
    if (argc < 3) { cerr << "see the header of harness.cpp for usage\n"; return 2; }
    mock::dataPath = argv[1];
    const string mode = argv[2];
    makeContext();
    mock::initGL();

    if (mode == "dump") {
        Script s;
        all.at(argv[3])(s);
        const int shift = atoi(argv[5]);
        ofApp app;
        app.setup();
        ofstream out(argv[4], ios::binary);
        const int n = ofGetWidth() * ofGetHeight();
        vector<unsigned char> rgba(n * 4), rgb(n * 3);
        for (int f = 0; f < FRAMES; f++) {
            step(app, s, f, shift);
            app.draw();
            glReadPixels(0, 0, ofGetWidth(), ofGetHeight(), GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
            for (int i = 0; i < n; i++) memcpy(&rgb[i * 3], &rgba[i * 4], 3);
            out.write((char*)rgb.data(), rgb.size());
        }
        if (GLenum e = glGetError()) { cerr << "GL error " << e << endl; return 2; }
        return 0;
    }

    // bench/stats: app state is global, so one process runs one scenario.
    Script s;
    all.at(argv[3])(s);
    ofApp app;
    app.setup();
    vector<double> ms;
    long passes = 0;
    double pixels = 0;
    for (int f = 0; f < FRAMES; f++) {
        step(app, s, f, 0);
        glFinish();
        const auto before = mock::stats();
        const uint64_t t0 = ofGetElapsedTimeMicros();
        app.draw();
        unsigned char px[4];
        glReadPixels(0, 0, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);   // glFinish alone is lazy on some drivers
        glFinish();
        ms.push_back((ofGetElapsedTimeMicros() - t0) / 1000.);
        passes = mock::stats().passes - before.passes;
        pixels = mock::stats().pixels - before.pixels;
    }
    ms.erase(ms.begin(), ms.begin() + FRAMES / 2);                 // knobs settled, shaders warm
    sort(ms.begin(), ms.end());
    printf("%-20s median %6.2f ms  p95 %6.2f ms  passes %ld  Mpixels %.2f\n", argv[3], ms[ms.size() / 2],
           ms[ms.size() * 95 / 100], passes, pixels / 1e6);
    return 0;
}
