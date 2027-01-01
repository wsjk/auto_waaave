#!/usr/bin/env python3
"""Make AUTO_MESH_0 draw the same picture with less work.

  patch_auto_mesh_speed.py <AUTO_MESH_0 folder>

AUTO_MESH is not in this repo. As it is, it makes three noise images per frame, which takes about 29 ms on a Pi 3B,
although only the noise wave shape uses them. Works before or after patch_auto_mesh.py. Build it with "make"
afterwards. Sharing corners between the triangles of the mesh was tried too, and made no difference.
"""
import os
import re
import sys

src = os.path.join(sys.argv[1], "src")


def edit(name, changes):
    path = os.path.join(src, name)
    with open(path, newline="") as f:
        text = f.read().replace("\r\n", "\n")
    for old, new in changes:
        text, count = re.subn(old, lambda match: new, text, flags=re.S)
        if count != 1:
            sys.exit("%s: expected this once, nothing changed: %r" % (name, old))
    return path, text


edits = [
    edit("ofApp.h", [
        (r"ofImage perlin_noise\(float theta, float resolution, ofImage noise_image\);",
         "void perlin_noise(float theta, float resolution, ofImage& noise_image);"),
    ]),
    edit("ofApp.cpp", [
        (r"\tx_noise_image=perlin_noise\(.*?z_noise_image\);\n", """\
\t//the shader reads these only for lfo shape 3
\tif(xLfoShape==3){perlin_noise(x_lfo_arg,p_lockSmoothed[4],x_noise_image);}
\tif(yLfoShape==3){perlin_noise(y_lfo_arg,p_lockSmoothed[5],y_noise_image);}
\tif(zLfoShape==3){perlin_noise(z_lfo_arg,p_lockSmoothed[3],z_noise_image);}
"""),
        (r"ofImage ofApp::perlin_noise\(float theta, float resolution, ofImage noise_image\)\{",
         "void ofApp::perlin_noise(float theta, float resolution, ofImage& noise_image){"),
        (r"    for\(int y=0; y<h; y\+\+\) \{\n        for\(int x=0; x<w; x\+\+\) \{\n            int i = y \* w \+ x;", """\
    //the shader reads texture coordinates 0 to .5, plus one pixel for filtering
    const ofTextureData& texture = noise_image.getTexture().getTextureData();
    int used_w = std::min(w, int(texture.tex_w)/2+1);
    int used_h = std::min(h, int(texture.tex_h)/2+1);
    for(int y=0; y<used_h; y++) {
        for(int x=0; x<used_w; x++) {
            int i = y * w + x;"""),
        (r"    noise_image\.update\(\);\n    return noise_image;\n", "    noise_image.update();\n"),
    ]),
]
for path, text in edits:
    with open(path, "w", newline="") as f:
        f.write(text.replace("\n", "\r\n"))
print("patched " + src)
