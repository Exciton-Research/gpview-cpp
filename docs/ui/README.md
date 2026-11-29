# C++ desktop screenshots

These PNGs were captured from the unmodified GPView **1.2.1 Linux x86_64 release**, using its bundled runtime libraries and software Mesa on an isolated X11 display. The FLTK controls and VTK rendering window were moved side by side before capturing the screen. The molecule view was zoomed using normal mouse-wheel events. The pixels are application captures, without compositing or painted interface elements.

| Screenshot | Input | What it shows |
| --- | --- | --- |
| [desktop.png](desktop.png) | [`examples/water.xyz`](../../examples/water.xyz) | XYZ input, FLTK controls and the water ball-and-stick view |
| [cube.png](cube.png) | [`examples/synthetic-orbital.cube`](../../examples/synthetic-orbital.cube) | CUBE input, opposite-sign surfaces, axes and grid bounds |

Both inputs are synthetic interface examples. They are not independent quantum-chemistry reference calculations. The images show Linux; they do not establish native Windows or macOS execution.

From the repository root in an ordinary desktop session:

```sh
gpview --open examples/water.xyz
gpview --open examples/synthetic-orbital.cube
```

Move the control window beside the rendering window and capture both with the operating system's screenshot tool. To export just the rendered view, use **File → Save Single Screenshot**, or run:

```sh
gpview --open examples/water.xyz --screenshot water-view.png
gpview --open examples/synthetic-orbital.cube --screenshot cube-view.png
```

The command-line screenshot action exits after saving the VTK view; it does not capture the FLTK controls.
