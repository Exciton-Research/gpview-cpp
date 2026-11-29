# GPView C++

GPView is a C++ program for wave function analysis and visualization, developed by Tian Shi and Ping Wang. The desktop application uses FLTK for its controls and VTK for molecular structures, cube isosurfaces, charts, and matrix plots.

![GPView C++ Linux desktop showing the FLTK molecule controls beside the VTK water molecule view](docs/ui/desktop.png)

The C++ desktop uses separate control and rendering windows, shown side by side here. See the [illustrated user guide](docs/USER_GUIDE.md) for molecule and cube workflows. Screenshots show the running Linux 1.2.1 release; click an image to view it at full size.

Linux x86-64 packaging produces a portable AppImage and an extractable archive with VTK, FLTK, and numerical runtime libraries included. The packages have been checked in clean Ubuntu 22.04 and 24.04 environments without those libraries installed. They require glibc 2.35 or newer, an X11 or XWayland desktop, and OpenGL 3.2 or newer drivers. See [installation](docs/INSTALLING.md) and [building releases](docs/RELEASING.md).

Download the compiled Linux [AppImage](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/GPView-1.2.1-linux-x86_64.AppImage) or [portable archive](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/GPView-1.2.1-linux-x86_64.tar.gz). The matching [checksums](dist/SHA256SUMS) and [build manifest](dist/GPView-1.2.1-linux-x86_64.build-info.json) are committed alongside them.

The compiled Windows x86-64 [preview ZIP](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/windows/GPView-1.2.1-windows-x86_64-preview.zip) includes its runtime DLLs. Five source tests and thirteen downloaded-package checks pass under Wine; native Windows verification remains pending. See [Windows build and packaging](docs/WINDOWS.md).

Unsigned macOS development DMGs are available for [Apple Silicon](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/macos/GPView-1.2.1-macos-arm64-unsigned.dmg) and [Intel](https://github.com/Exciton-Research/gpview-cpp/raw/refs/heads/main/dist/macos/GPView-1.2.1-macos-x86_64-unsigned.dmg). Both pass six source tests and seven installed-package checks on native macOS runners, including molecule/cube rendering after relocation. They are not Developer ID signed or notarized. See [macOS installation](docs/INSTALLING.md#macos-development-builds) for checksums and verification reports. The optional Linux dynamics program remains a separate source-build target.

## Capabilities

The application includes molecular file readers, trajectory viewing, cube arithmetic and visualization, density matrix analysis, natural and transition orbital calculations, bond orders, and image or movie export. The original numerical formulas, constants, and algorithms are preserved. Linux dynamics workflows are kept separately under `src/dynamics/`.

![GPView C++ cube tab beside the VTK view of signed synthetic isosurfaces and grid bounds](docs/ui/cube.png)

The bundled `synthetic-orbital.cube` demonstrates signed surfaces and grid bounds. It is an artificial display example, not an electronic-structure calculation. Both screenshots use the inputs in [`examples/`](examples/README.md).

## Repository layout

| Path | Contents |
| --- | --- |
| `src/` | Shared numerical analysis, file readers, and common headers |
| `src/app/` | Desktop entry point |
| `src/gui/` | FLTK controls and application callbacks |
| `src/rendering/` | VTK molecular, cube, chart, contour, and movie rendering |
| `src/dynamics/` | Linux command-line entry point, dynamics workflows, and parameter tables |
| `resources/windows/` | Application icon and Windows resource definitions |
| `docs/` | User guide, build status, source map, licensing information, and release preparation |
| `tests/` | Cube regression, workflow input validation, command-line and movie checks |
| `packaging/` | Desktop integration, icons, Linux builder, and macOS bundle definitions |
| `tools/` | Local release packaging and installed-package verification |
| `examples/` | Synthetic molecule and cube examples for trying the viewer |

Generated build output, superseded installation documents, and historical screenshots containing obsolete contacts are excluded from Git. Builds should use a separate `build/` directory.

## Development

Start with the [source map](docs/ARCHITECTURE.md), [build guide](docs/BUILDING.md), and [contribution guide](CONTRIBUTING.md). The default CMake target builds the desktop application; enable `GPVIEW_BUILD_DYNAMICS` for the Linux command-line workflows. VTK, FLTK, Armadillo, and GSL are discovered through CMake rather than hard-coded library paths.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
./build/src/gpview
```

## Citation

Tian Shi and Ping Wang, “GPView: a program for wave function analysis and visualization,” *Journal of Molecular Graphics and Modelling* **70** (2016), 305–314. DOI: [10.1016/j.jmgm.2016.10.015](https://doi.org/10.1016/j.jmgm.2016.10.015).

Machine-readable citation metadata is available in [CITATION.cff](CITATION.cff). The [user guide](docs/USER_GUIDE.md) introduces the scientific workflows in the source.

## Licensing

GPView C++ is licensed under the [Apache License, Version 2.0](LICENSE) (`Apache-2.0`). Author credits are preserved in the source and [NOTICE](NOTICE). External libraries retain their own licenses; see [licensing information](docs/LICENSING.md).
