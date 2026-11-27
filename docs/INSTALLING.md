# Installing GPView

## Linux x86-64

The compiled [AppImage](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/GPView-1.2.1-linux-x86_64.AppImage), [portable archive](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/GPView-1.2.1-linux-x86_64.tar.gz), [build manifest](../dist/GPView-1.2.1-linux-x86_64.build-info.json), and [SHA256SUMS](../dist/SHA256SUMS) are committed under `dist/`. Download them from the repository or use the files included in your checkout.

Packages include VTK, FLTK, Armadillo, and their numerical runtime libraries. You need a Linux x86-64 desktop with glibc 2.35 or newer, X11 or XWayland, and functioning OpenGL 3.2 or newer drivers. Ubuntu 22.04 is the build baseline; package launch and rendering have been verified on clean Ubuntu 22.04 and 24.04 environments. GPU drivers and the system windowing libraries come from your operating system.

Verify the downloaded files together:

```sh
sha256sum -c SHA256SUMS
```

For the AppImage:

```sh
chmod +x GPView-1.2.1-linux-x86_64.AppImage
./GPView-1.2.1-linux-x86_64.AppImage
```

If FUSE is unavailable, use `./GPView-1.2.1-linux-x86_64.AppImage --appimage-extract-and-run`, or use the archive:

```sh
tar -xzf GPView-1.2.1-linux-x86_64.tar.gz
cd GPView-1.2.1-linux-x86_64
./GPView examples/water.xyz
```

Keep the extracted directory together. You can move it anywhere, including a path containing spaces. No compiler, development libraries, root installation, or global library-path changes are needed. Remove the directory or AppImage to uninstall.

Use **File → Open a File** to load a molecule or cube. `./GPView examples/synthetic-orbital.cube` opens the supplied synthetic cube. `./GPView --help` lists startup options. Packaged dependency notices are in `usr/share/licenses/`; `BUILD-INFO.json` records the source revision and bundled library hashes.

## Windows x86-64 preview

Download the [Windows ZIP](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/windows/GPView-1.2.1-windows-x86_64-preview.zip), [checksums](../dist/windows/SHA256SUMS), and [build manifest](../dist/windows/GPView-1.2.1-windows-x86_64-preview.build-info.json). Extract the entire ZIP, then open `bin/gpview.exe`. Keep the DLLs beside the executable. The package includes its application libraries and dependency notices; no compiler, VTK, FLTK, Armadillo, or Python installation is needed to run it. A working OpenGL 3.2 or newer driver is required.

This is a preview checked under Wine on Linux. Native Windows verification remains pending. Five source tests and thirteen ZIP/package checks pass, including launch with a clean dependency search path, molecule/cube rendering, screenshots, input errors, and checksums. See [Windows verification](WINDOWS.md) for the native check procedure.

## macOS

A compiled Mac release is not available from this Linux build environment. Native app and DMG packaging instructions are in [building releases](RELEASING.md#macos). Once a signed and notarized DMG has been built and tested on a Mac, users can open it and drag `GPView.app` into Applications. Do not advertise a macOS version as supported until that native verification is complete.

## Source builds and dynamics

See [building](BUILDING.md) for development dependencies and the optional Linux dynamics executable. Desktop binary packages do not include the dynamics workflows.
