// MixerShader.cpp prepends the COORDS_*, WRAP_* and TEMPORAL defines.
uniform mat4 modelViewProjectionMatrix;

attribute vec4 position;
attribute vec2 texcoord;

varying vec2 texCoordVarying;

#ifndef COORDS_REACTIVE
uniform vec2 fbDisplace;
uniform float fbZDisplace;
uniform vec2 fbRotate;      // cos, sin
varying vec2 fbCoordVarying;
#endif

void main()
{
    texCoordVarying = texcoord;
    gl_Position = modelViewProjectionMatrix * position;

#ifndef COORDS_REACTIVE
    //zoom, displace and rotate about the center of the screen. these are the
    //same for the whole frame, so the corners are enough
    vec2 c = (texcoord - .5) * fbZDisplace;
#ifdef COORDS_AFFINE
    c += fbDisplace;
    c = vec2(c.x*fbRotate.x - c.y*fbRotate.y, c.x*fbRotate.y + c.y*fbRotate.x) + .5;
#endif
    fbCoordVarying = c;
#endif
}
