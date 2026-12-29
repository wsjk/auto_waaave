#pragma once

#include <algorithm>
#include <cstdint>

// Moves knobs to random values in steps, on top of whatever the knob or the
// motion recording is doing. The pattern repeats every loop. Patterns are
// computed from their number, so the same number always gives the same one back.
class Randomizer {
public:
    static const int loopLength = 240;      // frames, 8 seconds

    float amount[16];                       // how far each knob strays. the sign does not matter
    float steps, glide, pattern;            // settings, all 0 to 1 like a knob. pattern 0 is off

    Randomizer() { reset(); }

    void reset() {
        std::fill(amount, amount + 16, 0.0f);
        steps = .5f;                        // 16 steps
        glide = 0;
        pattern = 1 / 127.0f;               // on, so that setting an amount is enough
    }

    // Once per frame.
    void advance() { frame = (frame + 1) % loopLength; }

    int stepCount() const { return 4 << std::min(3, int(steps * 4)); }     // 4, 8, 16 or 32

    // The value to use for a knob that is at value and can reach low to high.
    float apply(int knob, float value, float low, float high) const {
        const float reach = amount[knob] < 0 ? -amount[knob] : amount[knob];
        if (reach == 0 || pattern == 0) return value;
        const int count = stepCount();
        const float position = float(frame * count) / loopLength;
        const int step = int(position);
        float r = random(knob, step);
        // glide is the part of each step spent sliding over from the last one
        const float within = position - step;
        if (within < glide) {
            const float before = random(knob, (step + count - 1) % count);
            r = before + (r - before) * within / glide;
        }
        // Choose only from what the knob can reach, so that a knob at the end of
        // its travel still moves on every step. value can be outside of low to
        // high after a range button was released, and must not be pulled back.
        const float from = std::min(value, std::max(low, value - reach));
        const float to = std::max(value, std::min(high, value + reach));
        return from + (to - from) * r;
    }

private:
    int frame = 0;

    // 0 to 1
    float random(int knob, int step) const {
        uint32_t h = (uint32_t(pattern * 127 + .5f) << 16 | uint32_t(knob) << 8 | uint32_t(step)) + 0x9e3779b9u;
        h = (h ^ h >> 16) * 0x85ebca6bu;
        h = (h ^ h >> 13) * 0xc2b2ae35u;
        h ^= h >> 16;
        return (h >> 8) / 16777215.0f;
    }
};
