# Mesa's compiler for the Pi 3 GPU, with a fake kernel driver so it runs on a PC.
FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends g++ make git ca-certificates meson ninja-build pkg-config python3-mako bison flex libdrm-dev libexpat1-dev zlib1g-dev libgles2-mesa-dev libegl1-mesa-dev curl xz-utils libelf-dev
RUN git clone -q --depth 1 -b mesa-22.3.7 https://gitlab.freedesktop.org/mesa/mesa.git /mesa && cd /mesa && meson setup b -Dgallium-drivers=vc4 -Dvulkan-drivers= -Dplatforms= -Dglx=disabled -Degl=enabled -Dgbm=enabled -Dgles1=disabled -Dgles2=enabled -Dllvm=disabled -Dtools=drm-shim -Dbuildtype=release -Dprefix=/opt/mesa -Dglvnd=false -Dvideo-codecs= -Dshared-glapi=enabled && ninja -C b install
COPY patch.py /patch.py
RUN python3 /patch.py && ninja -C /mesa/b install >/dev/null
COPY cost.sh /cost.sh
ENTRYPOINT ["bash", "/cost.sh"]
