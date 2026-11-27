/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _fltkrwfextraction_h_
#define _fltkrwfextraction_h_

#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Relate with Density Analysis
******************************************************************************/
class fltkrwfextraction {
public:
	fltkrwfextraction();
	~fltkrwfextraction();
private:
	Fl_Double_Window* mywin;

	Fl_Box* box1 = new Fl_Box(15, 25, 50, 25, "Step 1: ");
	Fl_Button* but_open_log = new Fl_Button(80, 25, 170, 25, "Load G09 log file");
	Fl_Box* box2 = new Fl_Box(15, 65, 50, 25, "Step 2: ");
	Fl_Choice* choice_option = new Fl_Choice(80, 65, 150, 25, 0);
	Fl_Box* box3 = new Fl_Box(15, 105, 50, 25, "Step 3: ");
	Fl_Button* but_open_rwf_dump = new Fl_Button(80, 105, 170, 25, "Load rwf dumped file");
	Fl_Box* box4 = new Fl_Box(15, 145, 50, 25, "Step 4: ");
	Fl_Button* but_out_dir = new Fl_Button(80, 145, 170, 25, "Directory (optional)");
	Fl_Box* box5 = new Fl_Box(15, 185, 50, 25, "Step 5: ");
	Fl_Button* but_begin = new Fl_Button(80, 185, 170, 25, "Begin");
};

#endif
#endif