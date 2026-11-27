# GPView source map

The source is grouped by responsibility. File names and scientific calculations are retained. Target-specific compile definitions separate the desktop application from the optional Linux dynamics program.

## Desktop application

`src/app/main.cpp` creates the FLTK controls and the VTK render window. The desktop target defines `GPVIEW_WITH_GUI` on every platform, including Linux. A FLTK timeout pumps VTK's event queue so the independent windows remain responsive. `src/gui/MainGUI.*` defines the main controls; `AllGPViewFunc.h` declares the callbacks, and the `GPV*.cpp` files implement the application workflows. `Fltk*` and `fltk*` files contain auxiliary windows and controls.

`src/rendering/DisplayMolecule.*` draws molecular structures and cube surfaces; `Display2Cube.*` handles paired cubes. `ChartPlot.*` and `ContourPlot.*` implement plots. `Image2AVI.*` contains the historical movie-export implementation, which uses the Ogg Theora writer despite its name.

## Shared numerical code and readers

The source files directly under `src/` contain the shared calculations and readers:

| Files | Responsibility |
| --- | --- |
| `ReadG09fchk.*`, `ReadG09wfx.*`, `ReadG09rwf.*`, `ReadG09log.*` | Gaussian data and associated analyses |
| `ReadG09Cube.*`, `WriteG09Cube.*` | Cube file reading, writing, and scalar operations |
| `ReadMDxyz.*`, `Readgjf.*`, `ReadGAMESS*`, `ReadMOPAC*`, `ReadMOPRO*`, `ReadNWCheminp.*`, `ReadQcheminp.*`, `ReadMolden.*` | Other molecular formats and trajectories; some readers are stubs |
| `AnaDensityMatrix.*` | Density and transition matrix analysis |
| `GenFunc.*` | Shared utilities and numerical helpers |
| `header.h` | Common system, Armadillo, GSL, FLTK, and VTK includes and constants |

These paths are retained for the sibling Python project's C++ reference driver. `header.h` imports GUI dependencies only when `GPVIEW_WITH_GUI` is defined, and GSL only when `GPVIEW_WITH_DYNAMICS` is defined. A headless reference driver can include the numerical headers without either definition. Several numerical readers still contain conditional GUI error reporting.

## Linux dynamics workflows

`src/dynamics/mainQD.cpp` is a separate Linux command-line entry point. The dynamics target defines `GPVIEW_WITH_DYNAMICS` and links GSL. `1000.cpp` dispatches numbered workflows; `WorkflowParameters.h` validates explicit inputs before calling the calculation routines. The other numbered files and named helpers implement dynamics and Gaussian job processing. These files retain their own GPL notices. See [dynamics inputs](DYNAMICS.md) for the command-line interface.

`src/dynamics/ping/` contains the historical machine presets and basis-function parameter tables. `GPVIEW_DYNAMICS_DATA_DIR` can select a directory containing `ping/`. Otherwise the program checks its configured installation data directory, then uses the directory containing `hmpath.cpp` for a source-tree build.

## Build and resources

The root `CMakeLists.txt` defines the build options and delegates to `src/CMakeLists.txt`. `src/Sources.cmake` explicitly lists shared, desktop, and dynamics sources so one target cannot accidentally collect the other entry point. Shared files compile separately for each target's dependency and error-reporting requirements.

The desktop target uses VTK 9 modules and `vtk_module_autoinit`, plus base FLTK widgets. `resources/windows/` contains the icon and resource definitions, which are compiled into the desktop target on Windows. Old generated Visual Studio projects and machine-specific CMake output are excluded from Git.
