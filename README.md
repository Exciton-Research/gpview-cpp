# GPView C++

GPView is a C++ program for wave function analysis and visualization, developed by Tian Shi and Ping Wang. The desktop application uses FLTK for its controls and VTK for molecular structures, cube isosurfaces, charts, and matrix plots.

The desktop application and optional dynamics command-line application build on Linux with current dependencies. Desktop startup and software rendering have been checked with VTK 9.5 and FLTK 1.3. See the [build guide](docs/BUILDING.md) for the verified versions and commands, and [release preparation](docs/RELEASING.md) for remaining packaging and licensing work.

## Capabilities

The application includes molecular file readers, trajectory viewing, cube arithmetic and visualization, density matrix analysis, natural and transition orbital calculations, bond orders, and image or movie export. The original numerical formulas, constants, and algorithms are preserved. Linux dynamics workflows are kept separately under `src/dynamics/`.

## Repository layout

| Path | Contents |
| --- | --- |
| `src/` | Shared numerical analysis, file readers, and common headers |
| `src/app/` | Desktop entry point |
| `src/gui/` | FLTK controls and application callbacks |
| `src/rendering/` | VTK molecular, cube, chart, contour, and movie rendering |
| `src/dynamics/` | Linux command-line entry point, dynamics workflows, and parameter tables |
| `resources/windows/` | Application icon and Windows resource definitions |
| `docs/` | User guide, build status, source map, licensing review, and release preparation |
| `tests/` | Cube regression, workflow input validation, and command-line checks |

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

The repository retains its existing [MIT license](LICENSE). Imported dynamics files also carry GPL version 3 or later notices. Preserve the file-level notices and see the [licensing inventory](docs/LICENSING.md) before choosing release terms. Licensing reconciliation remains open.
