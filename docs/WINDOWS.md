# Windows build and packaging

The desktop application cross-compiles to a Windows x86-64 executable. Five Windows source tests pass under Wine 6.0.3: real/complex BLAS and LAPACK, cube regression, usage, version, and PNG/JPEG movie export. Thirteen ZIP/package checks also pass in a fresh Wine prefix, including molecule/cube rendering, screenshots, invalid input, launching with SDK directories removed from DLL search paths, and checksums. These are Wine checks; native Windows verification remains pending. The downloadable preview is linked in [installation](INSTALLING.md#windows-x86-64-preview).

The checked toolchain uses MinGW-w64 GCC 10, VTK 9.6.2, FLTK 1.4.5, upstream Armadillo 10.8.2, and OpenBLAS 0.3.34. The numerical and dynamics source files remain unchanged. The Windows resource now compiles with both toolchains, and startup includes the platform declarations before headers that import the standard namespace.

Use a consistent Windows dependency SDK. The prebuilt MSYS2 Armadillo configuration inspected during verification selected 64-bit BLAS integers with its wrapper, which Armadillo explicitly reports as unsupported. The verified build uses a separately configured upstream 10.8.2 wrapper. The linear algebra test rejects this incompatible wrapper configuration and checks real and complex multiplication, eigenproblems, linear solving, and SVD against fixed references and residuals.

## Reproduce the Wine-tested preview on Linux

The local builder pins 66 Windows SDK packages and the FLTK/Armadillo source archives by SHA-256 in `packaging/windows/dependencies.lock.json`. It builds the upstream Armadillo wrapper separately, checks all source tests, collects only required DLLs and their notices, runs the relocated-package checks, and writes the preview ZIP and checksums. Missing license texts in the LZ4 and Theora packages are supplied from their pinned upstream releases and verified by hash.

```sh
docker build -t gpview-windows-builder packaging/windows
mkdir -p dist/windows
docker run --rm -v "$PWD:/src:ro" -v "$PWD/dist/windows:/out" gpview-windows-builder
```

With the tools from that Dockerfile already installed, run the same recipe directly:

```sh
python3 tools/build-windows-cross.py --work-dir /tmp/gpview-windows-build
```

Commit source changes first. `--allow-dirty` is available for development packages and records that status in the manifest. The Wine checks establish the executable's behavior in that environment; native Windows testing is a separate verification step.

## Native build

From a Windows developer terminal, with the Windows dependency prefixes available:

```powershell
cmake -S . -B build-windows -DCMAKE_PREFIX_PATH=C:/deps -DCMAKE_BUILD_TYPE=Release
cmake --build build-windows --config Release --parallel 2
ctest --test-dir build-windows -C Release --output-on-failure
```

Set `ARMADILLO_INCLUDE_DIR` and `ARMADILLO_LIBRARY` explicitly when using a separate compatible Armadillo build. For a multi-configuration generator, select Release for building, testing, and installation. Native commands above still require verification on Windows.

## Packaging

Prepare copyright and license texts for every bundled runtime dependency, including statically linked FLTK. The local packager installs the application, recursively collects DLLs, checks PE architecture, runs tests, relocates the package into a path containing spaces, clears the dependency search path, checks rendering, and creates a ZIP with a source manifest and SHA-256 checksums:

```powershell
python tools/package-windows.py --build-dir build-windows --runtime-dir C:/deps/bin --dependency-notices C:/deps/licenses
```

Repeat `--runtime-dir` for separate SDKs. Native packaging uses the PE inspection tools in the developer terminal. A cross build supplies `--objdump` and `--runner`; its output is explicitly labeled `preview` and records `native_windows_verified: false`.

To verify the downloaded ZIP on a Windows computer with Python installed:

```powershell
python tools/verify-windows-package.py dist/windows/GPView-1.2.1-windows-x86_64-preview.zip --output-dir windows-verification
```

End users only need to extract the package and launch `bin/gpview.exe`. Python is used for verification, not for running the application. A working OpenGL 3.2 or newer graphics driver is required. Run the native check before advertising Windows as a verified release platform.

The 1.2.1 interactive Wine check also opens and cancels native file dialogs, loads a cube through the GUI, verifies that it fits the view, and saves screenshots. This uses the shared document opener and preserves the numerical implementations.
