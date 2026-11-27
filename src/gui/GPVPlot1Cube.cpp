/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "header.h"
#include "GenFunc.h"
#include "DisplayMolecule.h"
#include "MainGUI.h"
#include "ReadG09Cube.h"
#include "AllGPViewFunc.h"

using namespace std;
// fltk
extern fltkgui* myfltkgui;
// vtk
extern vtkRenderWindow* gpvrenwin;
extern DisplayMolecule* mydisplay;
// parameters

/*****************************************************************************
callback: load the fltk window
******************************************************************************/
void cube1_load_win_cb(Fl_Widget*, void*)
{

}
/*****************************************************************************
callback: close the fltk window
******************************************************************************/
void cube1_close_win_cb(Fl_Widget*, void*)
{

}

#endif