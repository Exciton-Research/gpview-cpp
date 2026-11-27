FROM ubuntu:22.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install --no-install-recommends -y \
    build-essential cmake ninja-build python3 git curl ca-certificates file \
    libvtk9-dev libfltk1.3-dev libarmadillo-dev libopengl0 libglx0 libgl1 patchelf desktop-file-utils \
    squashfs-tools zsync xvfb xauth && rm -rf /var/lib/apt/lists/*
RUN mkdir -p /opt/linuxdeploy /work && \
    curl -fLsS https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage -o /opt/linuxdeploy/tool.AppImage && \
    echo 'df908b19f1ed1cdafa79508d415aa12d6c56ce4d56d4149aa8c09286718706e5  /opt/linuxdeploy/tool.AppImage' | sha256sum -c - && \
    chmod +x /opt/linuxdeploy/tool.AppImage && cd /opt/linuxdeploy && \
    ./tool.AppImage --appimage-extract >/dev/null
WORKDIR /work
ENTRYPOINT ["python3", "/src/tools/package-linux.py", "--build-dir", "/work/build", "--output-dir", "/out", "--linuxdeploy", "/opt/linuxdeploy/squashfs-root/usr/bin/linuxdeploy"]
