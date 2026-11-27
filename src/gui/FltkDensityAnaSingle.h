/******************************************************************************
<GPView>
Copyright(C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _FltkDensityAnaSingle_h_
#define _FltkDensityAnaSingle_h_

#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;

/*****************************************************************************
Relate with Density Analysis
******************************************************************************/
class fltkDensityAnalysisSingle {
public:
	fltkDensityAnalysisSingle();
	~fltkDensityAnalysisSingle();
	void win_reset(int);
	void ShowScaleFactor();
	void HideScaleFactor();
private:
	Fl_Double_Window* mywin;

	Fl_Box* box1 = new Fl_Box(15, 25, 50, 25, "Step 1: ");
	Fl_Button* but_open = new Fl_Button(80, 25, 170, 25, "Choose a cube File");
	Fl_Box* box2 = new Fl_Box(15, 65, 50, 25, "Step 2: ");
	Fl_Choice* choice_option = new Fl_Choice(80, 65, 150, 25, 0);
	Fl_Box* box3 = new Fl_Box(15, 105, 50, 25, "Step 3: ");
	Fl_Button* but_save = new Fl_Button(80, 105, 170, 25, "Generate new cube File");
	Fl_Value_Input* input1 = new Fl_Value_Input(300, 65, 50, 25, "Factor");
};

#endif
#endif