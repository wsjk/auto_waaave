#include "MixerShader.h"

static void loadVariant(ofShader& shader, const std::string& name, const std::string& defines) {
    const bool ok = shader.setupShaderFromSource(GL_VERTEX_SHADER, defines + ofBufferFromFile(name + ".vert").getText())
        && shader.setupShaderFromSource(GL_FRAGMENT_SHADER, defines + ofBufferFromFile(name + ".frag").getText())
        && shader.bindDefaults()
        && shader.linkProgram();
    if (!ok) {
        ofLogError("MixerShader") << "cannot build " << name << " with:\n" << defines;
    }
}

void MixerShader::load(const std::string& name) {
    static const char* coords[COORDS] = {"#define COORDS_AFFINE\n", "#define COORDS_FOLDED\n", "#define COORDS_REACTIVE\n"};
    static const char* wraps[WRAPS] = {"#define WRAP_NONE\n", "#define WRAP_TOROID\n", "#define WRAP_MIRROR\n"};
    static const char* temporal[TEMPORAL] = {"", "#define TEMPORAL\n"};
    for (int c = 0; c < COORDS; c++) {
        for (int w = 0; w < WRAPS; w++) {
            for (int t = 0; t < TEMPORAL; t++) {
                loadVariant(variants[c][w][t], name, std::string(coords[c]) + wraps[w] + temporal[t]);
            }
        }
    }
}

const ofShader& MixerShader::begin(const MixerParams& p, ofTexture& feedback, ofTexture& previous) const {
    const bool reactive = p.vX != 0 || p.vY != 0 || p.vZ != 0 || p.vRotate != 0;
    const bool folded = p.horizontalMirror || p.verticalMirror;
    // Any mix counts, negative too: that is the strobing effect.
    const bool temporal = p.temporalMix != 0 || p.vTemporalMix != 0;
    // Toroid wraps into 0..1, which leaves mirror wrapping nothing to do.
    const ofShader& s = variants[reactive ? 2 : folded ? 1 : 0][p.toroid ? 1 : p.mirrorWrap ? 2 : 0][temporal];

    s.begin();
    s.setUniformTexture("fb", feedback, 1);
    if (temporal) {
        s.setUniformTexture("temporalFilter", previous, 2);
        s.setUniform1f("temporalFilterMix", p.temporalMix);
        s.setUniform1f("temporalFilterResonance", p.temporalResonance);
        s.setUniform1f("vtemporalFilterMix", p.vTemporalMix);
        s.setUniform1f("vFb1X", p.vTemporalResonance);
    }

    s.setUniform1f("lumakey", p.lumakey);
    s.setUniform1f("fbMix", p.mix);
    s.setUniform1f("fbHue", p.hue);
    s.setUniform1f("fbSaturation", p.sat);
    s.setUniform1f("fbBright", p.bright);
    s.setUniform2f("fbDisplace", p.x, p.y);
    s.setUniform1f("fbZDisplace", p.z);
    if (reactive) {
        s.setUniform1f("fbRotateAngle", p.rotate);
        s.setUniform2f("vDisplace", p.vX, p.vY);
        s.setUniform1f("vZ", p.vZ);
        s.setUniform1f("vRotate", p.vRotate);
    } else {
        s.setUniform2f("fbRotate", cos(p.rotate), sin(p.rotate));
    }
    s.setUniform1f("fbHuexMod", p.huexMod);
    s.setUniform1f("fbHuexOff", p.huexOff);
    s.setUniform1f("fbHuexLfo", p.huexLfo);

    s.setUniform2f("axisMirror", p.horizontalMirror, p.verticalMirror);
    s.setUniform2f("satBrightScale", p.saturationInvert ? -1 : 1, p.brightInvert ? -1 : 1);
    s.setUniform2f("satBrightOffset", p.saturationInvert, p.brightInvert);
    s.setUniform1f("hueSign", p.hueInvert ? -1 : 1);
    s.setUniform1f("lumakeySign", p.lumakeyInvert ? -1 : 1);

    s.setUniform1f("vLumakey", p.vLumakey);
    s.setUniform1f("vMix", p.vMix);
    s.setUniform1f("vHue", p.vHue);
    s.setUniform1f("vSat", p.vSat);
    s.setUniform1f("vBright", p.vBright);
    s.setUniform1f("vHuexMod", p.vHuexMod);
    s.setUniform1f("vHuexOff", p.vHuexOff);
    s.setUniform1f("vHuexLfo", p.vHuexLfo);
    return s;
}

void SharpenShader::load(const std::string& name) {
    loadVariant(variants[0], name, "");
    loadVariant(variants[1], name, "#define SHARPEN_BOOST\n");
}

const ofShader& SharpenShader::begin(float amount, float videoReactiveAmount) const {
    const ofShader& s = variants[amount > 0];
    s.begin();
    s.setUniform1f("sharpenAmount", amount);
    s.setUniform1f("vSharpenAmount", videoReactiveAmount);
    return s;
}
