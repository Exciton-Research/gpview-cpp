/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _header_h_
#define _header_h_

// default C++
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <ios>
#include <cstddef>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <algorithm>
#include <ctype.h>
#ifdef __linux__
#include <complex>
#include <unistd.h>
#endif
// GSL is needed only by the dynamics target.
#ifdef GPVIEW_WITH_DYNAMICS
#include <gsl/gsl_blas.h>
#include <gsl/gsl_matrix.h>
#include <gsl/gsl_vector.h>
#include <gsl/gsl_linalg.h>
#include <gsl/gsl_rng.h>
#include <gsl/gsl_randist.h>
#include <gsl/gsl_errno.h>
#include <gsl/gsl_odeiv.h>
#include <gsl/gsl_odeiv2.h>
#endif
// Armadillo uses the same include path on every platform.
#include <armadillo>
// Include VTK before FLTK, whose X11 headers define conflicting macros.
// VTK classes used by the desktop application.
#ifdef GPVIEW_WITH_GUI
#include <vtkActor.h>
#include <vtkActor2D.h>
#include <vtkAtom.h>
#include <vtkAxesActor.h>
#include <vtkAxis.h>
#include <vtkAxisActor2D.h>
#include <vtkBMPReader.h>
#include <vtkBond.h>
#include <vtkCamera.h>
#include <vtkChart.h>
#include <vtkChartXY.h>
#include <vtkContextScene.h>
#include <vtkContextView.h>
#include <vtkContourFilter.h>
#include <vtkCubeAxesActor2D.h>
#include <vtkCutter.h>
#include <vtkFloatArray.h>
#include <vtkGaussianCubeReader.h>
#include <vtkGlyph3D.h>
#include <vtkImageData.h>
#include <vtkImageReader2.h>
#include <vtkImageViewer2.h>
#include <vtkIntArray.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkJPEGReader.h>
#include <vtkLODActor.h>
#include <vtkLabelPlacementMapper.h>
#include <vtkLookupTable.h>
#include <vtkMolecule.h>
#include <vtkMoleculeMapper.h>
#include <vtkOggTheoraWriter.h>
#include <vtkOrientationMarkerWidget.h>
#include <vtkOutlineFilter.h>
#include <vtkPDBReader.h>
#include <vtkPNGReader.h>
#include <vtkPNGWriter.h>
#include <vtkPNMReader.h>
#include <vtkPlane.h>
#include <vtkPlot.h>
#include <vtkPlotPoints.h>
#include <vtkPointData.h>
#include <vtkPointSetToLabelHierarchy.h>
#include <vtkPointSource.h>
#include <vtkPoints.h>
#include <vtkPolyData.h>
#include <vtkPolyDataMapper.h>
#include <vtkProperty.h>
#include <vtkProperty2D.h>
#include <vtkProteinRibbonFilter.h>
#include <vtkRectilinearGrid.h>
#include <vtkRectilinearGridGeometryFilter.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkScalarBarActor.h>
#include <vtkSphereSource.h>
#include <vtkSplineFilter.h>
#include <vtkStringArray.h>
#include <vtkTIFFReader.h>
#include <vtkTable.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkTubeFilter.h>
#include <vtkWindowToImageFilter.h>
#include <vtkXYZMolReader.h>
#endif

// FLTK lib
#ifdef GPVIEW_WITH_GUI
#include <FL/Fl.H>
#include <FL/fl_ask.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Color_Chooser.H>
#include <FL/Fl_Counter.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_File_Browser.H>
#include <FL/Fl_File_Chooser.H>
#include <FL/Fl_Image.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Menu_Item.H>
#include <FL/Fl_Roller.H>
#include <FL/fl_show_colormap.H>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Text_Display.H>
#include <FL/Fl_Timer.H>
#include <FL/Fl_Tree.H>
#include <FL/Fl_Value_Slider.H>
#include <FL/Fl_Widget.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Wizard.H>
#include <FL/filename.H>
#include <FL/Fl_Native_File_Chooser.H>
#include <FL/Fl_Pixmap.H>
#endif
// define variable
#ifndef debug
#define debug 1
#endif

// 1 Bohr = 0.5291772086 A
#ifndef CON_AU_LEN
#define CON_AU_LEN      0.52917720859
#endif

// Physical constants shared across platforms.
// PI
#ifndef PI
#define PI              3.14159265359
#endif

// 1 au = 27.211 eV
#ifndef CON_AU2EV
#define CON_AU2EV       27.21138386
#endif

// 1 au = 2.418884326505e-2 fs
#ifndef CON_AU2FS
#define CON_AU2FS       0.02418918299
#endif

// 1 amu = 1822.888515 electron mass.
// used through out this software.
#ifndef CON_AU2MASS
#define CON_AU2MASS     1822.88851633
#endif

// Botzmann constant Hartree/kelvin
#ifndef CON_KB
#define CON_KB          0.000003166813639
#endif

// 1 proton mass = 1836.1527 electron mass
#ifndef CON_PROTON
#define CON_PROTON      1836.1527
#endif

// degree to radian (pi/180)
#ifndef CON_DEG2RAD
#define CON_DEG2RAD     0.01745329252
#endif

// hartree to cm-1
#ifndef CON_AU2CM
#define CON_AU2CM       219474.625
#endif

// hartree.sec
#ifndef CON_H_PLANK
#define CON_H_PLANK     1.5198298508e-16
#endif

// speed of light (cm/fs)
#ifndef CON_C_LIGHT
#define CON_C_LIGHT     0.0000299792458
#endif


#endif // the first ifdef
