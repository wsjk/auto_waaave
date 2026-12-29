// MixerShader.cpp prepends SHARPEN_BOOST when sharpenAmount is above zero.
// The app skips this pass completely when there is nothing to sharpen.
precision highp float;

uniform sampler2D tex0;

uniform float sharpenAmount;
uniform float vSharpenAmount;
varying vec2 texCoordVarying;

//-------------------------
float brightness(in vec2 offset)
{
    vec3 c = texture2D(tex0, texCoordVarying + offset).rgb;
    return max(max(c.r, c.g), c.b);
}
#ifdef SHARPEN_BOOST
//-------------------------
vec3 rgb2hsb(in vec3 c)
{
    vec4 K = vec4(0.0, -1.0 / 3.0, 2.0 / 3.0, -1.0);
    vec4 p = mix(vec4(c.bg, K.wz), vec4(c.gb, K.xy), step(c.b, c.g));
    vec4 q = mix(vec4(p.xyw, c.r), vec4(c.r, p.yzx), step(p.x, c.r));
    
    float d = q.x - min(q.w, q.y);
    float e = 1.0e-10;
    return vec3(abs(q.z + (q.w - q.y) / (6.0 * d + e)), d / (q.x + e), q.x);
}
//---------------------------
vec3 hsb2rgb(in vec3 c)
{
    vec3 p = abs(fract(c.xxx + vec3(1.0, 2.0 / 3.0, 1.0 / 3.0)) * 6.0 - 3.0);
    return c.z * mix(vec3(1.0), clamp(p - 1.0, 0.0, 1.0), c.y);
}
#endif
//-------------------------
void main()
{
	//sharpen brightness only: two pixels out on each diagonal
	const float X = 2.0*.0015625;
	const float Y = 2.0*.0020833;
	float around = .125*(brightness(vec2(X, Y)) + brightness(vec2(-X, Y)) +
	                     brightness(vec2(-X, -Y)) + brightness(vec2(X, -Y)));

	vec3 color = texture2D(tex0, texCoordVarying).rgb;
	float bright = max(max(color.r, color.g), color.b);
	float amount = sharpenAmount + vSharpenAmount*bright;
	float sharpened = bright - amount*around;

#ifdef SHARPEN_BOOST
	//got to boost that bb
	vec3 hsb = rgb2hsb(color);
	hsb.z = sharpened*(1.0 + .45*amount);
	hsb.x *= 1.0 + .25*amount;
	color = hsb2rgb(hsb);
#else
	//hue and saturation stay, so scaling by brightness is enough
	color = sharpened*(1.0 - (bright - color)/(bright + 1.0e-10));
#endif

	gl_FragColor = vec4(color, 1.0);
}
