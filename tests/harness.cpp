// Runs ofApp (whichever one it was compiled with) through scripted sessions.
//   harness DATA_DIR dump SCENARIO OUT SHIFT   write every output frame as RGB
//   harness DATA_DIR bench SCENARIO            time draw() and count its passes
//   harness DATA_DIR controls                  check knobs, recording and randomizer
//   harness list
//
// SHIFT delays knob, key and audio input by that many frames. The legacy
// draw() rendered with the previous frame's parameters; the new one uses the
// current ones. Feeding the new app its input one frame later makes the two
// line up exactly, so they can be compared.
#include <chrono>
#include <thread>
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
    s["clear"] = [](Script& c) { c.key(0, 'k', 60); c.key(0, 'a', 300); c.cc(40, 58, 127, true); };
    return s;
}

// The scripts set audio levels, not sound. tests/audio.cpp checks how sound becomes levels.
#if __has_include("AudioAnalyzer.h")
static void setLevels(ofApp& app) {
    app.audioAnalyzer.low = mock::fftLow;
    app.audioAnalyzer.mid = mock::fftMid;
    app.audioAnalyzer.high = mock::fftHigh;
}
#else
static void setLevels(ofApp&) {}                   // ProcessFFT in mock_of/ reads them itself
#endif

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
    setLevels(app);
}

// ---- motion recording ------------------------------------------------------
// Compared with what it should do, not with the original, which erased its own
// recordings.
extern float p_lock_smoothed[17];

static int testRecording(ofApp& app) {
    enum { X = 8, ROTATE = 11, CC_X = 120, CC_ROTATE = 123, RECORD = 55, RESET = 59, LONGEST = 900 };
    int failures = 0;
    auto check = [&](bool ok, const char* what) { printf("%s recording: %s\n", ok ? "ok  " : "FAIL", what); failures += !ok; };
    int watched = ROTATE;
    vector<float> all;                             // the watched knob, one value per frame
    auto run = [&](int n) {
        vector<float> v;
        while (n--) { mock::frame++; app.update(); app.draw(); v.push_back(p_lock_smoothed[watched]); }
        all.insert(all.end(), v.begin(), v.end());
        return v;
    };
    auto sweep = [&](int cc, int from, int to) { for (int v = from; v != to; v += to > from ? 1 : -1) { Script::send(app, cc, v); run(1); } };
    auto norm = [](int v) { return (v - 63.5f) / 63.5f; };
    auto near = [](float a, float b) { return fabs(a - b) < .02; };
    auto range = [](const vector<float>& v) { return *max_element(v.begin(), v.end()) - *min_element(v.begin(), v.end()); };

    sweep(CC_X, 64, 96);
    run(20);
    const float x = p_lock_smoothed[X];
    Script::send(app, RECORD, 127);
    bool steady = true;
    all.clear();
    for (int i = 0; i < 30; i++) { run(1); steady &= near(p_lock_smoothed[X], x); }
    check(steady, "pressing record leaves the knobs alone");

    // 30 frames of nothing, 47 of sweep, 23 of holding still: a loop of 100.
    sweep(CC_ROTATE, 64, 111);
    const vector<float> held = run(23);
    check(near(held[5], norm(110)) && near(held.back(), norm(110)), "a knob stays where it is left");
    const vector<float> played = all;
    Script::send(app, RECORD, 0);
    const vector<float> first = run(100), second = run(100), third = run(100);
    bool same = played.size() == 100;
    for (int i = 5; i < 100; i++) same &= near(first[i], played[i]);     // 5 frames to glide back to the start
    check(same, "stopping starts the loop from its beginning at once");
    check(range(first) > .6 && second == third, "and repeats exactly what was recorded");
    Script::send(app, RECORD, 0);
    check(run(100) == second, "a second stop message changes nothing");

    sweep(CC_X, 95, 70);
    run(75);
    check(range(run(100)) == range(second), "moving another knob leaves it playing");
    sweep(CC_ROTATE, 80, 100);
    run(20);
    check(range(run(100)) == 0 && near(p_lock_smoothed[ROTATE], norm(99)), "moving its own knob takes over");

    // More messages in one frame than the old queue could hold.
    for (int v = 64; v <= 100; v++) for (int cc : {17, 18, 19, 20}) Script::send(app, cc, v);
    run(10);
    bool arrived = true;
    for (int i = 1; i <= 4; i++) arrived &= near(p_lock_smoothed[i], norm(100));
    check(arrived, "four knobs moved in one frame all arrive");

    Script::send(app, RECORD, 127);
    sweep(CC_ROTATE, 99, 64);
    run(LONGEST - 35);
    const vector<float> longest = run(LONGEST);
    check(range(longest) > .5 && run(LONGEST) == longest, "a full recording starts looping by itself");
    Script::send(app, RECORD, 0);
    check(run(LONGEST) == longest, "and the stop button does not cut it");

    Script::send(app, RECORD, 127);
    sweep(CC_ROTATE, 64, 90);
    Script::send(app, RECORD, 0);
    Script::send(app, RESET, 127);
    run(30);
    check(range(run(60)) == 0 && p_lock_smoothed[ROTATE] == 0, "reset clears the loop, even right after a knob moved");
    Script::send(app, RESET, 0);
    return failures;
}

// ---- knob feel -------------------------------------------------------------
extern float lowC15, d_x;

static int testKnobs(ofApp& app) {
    enum { X = 8, CC_X = 120, CC_LFO = 126, RECORD = 55, RESET = 59, LOW_BAND = 43, MID_BAND = 44, X_LARGEST = 64 };
    int failures = 0;
    auto check = [&](bool ok, const char* what) { printf("%s knobs: %s\n", ok ? "ok  " : "FAIL", what); failures += !ok; };
    auto send = [&](int cc, int v) { Script::send(app, cc, v); mock::frame++; app.update(); app.draw(); };
    auto idle = [&](int n) { while (n--) { mock::frame++; app.update(); app.draw(); } };
    auto reset = [&] { send(RECORD, 0); send(RESET, 127); send(RESET, 0); idle(10); };
    auto x = [&] { return p_lock_smoothed[X]; };
    auto norm = [](int v) { return (v - 63.5f) / 63.5f; };
    auto near = [](float a, float b) { return fabs(a - b) < .01; };

    bool caught = true;
    for (int start = 0; start < 12; start++) {
        reset();
        int v = start;
        for (; v <= 115; v += 12) send(CC_X, v);
        idle(10);
        caught &= near(x(), norm(v - 12));
    }
    check(caught, "a fast turn catches wherever it starts");

    reset();
    send(CC_X, 110);
    send(CC_X, 118);
    idle(10);
    check(x() == 0, "a knob that has not passed the stored value changes nothing");

    reset();
    send(X_LARGEST, 127);
    for (int v = 64; v <= 100; v++) send(CC_X, v);
    idle(10);
    check(near(x(), 10 * norm(100)), "the largest range reaches its full value");
    send(LOW_BAND, 127);
    send(CC_X, 100);
    send(LOW_BAND, 0);
    for (int v = 100; v >= 80; v--) send(CC_X, v);
    idle(10);
    check(near(x(), 10 * norm(80)), "and still works after visiting a band mapping");
    send(LOW_BAND, 127);
    send(CC_X, 80);
    send(LOW_BAND, 0);
    send(X_LARGEST, 0);
    for (int v = 80; v <= 127; v++) send(CC_X, v);
    for (int v = 127; v >= 90; v--) send(CC_X, v);
    idle(10);
    check(near(x(), norm(90)), "and after going back to the small range");

    reset();
    for (int v = 64; v <= 66; v++) send(CC_X, v);
    idle(10);
    check(near(x(), norm(66)), "small moves next to the center count");
    send(CC_X, 64);
    idle(10);
    check(x() == 0, "the center is exactly 0");

    reset();
    send(CC_X, 64);
    send(CC_X, 127);
    idle(1);
    check(x() > .9, "a move is nearly complete after two frames");

    reset();
    send(LOW_BAND, 127);
    for (int v = 64; v <= 90; v++) send(CC_LFO, v);
    send(LOW_BAND, 0);
    check(near(lowC15, norm(90)), "hue lfo can be mapped to audio");

    reset();
    send(MID_BAND, 127);
    for (int v = 64; v <= 100; v++) send(CC_X, v);
    send(MID_BAND, 0);
    auto moved = [&](float low, float mid) {
        mock::fftLow = low; mock::fftMid = mid;
        for (int i = 0; i < 20; i++) { app.update(); setLevels(app); app.draw(); }
        return d_x;
    };
    const float still = moved(0, 0), withLow = moved(200, 0), withMid = moved(0, 200);
    moved(0, 0);
    check(fabs(withLow - still) < .001 && fabs(withMid - still) > .001, "the mid amount of x follows the mid band");
    return failures;
}

// ---- randomizer ------------------------------------------------------------
#if __has_include("Randomizer.h")
#include "Randomizer.h"
extern float knobOutput[17];
extern int audioReactiveControlSwitch;

static int testRandomizer(ofApp& app) {
    enum { LOW = 43, MID = 44, HIGH = 42, RESET = 59, LOOP = Randomizer::loopLength,
           ROTATE = 11, CC_ROTATE = 123, X = 8, CC_X = 120, DELAY = 15, CC_DELAY = 127,
           CC_STEPS = 16, CC_GLIDE = 17, CC_HUE = 18, CC_PATTERN = 23 };
    int failures = 0;
    auto check = [&](bool ok, const char* what) { printf("%s random: %s\n", ok ? "ok  " : "FAIL", what); failures += !ok; };
    auto next = [&] { mock::frame++; app.update(); app.draw(); };
    auto send = [&](int cc, int v) { Script::send(app, cc, v); next(); };
    auto sweep = [&](int cc, int from, int to) { for (int v = from; v != to; v += to > from ? 1 : -1) send(cc, v); send(cc, to); };
    auto layer = [&](bool low, bool mid, bool high) { send(LOW, low * 127); send(MID, mid * 127); send(HIGH, high * 127); };
    auto reset = [&] { layer(0, 0, 0); send(RESET, 127); send(RESET, 0); for (int i = 0; i < 10; i++) next(); };
    auto loop = [&](int knob) { vector<float> v; for (int i = 0; i < LOOP; i++) { next(); v.push_back(knobOutput[knob]); } return v; };
    auto changes = [](const vector<float>& v) { int n = 0; for (size_t i = 0; i < v.size(); i++) n += v[i] != v[(i + 1) % v.size()]; return n; };
    auto low = [](const vector<float>& v) { return *min_element(v.begin(), v.end()); };
    auto high = [](const vector<float>& v) { return *max_element(v.begin(), v.end()); };

    reset();
    check(high(loop(ROTATE)) == 0, "off until asked for");

    layer(1, 1, 0);
    sweep(CC_ROTATE, 64, 95);                      // reach of about .5
    layer(0, 0, 0);
    const vector<float> first = loop(ROTATE);
    check(changes(first) == 16, "low+mid and a knob give 16 steps per loop");
    check(low(first) >= -.51 && high(first) <= .51 && high(first) - low(first) > .5, "within the chosen reach");
    check(first == loop(ROTATE), "the pattern repeats");
    check(high(loop(X)) == 0, "other knobs are left alone");

    sweep(CC_ROTATE, 95, 64);
    sweep(CC_ROTATE, 64, 110);
    for (int i = 0; i < 10; i++) next();
    const vector<float> moved = loop(ROTATE);
    check(low(moved) > .2 && high(moved) <= 1, "steps follow the knob and stay in its range");

    layer(0, 1, 1);
    sweep(CC_STEPS, 64, 127);
    check(changes(loop(ROTATE)) == 32, "mid+high: first knob sets the steps");
    sweep(CC_STEPS, 127, 0);
    check(changes(loop(ROTATE)) == 4, "down to 4");
    const vector<float> original = loop(ROTATE);
    auto sorted = [](vector<float> v) { sort(v.begin(), v.end()); return v; };
    sweep(CC_HUE, 0, 127);
    check(sorted(loop(ROTATE)) == sorted(original), "the hue knob is not a setting");
    sweep(CC_PATTERN, 1, 5);
    const vector<float> other = loop(ROTATE);
    sweep(CC_PATTERN, 5, 0);
    check(changes(loop(ROTATE)) == 0 && knobOutput[ROTATE] == p_lock_smoothed[ROTATE], "all the way left is off");
    sweep(CC_PATTERN, 0, 1);
    check(other != original && low(other) != low(original), "sharpen knob picks another pattern");
    check(sorted(loop(ROTATE)) == sorted(original), "and can go back to the first");
    sweep(CC_GLIDE, 0, 127);
    const vector<float> glide = loop(ROTATE);
    float jump = 0;
    for (int i = 1; i < LOOP; i++) jump = max(jump, fabs(glide[i] - glide[i - 1]));
    check(changes(glide) > 200 && jump < .05, "second knob slides instead of jumping");

    reset();
    check(high(loop(ROTATE)) == 0 && low(loop(ROTATE)) == 0, "reset turns it off");
    layer(1, 1, 0);
    sweep(CC_DELAY, 0, 127);
    layer(0, 0, 0);
    const vector<float> delay = loop(DELAY);
    check(low(delay) >= 0 && high(delay) <= 1 && changes(delay) == 16, "a knob at its end still moves, inside its range");
    layer(1, 1, 0);
    sweep(CC_DELAY, 127, 0);
    layer(0, 0, 0);
    check(high(loop(DELAY)) == 0, "turning a knob back to zero stops it");

    layer(1, 1, 0);
    send(LOW, 0);
    check(audioReactiveControlSwitch == 2, "letting go of one of two buttons leaves the other band");
    reset();
    return failures;
}
#else
static int testRandomizer(ofApp&) { return 0; }    // the original has none
#endif

static const int FRAMES = 150;

// The original app, built from this file too, cannot switch sources.
template <class App> static int testInputs(App&, long) { return 0; }
template <class App> static auto testInputs(App& app, int) -> decltype(app.openVideoSource(false), 0) {
    enum { LOW_BAND = 43, HIGH_BAND = 42, CLEAR = 58 };
    int failures = 0;
    auto check = [&](bool ok, const char* what) { printf("%s inputs: %s\n", ok ? "ok  " : "FAIL", what); failures += !ok; };
    auto send = [&](int cc, int v) { Script::send(app, cc, v); mock::frame++; app.update(); app.draw(); };
    auto start = [&](vector<mock::Camera> c) { mock::cameras = c; app.openVideoSource(false); return app.videoSource; };
    auto next = [&] { app.keyPressed('8'); app.update(); app.draw(); return app.videoSource; };

    check(start({{"HDA Webcam", true}, {"USB Video", true}}) == "/dev/USB Video", "a capture stick wins in the last port");
    check(start({{"USB Video", true}, {"HDA Webcam", true}}) == "/dev/USB Video", "and in the first port");
    check(next() == "/dev/HDA Webcam" && next() == "/dev/USB Video", "key 8 goes round the sources");
    check(start({{"HDA Webcam", true}}) == "/dev/HDA Webcam", "a webcam is used if there is nothing else");
    mock::cameras.push_back({"USB Video", true});
    check(next() == "/dev/USB Video", "a stick plugged in later is found");
    mock::cameras.pop_back();
    check(next() == "/dev/HDA Webcam", "and one that is gone is left");
    check(start({{"USB Video", false}, {"HDA Webcam", true}}) == "/dev/HDA Webcam", "a source that does not open is skipped");
    check(start({}).empty() && next().empty(), "no source at all is survived");
    start({{"HDA Webcam", true}, {"USB Video", true}});
    mock::unplugged = 1;
    check(next() == "/dev/HDA Webcam", "a device unplugged during the search is survived");
    mock::unplugged = 100;
    check(next() == "/dev/HDA Webcam", "and the source stays if the search keeps failing");
    mock::unplugged = 0;

    start({{"HDA Webcam", true}, {"USB Video", true}});
    send(CLEAR, 127); send(CLEAR, 0);
    const bool alone = app.videoSource == "/dev/USB Video";
    send(LOW_BAND, 127); send(HIGH_BAND, 127);
    send(CLEAR, 127); send(CLEAR, 0);
    const bool once = app.videoSource == "/dev/HDA Webcam";
    send(CLEAR, 127); send(CLEAR, 0);
    check(alone && once && app.videoSource == "/dev/USB Video", "clear switches the source only while low and high are lit");
    send(LOW_BAND, 0); send(HIGH_BAND, 0);

    const ofSoundDevice stick{"hw:USB Video,0", 1, true}, webcam{"hw:HDA Webcam USB,0", 2, true}, card{"hw:Sound Blaster,0", 2, true},
        alias{"default", 32, true}, output{"hw:Headphones,0", 0, true}, broken{"hw:Broken,0", 2, false};
    auto listen = [&](vector<mock::Camera> c, vector<ofSoundDevice> m) {
        start(c); mock::microphones = m; app.openAudioSource(); return app.audioSource;
    };
    const vector<mock::Camera> both = {{"HDA Webcam USB: HDA Webcam USB", true}, {"USB Video: USB Video", true}};
    check(listen(both, {stick, webcam, alias}) == webcam.name && listen(both, {webcam, stick, alias}) == webcam.name,
          "the webcam is the microphone when video comes from the stick, in any port");
    check(listen(both, {alias, output, stick, webcam, card}) == card.name, "a sound card wins");
    check(listen({both[1]}, {alias, stick}) == stick.name, "the stick's own sound is used if there is nothing else");
    check(listen({both[0]}, {alias, webcam}) == webcam.name, "so is the webcam's");
    check(listen(both, {broken, webcam}) == webcam.name, "a microphone that does not open is skipped");
    check(listen(both, {output}).empty(), "no microphone at all is survived");

    listen(both, {stick, webcam});
    ofSoundBuffer sound;
    for (int i = 0; i < 60; i++) { app.audioInput.audioIn(sound); this_thread::sleep_for(chrono::microseconds(1300)); }
    app.update();
    check(app.audioSource == webcam.name, "a microphone at its normal speed stays open");
    for (int i = 0; i < 60; i++) app.audioInput.audioIn(sound);
    app.update();
    check(app.audioSource.empty() && !app.audioInput.lost, "one that was unplugged is closed");

    listen(both, {stick, webcam});
    next();
    check(app.videoSource == "/dev/" + both[0].name && app.audioSource == webcam.name, "switching video to the webcam keeps its microphone");
    mock::microphones = {stick, webcam, card};
    next();
    check(app.audioSource == card.name, "key 8 finds a microphone plugged in later");
    const ofSoundDevice busy{"", 0, false};
    mock::microphones = {stick, busy};
    next();
    const bool fallback = app.audioSource == stick.name;
    mock::microphones = {stick, card};
    for (int i = 0; i < 70; i++) app.update();
    check(fallback && app.audioSource == card.name, "one that is busy at first is opened later");
    mock::microphones = {stick, busy};
    next();
    for (int i = 0; i < 400; i++) app.update();
    check(app.audioSource == stick.name && app.audioRetries == 0 && app.audioRetryFrames == 0, "one that stays busy is given up");
    mock::microphones = {stick, webcam, card};
    next();
    mock::microphones = {stick, webcam};
    send(CLEAR, 127); send(CLEAR, 0);
    const bool kept = app.audioSource == card.name;
    send(LOW_BAND, 127); send(HIGH_BAND, 127);
    send(CLEAR, 127); send(CLEAR, 0);
    check(kept && app.audioSource == webcam.name, "low, high and clear leave one that is gone, clear alone does not look");
    send(LOW_BAND, 0); send(HIGH_BAND, 0);
    return failures;
}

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

    if (mode == "controls") {
        ofApp app;
        app.setup();
        return testRecording(app) + testKnobs(app) + testRandomizer(app) + testInputs(app, 0) ? 1 : 0;
    }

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

    // bench: app state is global, so one process runs one scenario.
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
