# The compiler version and headers of the Pi image (Raspbian Stretch, GCC 6.3).
FROM debian:stretch-slim
RUN printf 'deb http://archive.debian.org/debian stretch main\n' > /etc/apt/sources.list && dpkg --add-architecture armhf && apt-get -o Acquire::Check-Valid-Until=false update && apt-get install -y --no-install-recommends --allow-unauthenticated g++-arm-linux-gnueabihf git ca-certificates
RUN mkdir /sr /d && cd /d && for p in libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev libglib2.0-dev libboost1.62-dev libboost-system1.62-dev libboost-filesystem1.62-dev libcairo2-dev libfreetype6-dev libasound2-dev libfontconfig1-dev libudev-dev libcurl4-openssl-dev librtaudio-dev libfftw3-dev liburiparser-dev libfreeimage-dev libpng-dev libx11-dev x11proto-core-dev; do apt-get download --allow-unauthenticated $p:armhf 2>/dev/null || apt-get download --allow-unauthenticated $p; done; for f in *.deb; do dpkg -x $f /sr; done
WORKDIR /r
RUN git config --global advice.detachedHead false \
 && get() { git clone -q --depth 1 -b "$2" "https://github.com/$1.git" "$3"; } \
 && pin() { git init -q "$3" && git -C "$3" fetch -q --depth 1 "https://github.com/$1.git" "$2" && git -C "$3" checkout -q FETCH_HEAD; } \
 && get openframeworks/openFrameworks 0.10.1 of \
 && get g-truc/glm 0.9.9.0 glm && get nlohmann/json v3.1.2 json && get nemtrif/utfcpp v2.3.6 utfcpp \
 && get zeux/pugixml v1.9 pugixml && get danomatika/ofxMidi 1.1.0 ofxMidi \
 && pin memononen/libtess2 cb2755f65ef28b303d9b7c70477dee4f0deef4e0 libtess2 \
 && pin raspberrypi/userland a54a0dbb2b8dcf9bafdddfc9a9374fb51d97e976 userland \
 && pin kylemcdonald/ofxFft b5208b332efcb6172d19776f018468efaf9da8ea ofxFft
COPY compile.sh /compile.sh
CMD ["bash", "/compile.sh"]
