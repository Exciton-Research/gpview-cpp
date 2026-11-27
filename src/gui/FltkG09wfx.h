/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _fltkg09wfx_h_
#define _fltkg09wfx_h_

#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
relate with the interface with fchk.
******************************************************************************/
class interfacewfx {
public:
	interfacewfx();
	~interfacewfx();
	void set_choice_orbital(int range);
private:
	Fl_Double_Window* mywin;

	Fl_Box* box1 = new Fl_Box(15, 25, 50, 25, "Step 1: ");
	Fl_Box* box2 = new Fl_Box(15, 65, 50, 25, "Step 2: ");
	Fl_Box* box3 = new Fl_Box(15, 105, 50, 25, "Step 3: ");
	Fl_Box* box4 = new Fl_Box(15, 145, 50, 25, "Step 4: ");
	Fl_Box* box5 = new Fl_Box(15, 185, 50, 25, "Step 5: ");
	Fl_Button* but_open_wfx = new Fl_Button(80, 25, 220, 25, "Load wfx file");
	Fl_Choice* choice_method = new Fl_Choice(305, 25, 75, 25, 0);
	Fl_Button* but_out_dir = new Fl_Button(80, 65, 220, 25, "Directory (optional)");
	Fl_Choice* choice_option = new Fl_Choice(80, 105, 220, 25, 0);
	Fl_Choice* choice_orbital = new Fl_Choice(305, 105, 75, 25, 0);
	Fl_Choice* choice_density = new Fl_Choice(385, 105, 75, 25, 0);
	Fl_Choice* choice_qaulity = new Fl_Choice(80, 145, 220, 25, 0);
	Fl_Button* but_go = new Fl_Button(80, 185, 220, 25, "Begin");
};

#endif
#endif