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

## macOS development builds

Download the DMG for your Mac:

| Architecture | DMG | SHA-256 | Native verification |
| --- | --- | --- | --- |
| Apple Silicon (`arm64`) | [Download](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/macos/GPView-1.2.1-macos-arm64-unsigned.dmg) | [Checksum](../dist/macos/GPView-1.2.1-macos-arm64-unsigned.dmg.sha256) | [Report](../dist/macos/GPView-1.2.1-macos-arm64.verification.json) |
| Intel (`x86_64`) | [Download](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/macos/GPView-1.2.1-macos-x86_64-unsigned.dmg) | [Checksum](../dist/macos/GPView-1.2.1-macos-x86_64-unsigned.dmg.sha256) | [Report](../dist/macos/GPView-1.2.1-macos-x86_64.verification.json) |

Keep the checksum file beside the download and verify it with `shasum -a256 -c FILE.dmg.sha256`, using the downloaded checksum filename. Open the DMG and copy `GPView.app` into Applications. Runtime libraries are bundled with the app.

These development builds use local ad hoc code signatures; they are not Developer ID signed or notarized. Native checks passed on macOS 15.8.2 for Apple Silicon and 15.7.9 for Intel. Both builds pass six source tests and seven package checks covering the checksum, DMG mount, relocated app signature, usage/version, and molecule/cube rendering. Older macOS versions and installation on a second Mac without Homebrew have not been checked. The app records the minimum macOS version required by its bundled libraries in `Contents/Info.plist`.

### If macOS says Apple could not verify GPView

Gatekeeper can block these development builds because they are not Apple-notarized. Successful build and rendering checks do not replace Apple's notarization check. For a repository download whose checksum you have verified, you can choose to allow this specific app:

1. Copy `GPView.app` from the DMG into Applications.
2. Try opening that copy once, then dismiss the warning.
3. Open **System Settings → Privacy & Security** and scroll to **Security**.
4. Find the message about GPView, choose **Open Anyway**, and authenticate or confirm **Open** when prompted.

Apple saves an exception for this app. The Open Anyway option is available for about an hour after the blocked attempt. See [Apple's opening instructions](https://support.apple.com/en-us/102445) and [app-specific security exceptions](https://support.apple.com/guide/mac-help/mh40617/mac). A Developer ID–signed and notarized build is needed to remove this verification warning for future downloads.

Build and signing instructions are in [building releases](RELEASING.md#macos).

## Source builds and dynamics

See [building](BUILDING.md) for development dependencies and the optional Linux dynamics executable. Desktop binary packages do not include the dynamics workflows.
