# Runs in the container. /app is AUTO_WAAAVE_4_5, read only. Compiles, does not link.
CXX=arm-linux-gnueabihf-g++; $CXX --version | head -1; cd /r
I="-I/r/pugixml/src -I/r/json/single_include -I/r/json/single_include/nlohmann -I/r/glm -I/r/utfcpp/source -I/r/libtess2/Include"
for d in $(find of/libs/openFrameworks ofxFft/src ofxFft/libs ofxMidi/src ofxMidi/libs -type d -not -path '*/.git*'); do I="$I -I/r/$d"; done
U=/r/userland; I="$I -I$U -I$U/interface/khronos/include -I$U/interface/vcos/pthreads -I$U/interface/vmcs_host/linux -I$U/host_applications/linux/libs/bcm_host/include"
S=/sr/usr/include; A=arm-linux-gnueabihf; F="-I$S/gstreamer-1.0 -I/sr/usr/lib/$A/gstreamer-1.0/include -I$S/glib-2.0 -I/sr/usr/lib/$A/glib-2.0/include -I$S/cairo -I$S/freetype2 -idirafter $S -idirafter $S/$A"
mkdir -p /tmp/o
for f in main ofApp MixerShader; do ( $CXX -c -std=c++14 -O2 -Wall -Wno-psabi -marm -march=armv6 -mfpu=vfp -mfloat-abi=hard -DTARGET_RASPBERRY_PI -DTARGET_POSIX -D_LARGEFILE64_SOURCE -D_FILE_OFFSET_BITS=64 -DGLM_ENABLE_EXPERIMENTAL -DSTANDALONE -DPIC -D_REENTRANT -D__STDC_CONSTANT_MACROS -D__STDC_LIMIT_MACROS -DUSE_VCHIQ_ARM -D__VCCOREVER__=0x04000000 -DHAVE_LIBBCM_HOST -DUSE_EXTERNAL_LIBBCM_HOST -DOF_SOUNDSTREAM_RTAUDIO $I $F /app/src/$f.cpp -o /tmp/o/$f.o 2>&1 && echo "ok   $f.cpp" || echo "FAIL $f.cpp" ) & done | tee /tmp/log; ! grep -q "^FAIL" /tmp/log
