# Building GPView

The desktop and optional dynamics programs build as separate CMake targets. Linux builds, automated checks, and desktop startup with software rendering have been verified. Native Apple Silicon and Intel macOS builds pass source and packaged-app checks, including rendering. Windows cross builds pass Wine checks; native Windows verification remains pending. See [installation](INSTALLING.md) for compiled packages.

## Verified Linux toolchain

| Component | Portable Linux build | Development build |
| --- | --- | --- |
| Operating system | Ubuntu 22.04 | Ubuntu 26.04 |
| GCC | 11.4.0 | 15.2.0 |
| CMake | 3.22.1 | 4.4.5 |
| VTK | 9.1.0 | 9.5.2 |
| FLTK | 1.3.8 | 1.3.11 |
| Armadillo | 10.8.2 | 15.2.1 |
| GSL (dynamics only) | 2.7.1 | 2.8 |

CMake 3.16 or later and C++17 are required. The desktop target requests VTK 9 or later, including chemistry, rendering, chart, and Ogg Theora modules. Exact support for other dependency versions is subject to their build and runtime checks.

## Desktop application

On Ubuntu, install the development packages:

```sh
sudo apt-get update
sudo apt-get install --no-install-recommends -y build-essential cmake libvtk9-dev libfltk1.3-dev libarmadillo-dev
```

From the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
./build/src/gpview
```

The desktop program opens the FLTK controls and a separate VTK rendering window. `gpview FILE` or `gpview --open FILE` opens an input at startup; `--screenshot image.png` captures it and exits. It requires a graphical display and a working OpenGL driver. `./build/src/gpview --help` prints usage without opening a window.

For dependencies installed outside standard locations, pass `-DCMAKE_PREFIX_PATH=/path/to/dependency/prefix` or the appropriate package directory, such as `-DVTK_DIR=/path/to/vtk/cmake/package`, at configure time. Use a fresh build directory instead of the old generated project files.

## Optional Linux dynamics program

The dynamics target needs Armadillo and GSL. It can be built without VTK or FLTK:

```sh
sudo apt-get install --no-install-recommends -y build-essential cmake libarmadillo-dev libgsl-dev
cmake -S . -B build-dynamics -DCMAKE_BUILD_TYPE=Release -DGPVIEW_BUILD_DESKTOP=OFF -DGPVIEW_BUILD_DYNAMICS=ON
cmake --build build-dynamics --parallel 2
ctest --test-dir build-dynamics --output-on-failure
./build-dynamics/src/gpview-dynamics --help
```

To build both programs, enable `GPVIEW_BUILD_DYNAMICS` and leave `GPVIEW_BUILD_DESKTOP` enabled. See [dynamics inputs](DYNAMICS.md) before running a calculation.

## Build options

| Option | Default | Effect |
| --- | --- | --- |
| `GPVIEW_BUILD_DESKTOP` | `ON` | Build `gpview` with FLTK and VTK |
| `GPVIEW_BUILD_DYNAMICS` | `OFF` | Build `gpview-dynamics` with GSL on Linux |
| `BUILD_TESTING` | `ON` | Build and register automated checks |
| `CMAKE_INSTALL_PREFIX` | CMake default | Configure the executable and runtime-data installation prefix |

Set the installation prefix before building if an installed dynamics program will use its bundled data tables:

```sh
cmake -S . -B build -DGPVIEW_BUILD_DYNAMICS=ON -DCMAKE_INSTALL_PREFIX=/desired/prefix
cmake --build build --parallel 2
cmake --install build
```

Executables install under `bin/`, and dynamics tables under `share/gpview/dynamics/ping/`. `GPVIEW_DYNAMICS_DATA_DIR` overrides the directory containing `ping/`; otherwise the program checks its configured installation directory and falls back to the source tree.

## Verification

The combined build registers nine CTest checks: macOS bundle metadata parsing, BLAS/LAPACK dependency regression, scalar cube regression, desktop usage and version, PNG/JPEG movie export, workflow parameter validation, dynamics usage, and invalid dynamics invocation. The metadata check uses CMake's bundle parser on the generated app plist and runs on every build platform. The cube check exercises scaling, squaring, addition, subtraction, geometry, and grid orientation using fixed synthetic values. The numerical calculation implementations are preserved.

The desktop smoke command initializes the controls, renders a synthetic water molecule, pumps both event queues, optionally writes a PNG, and exits:

```sh
./build/src/gpview --smoke-test /tmp/gpview-render.png
```

For a machine without a graphical session, install `xvfb` and `xauth`, then run:

```sh
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 ./build/src/gpview --smoke-test /tmp/gpview-render.png
```

The build restoration includes the VTK 9 module migration, replacement of removed rendering APIs, Linux GUI enablement, and explicit target dependencies. The checks do not cover every scientific input format, GUI action, trajectory workflow, or movie format. Movie checks cover PNG/JPEG frame encoding to Ogg Theora and rejection of empty frame lists. Existing numerical compiler warnings are retained rather than changing calculation behavior.

## Native macOS source build

Install Xcode Command Line Tools and native Homebrew dependencies on the target architecture:

```sh
xcode-select --install
brew install cmake vtk fltk armadillo
cmake -S . -B build-macos -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$(brew --prefix)"
cmake --build build-macos --parallel 2
ctest --test-dir build-macos --output-on-failure
open build-macos/src/GPView.app
```

This developer bundle uses Homebrew libraries. Use the [macOS release script](RELEASING.md#macos) to collect runtime dependencies into a distributable bundle. Build separately for Apple Silicon and Intel, with matching dependency architectures. A native Mac and a graphical login session are needed for verification.

## Windows

The Windows x86-64 cross build and Wine runtime checks are documented in [Windows build and packaging](WINDOWS.md). Native Windows verification remains pending.
