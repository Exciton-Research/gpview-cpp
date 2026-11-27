GPView for Windows x86-64

Extract the entire ZIP into a folder, then open bin\gpview.exe.
Keep the DLLs beside gpview.exe. No VTK, FLTK, Armadillo or development
installation is needed. A working OpenGL 3.2 or newer graphics driver is required.

Open examples\water.xyz or examples\synthetic-orbital.cube with File > Open a File.
Save a PNG with File > Save Single Screenshot. Graphics > Images to Movie
encodes equally sized image frames to an Ogg Theora .ogv movie.

Command-line examples (from the extracted folder):
  bin\gpview.exe --help
  bin\gpview.exe --version
  bin\gpview.exe examples\water.xyz

A package labeled 'preview' has been checked under Wine on Linux and still
requires native Windows testing. BUILD-INFO.json records the source revision,
validation environment, dependency versions and hashes. See licenses\ for
project and dependency terms. GPView uses Apache-2.0; dependencies keep their
own licenses. Numerical calculation implementations are preserved.
