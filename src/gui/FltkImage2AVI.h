/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _fltkimage2avi_h_
#define _fltkimage2avi_h_

#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Relate with Density Analysis
******************************************************************************/
class fltkimage2avi {
public:
	fltkimage2avi();
	~fltkimage2avi();
	void reset_para(int, int);
private:
	Fl_Double_Window* mywin;

	Fl_Box* box1 = new Fl_Box(15, 25, 50, 25, "Step 1: ");
	Fl_Box* box2 = new Fl_Box(15, 65, 50, 25, "Step 2: ");
	Fl_Box* box3 = new Fl_Box(15, 105, 50, 25, "Step 3: ");
	Fl_Box* box4 = new Fl_Box(15, 145, 50, 25, "Step 4: ");
	Fl_Button* but_open_image = new Fl_Button(80, 25, 220, 25, "Load Images");
	Fl_Value_Input* input_framerate = new Fl_Value_Input(80, 65, 220, 25, "F/s");
	Fl_Choice* choice_quality = new Fl_Choice(80, 105, 220, 25, "Quality");
	Fl_Button* but_save_avi = new Fl_Button(80, 145, 220, 25, "Image -> AVI");
};

#endif
#endif