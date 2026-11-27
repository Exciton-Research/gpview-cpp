/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _fltkanatransitiondm_h_
#define _fltkanatransitiondm_h_

#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Relate with Density Analysis
******************************************************************************/
class fltkanatransitiondm {
public:
	fltkanatransitiondm();
	~fltkanatransitiondm();
private:
	Fl_Double_Window* mywin;

	Fl_Box* box1 = new Fl_Box(15, 25, 50, 25, "Step 1: ");
	Fl_Box* box2 = new Fl_Box(15, 65, 50, 25, "Step 2: ");
	Fl_Box* box3 = new Fl_Box(15, 105, 50, 25, "Step 3: ");
	Fl_Box* box4 = new Fl_Box(15, 145, 50, 25, "Step 4: ");
	Fl_Box* box5 = new Fl_Box(15, 185, 50, 25, "Step 5: ");
	Fl_Box* box6 = new Fl_Box(15, 225, 50, 25, "Step 6: ");
	Fl_Button* but_open_overlap = new Fl_Button(80, 25, 220, 25, "Load Overlap Matrix (Optional)");
	Fl_Button* but_open_fchk = new Fl_Button(80, 65, 220, 25, "Load G09 fchk file");
	Fl_Button* but_open_tdm = new Fl_Button(80, 105, 220, 25, "Load Transition Density Matrix");
	Fl_Button* but_out_dir = new Fl_Button(80, 145, 220, 25, "Directory (optional)");
	Fl_Choice* choice_option = new Fl_Choice(80, 185, 220, 25, 0);
	Fl_Button* but_start = new Fl_Button(80, 225, 220, 25, "Begin");
};

#endif
#endif