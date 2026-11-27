FROM ubuntu:22.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install --no-install-recommends -y \
    cmake ninja-build python3 git ca-certificates zstd file \
    g++-mingw-w64-x86-64-posix wine64 xvfb xauth \
    libgl1-mesa-dri libglx-mesa0 fonts-dejavu-core && rm -rf /var/lib/apt/lists/*
WORKDIR /work
ENTRYPOINT ["python3", "/src/tools/build-windows-cross.py", "--work-dir", "/work", "--output-dir", "/out"]
