/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _fltkfchkinterface_h_
#define _fltkfchkinterface_h_

#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
relate with the interface with fchk.
******************************************************************************/
class interfacefchk {
public:
	interfacefchk();
	~interfacefchk();
private:
	Fl_Double_Window* mywin;

	Fl_Box* box1 = new Fl_Box(15, 25, 50, 25, "Step 1: ");
	Fl_Box* box2 = new Fl_Box(15, 65, 50, 25, "Step 2: ");
	Fl_Box* box3 = new Fl_Box(15, 105, 50, 25, "Step 3: ");
	Fl_Box* box4 = new Fl_Box(15, 145, 50, 25, "Step 4: ");
	Fl_Box* box5 = new Fl_Box(15, 185, 50, 25, "Step 5: ");
	Fl_Box* box6 = new Fl_Box(15, 225, 50, 25, "Step 6: ");
	Fl_Box* box7 = new Fl_Box(15, 265, 50, 25, "Step 7: ");
	Fl_Button* but_open_fchk = new Fl_Button(80, 25, 220, 25, "Load G09 fchk file");
	Fl_Choice* choice_method_option = new Fl_Choice(305, 25, 100, 25, 0);
	Fl_Button* but_open_log = new Fl_Button(80, 65, 220, 25, "Load G09 log file (optional)");
	Fl_Button* but_load_coemt = new Fl_Button(80, 105, 220, 25, "LinearTransMatrix (optional)");
	Fl_Button* but_load_eigen = new Fl_Button(80, 145, 220, 25, "EigenValues (optional)");
	Fl_Button* but_out_dir = new Fl_Button(80, 185, 220, 25, "Directory (optional)");
	Fl_Choice* choice_option = new Fl_Choice(80, 225, 220, 25, 0);
	Fl_Button* but_go = new Fl_Button(80, 265, 220, 25, "Begin");
};

#endif
#endif