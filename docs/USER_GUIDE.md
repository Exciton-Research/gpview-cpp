# GPView scientific workflows

GPView combines molecular visualization with wave function and density analysis. This guide introduces the workflows in the original source. See the [build guide](BUILDING.md) for the restored Linux build and the scope of its runtime checks.

The screenshots show the running **GPView C++ 1.2.1 Linux release**, captured with software OpenGL. FLTK controls and the VTK rendering view are separate application windows; they have been placed side by side so both are visible. Click an image for the original resolution. Window decorations and widget appearance vary by operating system. [Screenshot inputs and capture details](ui/README.md) describe how to reproduce these views.

## Molecular structures and trajectories

The desktop application's **File → Open a File** action selects an input and dispatches to a reader based on the file extension. The source includes readers for Gaussian input, log, formatted checkpoint, wave function, and cube files; XYZ trajectories; PDB structures; and several quantum chemistry input formats. Some additional reader files are placeholders, so their presence alone does not establish format support.

The molecule controls provide representations, atom labels, background color, and screenshots. Gaussian log input can expose optimization geometries, SCF energies, and Mulliken charges. XYZ trajectories provide frame selection and animation. Validate atom ordering and units when comparing results with other tools.

![FLTK controls with the XYZ tab selected and a VTK ball-and-stick view of water](ui/desktop.png)

Open [`examples/water.xyz`](../examples/water.xyz) with **File → Open a File** or run `gpview --open examples/water.xyz`. The **XYZ** tab is selected for this input. Drag in the rendering window to rotate and scroll to zoom. The example is a synthetic geometry in angstroms, intended for trying the interface.

## Cube visualization and arithmetic

The **Graphics** menu exposes single and paired cube views, signed isosurfaces, contour and opacity settings, and bounds. Paired cubes support comparisons such as two orbitals or hole and particle fields.

The **Analysis → Cube Analysis** actions operate on scalar fields, including sums, differences, scaling, and squaring. Before combining fields, check that their grids, origins, axis vectors, and units match. The automated cube check covers these operations on a synthetic field with an offset origin and a skewed grid.

![CUBE tab beside positive and negative synthetic cube isosurfaces with a bounding box in VTK](ui/cube.png)

Open [`examples/synthetic-orbital.cube`](../examples/synthetic-orbital.cube) to reproduce this view. The **CUBE** tab identifies the loaded input; the two lobes are opposite signs of an artificial scalar field, not calculated molecular orbitals. The bounds outline the sampled volume. Use the **Graphics** cube views to adjust isovalues, opacity and contours or compare two cubes.

The primary implementations are `src/rendering/DisplayMolecule.cpp`, `Display2Cube.cpp`, `src/ReadG09Cube.cpp`, `WriteG09Cube.cpp`, and the cube callbacks in `src/gui/`.

## Wave function and density analysis

The **Analysis** menu includes interfaces to Gaussian formatted checkpoint and wave function files, extraction of dumped read-write file data, and density matrix analysis. The shared readers and numerical code contain routines for natural orbitals, natural transition orbitals, density differences, hole and particle fields, bond orders, and related density properties.

The numerical implementations and their existing conventions are preserved. Support varies by input format and wave function type. For a newly supported dependency or platform, compare established reference systems using the same orbital indexing, basis ordering, normalization, spin conventions, and output units.

## Plots and export

The **Graphics** menu includes density of states and oscillator-strength spectra, transition matrix contours and color maps, and views of nonadiabatic dynamics results. The rendering code is in `src/rendering/ChartPlot.*` and `ContourPlot.*`.

Save screenshots with **File → Save Single Screenshot**. **Graphics → Images to Movie** encodes equally sized image frames to an Ogg Theora `.ogv` movie. PNG and JPEG encoding are checked by the local regression test. The reader also accepts BMP, TIFF, and PNM; those formats and external player compatibility have not been verified. The bundled `examples/` files demonstrate molecule and signed cube viewing.

## Linux dynamics workflows

The Linux command-line program is separate from the desktop viewer. Its entry point is `src/dynamics/mainQD.cpp`, with numbered workflows dispatched by `1000.cpp`. See [dynamics inputs](DYNAMICS.md) for required keys. It uses GSL and historical Gaussian job-processing helpers. External dependencies retain their own licenses; see [licensing](LICENSING.md).

The bundled `ping/` tables contain historical machine presets and user-specified basis-function counts. Review them for the actual calculation environment. The `GPVIEW_DYNAMICS_DATA_DIR` environment variable selects a directory containing `ping/` when an alternate table set is needed.
