// Plays made-up sounds into AudioAnalyzer and checks the three levels.
#include <random>
#include "AudioAnalyzer.h"

static int failures = 0;
static void check(bool ok, const string& what) { printf("%s audio: %s\n", ok ? "ok  " : "FAIL", what.c_str()); failures += !ok; }

using Sound = function<float(double)>;                // seconds -> sample
static Sound sine(double hz, double volume = .1) { return [=](double t) { return volume * sin(2 * M_PI * hz * t); }; }

struct Levels { float low, mid, high; };
struct Player {
    AudioAnalyzer analyzer;
    unsigned int rate;
    long frame = 0;
    Player(unsigned int rate = 44100) : rate(rate) { analyzer.setup(); }
    // In buffers of 128 frames, like the app.
    void playUntil(double seconds, const vector<Sound>& channels) {
        for (; (frame + 128) <= seconds * rate; frame += 128) {
            vector<float> samples;
            for (int i = 0; i < 128; i++) for (const Sound& c : channels) samples.push_back(c((frame + i) / double(rate)));
            ofSoundBuffer buffer(samples, channels.size(), rate);
            analyzer.audioIn(buffer);
        }
    }
    Levels levels() { analyzer.update(); return {analyzer.low, analyzer.mid, analyzer.high}; }
};
static Levels hear(const vector<Sound>& channels, unsigned int rate = 44100) {
    Player p(rate);
    p.playUntil(.3, channels);
    return p.levels();
}
// The app treats everything below 1 as 1, so smaller differences do not matter.
static bool near(float a, float b) { return fabs(a - b) <= .03 * max(fabs(a), fabs(b)) + 1; }
static bool same(Levels a, Levels b) { return near(a.low, b.low) && near(a.mid, b.mid) && near(a.high, b.high); }

int main() {
    bool low = true, mid = true, high = true;
    for (double hz : {55, 80, 120}) { Levels l = hear({sine(hz)}); low &= l.low > 20 && l.low > 5 * l.mid && l.low > 10 * l.high; }
    for (double hz : {250, 480, 1000, 1640, 1900}) { Levels l = hear({sine(hz)}); mid &= l.mid > 20 && l.mid > 10 * l.low && l.mid > 10 * l.high; }
    for (double hz : {2200, 5000, 9000}) { Levels l = hear({sine(hz)}); high &= l.high > 20 && l.high > 10 * l.low && l.high > 10 * l.mid; }
    check(low, "bass only moves the low band");
    check(mid, "the mid band has no gaps");
    check(high, "the high band reaches up to hi-hats");

    const Sound tone = sine(1000), silence = [](double) { return 0.f; };
    check(same(hear({tone, tone}), hear({tone})), "stereo gives the same levels as mono");
    Levels one = hear({tone, silence}), both = hear({tone});
    check(near(one.mid * 2, both.mid) && one.low < 1 && one.high < 1, "sound in one channel counts half and stays in its band");
    for (unsigned int rate : {48000, 96000}) {
        bool ok = true;
        for (double hz : {80, 1000, 5000}) ok &= same(hear({sine(hz)}, rate), hear({sine(hz)}));
        check(ok, to_string(rate) + " Hz gives the same levels as 44100");
    }
    Levels none = hear({silence});
    check(none.low == 0 && none.mid == 0 && none.high == 0, "silence is zero");

    // A kick at 1 second, looked at 30 times per second from different starting points.
    const Sound kick = [](double t) { t -= 1; return t < 0 ? 0 : .3 * exp(-t / .05) * sin(2 * M_PI * (50 * t + 3 * (1 - exp(-t / .03)))); };
    double slowest = 0, left = 0;
    for (int start = 0; start < 8; start++) {
        Player p;
        float peak = 0, last = 0;
        double when = 0;
        for (double t = .8 + start / 240.; t < 1.35; t += 1 / 30.) {
            p.playUntil(t, {kick});
            last = p.levels().low;
            if (last > peak) { peak = last; when = t - 1; }
        }
        slowest = max(slowest, when);
        left = max(left, double(last / peak));
    }
    printf("     kick: slowest peak after %.0f ms, %.1f%% left after 0.35 s\n", slowest * 1000, left * 100);
    check(slowest < .08, "a kick peaks within 80 ms");
    check(left < .05, "and is gone before the next one");

    Player p;
    p.playUntil(.3, {tone});
    p.analyzer.clear();
    Levels l = p.levels();
    check(l.low == 0 && l.mid == 0 && l.high == 0, "clearing silences it at once");
    return failures != 0;
}
