/******************************************************************************
<GPView>
Copyright(C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _FltkDensityAnaDouble_h_
#define _FltkDensityAnaDouble_h_

#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Relate with Density Analysis
Two cube file are read.
******************************************************************************/
class fltkDensityAnalysisDouble {
public:
	fltkDensityAnalysisDouble();
	~fltkDensityAnalysisDouble();
	void win_reset(int);
private:
	Fl_Double_Window* mywin;

	Fl_Box* box1 = new Fl_Box(15, 25, 50, 25, "Step 1: ");
	Fl_Button* but_open1 = new Fl_Button(80, 25, 100, 25, "Load Cube 1");
	Fl_Button* but_open2 = new Fl_Button(185, 25, 100, 25, "Load Cube 2");
	Fl_Box* box2 = new Fl_Box(15, 65, 50, 25, "Step 2: ");
	Fl_Choice* choice_option = new Fl_Choice(80, 65, 205, 25, 0);
	Fl_Box* box3 = new Fl_Box(15, 105, 50, 25, "Step 3: ");
	Fl_Button* but_save = new Fl_Button(80, 105, 205, 25, "Generate new cube File");
};

#endif
#endif