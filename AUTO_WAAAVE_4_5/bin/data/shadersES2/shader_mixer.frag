// MixerShader.cpp prepends one define from each group:
//   COORDS_AFFINE    feedback coords come straight from the vertex shader
//   COORDS_FOLDED    horizontal/vertical mirror folds them per pixel first
//   COORDS_REACTIVE  input brightness moves x/y/z/rotate, all math per pixel
//   WRAP_NONE, WRAP_TOROID, WRAP_MIRROR
//   TEMPORAL         only when the temporal filter contributes
precision highp float;

//tex0=external input
uniform sampler2D tex0;
//fb = feedback framebuffer
uniform sampler2D fb;
//temporal filter=previous frame
uniform sampler2D temporalFilter;

//continuous controls
uniform float fbMix;
uniform float lumakey;
uniform float temporalFilterMix;
uniform vec2 fbDisplace;
uniform float fbZDisplace;
uniform vec2 fbRotate;      // cos, sin
uniform float fbRotateAngle;
uniform float fbHue;
uniform float fbSaturation;
uniform float fbBright;
uniform float fbHuexMod;
uniform float fbHuexOff;
uniform float fbHuexLfo;
uniform float temporalFilterResonance;

//switches, as numbers so the shader needs no branches
uniform vec2 satBrightScale;    // 1, or -1 when inverted
uniform vec2 satBrightOffset;   // 0, or  1 when inverted
uniform float hueSign;          // 1, or -1 when inverted
uniform float lumakeySign;      // 1, or -1 to key the brights
uniform vec2 axisMirror;        // 1 to mirror that axis

//videoreactive controls
uniform float vLumakey;
uniform float vMix;
uniform float vHue;
uniform float vSat;
uniform float vBright;
uniform float vtemporalFilterMix;
uniform float vFb1X;
uniform vec2 vDisplace;
uniform float vZ;
uniform float vRotate;
uniform float vHuexMod;
uniform float vHuexOff;
uniform float vHuexLfo;

//location
varying vec2 texCoordVarying;
#ifndef COORDS_REACTIVE
varying vec2 fbCoordVarying;
#endif

//----------------------------------------------------------------------
vec3 rgb2hsb(in vec3 c)
{
    vec4 K = vec4(0.0, -1.0 / 3.0, 2.0 / 3.0, -1.0);
    vec4 p = mix(vec4(c.bg, K.wz), vec4(c.gb, K.xy), step(c.b, c.g));
    vec4 q = mix(vec4(p.xyw, c.r), vec4(c.r, p.yzx), step(p.x, c.r));
    
    float d = q.x - min(q.w, q.y);
    float e = 1.0e-10;
    return vec3(abs(q.z + (q.w - q.y) / (6.0 * d + e)), d / (q.x + e), q.x);
}
//--------------------------------------------------------------------
vec3 hsb2rgb(in vec3 c)
{
    vec3 p = abs(fract(c.xxx + vec3(1.0, 2.0 / 3.0, 1.0 / 3.0)) * 6.0 - 3.0);
    return c.z * mix(vec3(1.0), clamp(p - 1.0, 0.0, 1.0), c.y);
}
//---------------------------------------------------------------------
void main()
{
	vec3 inputColor = texture2D(tex0, texCoordVarying).rgb;

	//videoreactive attenuator, the brightness of the input
	float VVV = max(max(inputColor.r, inputColor.g), inputColor.b);

	/*********coordinate zones******************/
#ifdef COORDS_AFFINE
	vec2 fbCoord = fbCoordVarying;
#else
#ifdef COORDS_FOLDED
	vec2 fbCoord = fbCoordVarying;
	vec2 displace = fbDisplace;
	vec2 rotation = fbRotate;
#else
	vec2 fbCoord = (texCoordVarying - .5)*fbZDisplace*(1.0 + vZ*VVV);
	vec2 displace = fbDisplace + vDisplace*VVV;
	float theta = fbRotateAngle + vRotate*VVV;
	vec2 rotation = vec2(cos(theta), sin(theta));
#endif
	fbCoord = mix(fbCoord, -abs(fbCoord), axisMirror) + displace;
	fbCoord = vec2(fbCoord.x*rotation.x - fbCoord.y*rotation.y,
	               fbCoord.x*rotation.y + fbCoord.y*rotation.x) + .5;
#endif

	//wrap coords around y and x direction. beyond -1 the original reflects
#ifdef WRAP_TOROID
	fbCoord = fract(mix(fbCoord, -fbCoord, step(fbCoord, vec2(-1.0))));
#endif
	//mirror coords around y and x direction
#ifdef WRAP_MIRROR
	fbCoord = 1.0 - abs(mod(abs(fbCoord), 2.0) - 1.0);
#endif

	/*****color zones*****/
	vec3 fbColor = texture2D(fb, fbCoord).rgb;

	//black outside the frame so that it doesnt do that annoying color stretch
#ifdef WRAP_NONE
	vec2 inside = step(abs(fbCoord - .5), vec2(.5));
	fbColor *= inside.x*inside.y;
#endif

	vec3 hsb = rgb2hsb(fbColor);

	//attenuate hue & chaotic huezones
	hsb.x = abs(hsb.x*fbHue*(1.0 + vHue*VVV) + (fbHuexLfo + vHuexLfo*VVV)*sin(hsb.x/3.14));
	hsb.x = fract(hueSign*(mod(hsb.x, fbHuexMod + vHuexMod*VVV) + fbHuexOff + vHuexOff*VVV));
	//attenuate and invert sat and bright
	hsb.yz = clamp(hsb.yz*vec2(fbSaturation, fbBright)*(1.0 + vec2(vSat, vBright)*VVV), 0.0, 1.0);
	hsb.yz = hsb.yz*satBrightScale + satBrightOffset;

	fbColor = hsb2rgb(hsb);

	/****MIX AND KEYING**/
	//first 'additive/subtractive' lerping
	vec3 color = mix(inputColor, fbColor, fbMix + vMix*VVV);

	//janky keying
	if(lumakeySign*VVV < lumakeySign*(lumakey + vLumakey*VVV)){color = fbColor;}

	//add temporal filter into the mix
#ifdef TEMPORAL
	vec3 past = texture2D(temporalFilter, texCoordVarying).rgb;
	//scale brightness and saturation. hue does not change, so this can be done
	//without going through hsb: every channel is bright*(1-sat*(max-c)/(max-min))
	float hi = max(max(past.r, past.g), past.b);
	float range = hi - min(min(past.r, past.g), past.b);
	float boost = temporalFilterResonance*(1.0 + vFb1X*VVV);
	vec2 bs = clamp(vec2(hi, range/(hi + 1.0e-10))*(1.0 + vec2(.5, .25)*boost), 0.0, 1.0);
	past = bs.x*(1.0 - bs.y*(hi - past)/(range + 1.0e-10));
	color = mix(color, past, temporalFilterMix + vtemporalFilterMix*VVV);
#endif

	gl_FragColor = vec4(color, 1.0);
}
