#pragma once

#include "ofMain.h"

// Everything the mixer pass needs for one frame. The v* values are how much
// the brightness of the input moves the matching control.
struct MixerParams {
    float lumakey, mix, hue, sat, bright;
    float temporalMix, temporalResonance;
    float x, y, z, rotate;
    float huexMod, huexOff, huexLfo;

    float vLumakey, vMix, vHue, vSat, vBright;
    float vTemporalMix, vTemporalResonance;
    float vX, vY, vZ, vRotate;
    float vHuexMod, vHuexOff, vHuexLfo;

    bool toroid, mirrorWrap;
    bool horizontalMirror, verticalMirror;
    bool brightInvert, saturationInvert, hueInvert;
    bool lumakeyInvert;
};

// shader_mixer compiled once per combination of features that change how much
// work each pixel takes. The Pi's GPU runs both sides of most branches, so
// leaving unused features out is much cheaper than switching them off with a
// uniform. All variants are built at startup: compiling during a set stutters.
class MixerShader {
public:
    void load(const std::string& name);

    // Bind the cheapest variant that renders p, with its uniforms set. Input is
    // drawn after this, then end() is called on the returned shader.
    const ofShader& begin(const MixerParams& p, ofTexture& feedback, ofTexture& previous) const;

private:
    enum { COORDS = 3, WRAPS = 3, TEMPORAL = 2 };
    ofShader variants[COORDS][WRAPS][TEMPORAL];
};

class SharpenShader {
public:
    void load(const std::string& name);
    // With both amounts at zero the pass changes nothing and can be skipped.
    static bool isNeeded(float amount, float videoReactiveAmount) { return amount != 0 || videoReactiveAmount != 0; }
    const ofShader& begin(float amount, float videoReactiveAmount) const;

private:
    ofShader variants[2];
};
