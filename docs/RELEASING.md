# Building GPView releases

Release packaging runs locally on native build hosts. This repository does not use `.github/workflows/` or bot-authored publication commits. Commit and push authorized release changes directly to `main` using the existing Git identity. Keep numerical implementations unchanged when adjusting packaging or desktop integration. The existing macOS development downloads were built and checked on native hosted Mac runners; their binaries, checksums, and verification reports remain available under `dist/macos/`.

## Linux

Build on Ubuntu 22.04 x86-64 to keep the glibc baseline at 2.35. The supplied builder pins the linuxdeploy download by SHA-256. A changed upstream download fails verification rather than silently replacing the tool.

Commit the source before creating a release. From the repository root, with Docker available:

```sh
docker build -t gpview-linux-builder packaging/linux
mkdir -p dist
docker run --rm -v "$PWD:/src:ro" -v "$PWD/dist:/out" gpview-linux-builder
```

The same recipe can run in an isolated Ubuntu 22.04 root filesystem without Docker. With the dependencies in `packaging/linux/Dockerfile` installed and the linuxdeploy AppImage extracted:

```sh
python3 tools/package-linux.py --linuxdeploy /path/to/squashfs-root/usr/bin/linuxdeploy
```

The script builds and runs CTest, installs into a temporary AppDir, collects runtime libraries and their Ubuntu copyright/license texts, verifies runtime paths and glibc requirements, and creates:

- `GPView-1.2.1-linux-x86_64.AppImage`
- `GPView-1.2.1-linux-x86_64.tar.gz`
- `GPView-1.2.1-linux-x86_64.build-info.json`
- `SHA256SUMS`

The manifest records the source commit, compiler, packaging tool hash, library hashes, and dependency package/source versions. Packages refuse uncommitted source by default; `--allow-dirty` is only for local development. Neither `.git/` nor the ignored `.local/` archive is copied into binary packages.

Run the installed-package check in a clean Ubuntu desktop environment with `python3`, `xvfb`, and `xauth`, but without VTK, FLTK, or Armadillo installed:

```sh
python3 tools/verify-linux-package.py dist --output-dir /tmp/gpview-package-check
```

It checks checksums, launch after relocation into a path containing spaces, XYZ and cube rendering, PNG capture, useful failure exits, and AppImage startup/rendering using extraction mode without FUSE. It writes logs, screenshots, and a JSON result. All 12 package checks pass in clean Ubuntu 22.04 and 24.04 environments; the PNG/JPEG-to-Ogg regression also passes. The package includes a matching set of vendor-neutral GLVND libraries, with GPU-specific drivers supplied by the host. This does not replace the established scientific reference suite or exercise every legacy reader and GUI workflow.

## macOS

**Status: unsigned Apple Silicon and Intel development DMGs are built and verified on native macOS runners. Developer ID signing and notarization remain pending.** Both architectures pass six source tests and seven package checks, including mounted-DMG relocation and molecule/cube rendering. The verified DMGs, checksums, and reports are saved under `dist/macos/` on `main`. Use a Mac of the intended architecture and a graphical login session for local builds. Install the [build dependencies](BUILDING.md#native-macos-source-build), then make a development DMG:

```sh
python3 tools/package-macos.py --unsigned --arch arm64
```

Use `--arch x86_64` on an Intel Mac with Intel dependencies. The script creates the icon and app bundle, collects non-system libraries using CMake BundleUtilities, checks dependency paths and architectures, records the minimum macOS version required by the bundled binaries, signs the bundle locally, runs the render smoke check, and creates an explicitly labeled `-unsigned.dmg`. This development artifact is not a public signed release.

For public distribution, collect copyright and license texts for every runtime dependency into a directory, including transitive libraries copied from Homebrew. Then use a Developer ID Application identity and an existing `notarytool` keychain profile:

```sh
python3 tools/package-macos.py --arch arm64 \
  --identity 'Developer ID Application: Your Name (TEAMID)' \
  --notary-profile GPView \
  --dependency-notices /path/to/dependency-notices
```

The script signs nested code before the app, verifies signatures, signs the DMG, submits it to Apple, staples the notarization ticket, verifies the image, and writes its SHA-256 checksum. Credentials stay in the Mac keychain. Signing and notarization follow [Apple's distribution instructions](https://developer.apple.com/documentation/xcode/creating-distribution-signed-code-for-the-mac/); library collection uses [CMake BundleUtilities](https://cmake.org/cmake/help/latest/module/BundleUtilities.html).

Before publishing either architecture, test the copied app on a second Mac without Homebrew installed: Finder launch, document opening, molecule/cube rendering, screenshots, plots, trajectory controls, and movie export. Run the established scientific reference cases before claiming numerical validation of a new platform or dependency configuration.

## Publishing

The verified Linux 1.2.1 AppImage, portable archive, build manifest, and checksums are committed under `dist/`. The Windows x86-64 preview and its manifest/checksums are committed under `dist/windows/`; see [Windows packaging](WINDOWS.md) for its Wine verification and native Windows status. The ignore rules explicitly select these release files; other packaging output remains ignored. When committing a new binary version, update those entries and the download links together. Preserve the source revision recorded in each build manifest so the executable remains traceable to the code used to build it.

For macOS updates, build on a native Mac, check the DMG checksum and recorded source revision, verify the installed app, and commit the selected downloads and verification evidence directly to `main` under `dist/macos/`. The checksums beside each existing DMG are suitable for `shasum -a256 -c`. These artifacts remain explicitly unsigned development downloads until the separate Developer ID signing and notarization requirements are met.

GitHub release assets can also provide these downloads. Include the verified runtime platforms and remaining limitations in release notes. Tag the exact source revision used by the packages; preserve the existing release tags.

GPView uses Apache-2.0; bundled libraries keep their own terms and notices. Original author credits and the existing matplot acknowledgment remain in `NOTICE`. No matplot library is linked or vendored. See [licensing](LICENSING.md).
