#pragma once

#include "ofMain.h"

// Where does each frame go? Run the app with
//   AW_PROFILE=1   CPU time per stage
//   AW_PROFILE=gpu also waits for the GPU after each stage, so GPU work is
//                  charged to the stage that caused it. Slower overall.
// Averages are printed every 5 seconds or so. Costs nothing when unset.
class FrameProfiler {
public:
    FrameProfiler() {
        const char* v = getenv("AW_PROFILE");
        enabled = v && *v && string(v) != "0";
        gpu = enabled && string(v) == "gpu";
    }

    // Charge the time since the previous mark to this stage.
    void mark(const char* stage) {
        if (!enabled) return;
        if (gpu) glFinish();
        const uint64_t now = ofGetElapsedTimeMicros();
        if (last) {
            size_t i = 0;
            while (i < stages.size() && stages[i].first != stage) i++;
            if (i == stages.size()) stages.push_back({stage, 0});
            stages[i].second += now - last;
        }
        last = now;
    }

    void endFrame() {
        if (!enabled || ++frames < 150) return;
        stringstream line;
        uint64_t total = 0;
        for (auto& s : stages) {
            line << s.first << " " << ofToString(s.second / 1000.f / frames, 2) << "  ";
            total += s.second;
            s.second = 0;
        }
        ofLogNotice("profile") << "fps " << ofToString(total ? frames * 1e6f / total : 0, 1) << "  ms/frame: " << line.str();
        frames = 0;
    }

private:
    bool enabled = false, gpu = false;
    uint64_t last = 0;
    int frames = 0;
    vector<pair<string, uint64_t>> stages;
};
