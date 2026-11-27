GPView for Linux x86-64

This package includes GPView and its application libraries. No VTK, FLTK,
Armadillo, compiler, or Python installation is needed to run GPView.
A Linux desktop with X11 or XWayland, glibc 2.35 or newer, and OpenGL 3.2 or newer is required.

Portable archive:
  Extract the archive and launch ./GPView from this directory.
  Open a molecular file with ./GPView examples/water.xyz or File > Open a File.

AppImage:
  chmod +x GPView-*.AppImage
  ./GPView-1.2.0-linux-x86_64.AppImage
  If FUSE is unavailable, add --appimage-extract-and-run before application arguments.

Command-line options:
  ./GPView --help
  ./GPView --version
  ./GPView molecule.xyz
  ./GPView --open molecule.xyz --screenshot molecule.png

The scientific implementations are retained. Project terms are Apache-2.0;
external libraries keep their own terms. See usr/share/licenses/ and BUILD-INFO.json.
