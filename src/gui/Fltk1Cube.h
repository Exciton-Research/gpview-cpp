/******************************************************************************
<GPView>
Copyright(C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _Fltk1Cube_h_
#define _Fltk1Cube_h_

#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Relate with display a pair of cube files.
******************************************************************************/
class fltk1Cube {
public:
	fltk1Cube();
	~fltk1Cube();
	void widget_reset(int bounding_box, int NO_contour_lines, double opacity,
		double iso_low, double iso_high, double sca_low, double sca_high,
		int bscale, int hbscale, int rep);
	void enable_on_tab();
	void enable_off_tab();
private:
	Fl_Double_Window* mywin;
	Fl_Menu_Bar* mymenu = new Fl_Menu_Bar(0, 0, 400, 25, 0);
	/*contour plots*/
	Fl_Button* but_openA = new Fl_Button(30, 45, 160, 25, "Open Cube File A");
	Fl_Button* but_openB = new Fl_Button(210, 45, 160, 25, "Open Cube File B");
	Fl_Tabs* tab_AB = new Fl_Tabs(10, 80, 380, 510, 0);
	Fl_Group* group_AB = new Fl_Group(10, 110, 380, 480, "Parameters");
	// in group_AB
	Fl_Check_Button* but_bounding_box = new Fl_Check_Button(20, 120, 80, 25, "Bounding Box");
	Fl_Choice* choice_setrep = new Fl_Choice(205, 120, 175, 25, 0);
	Fl_Value_Slider* slider_contour_lines = new Fl_Value_Slider(20, 155, 175, 25, 0);
	Fl_Value_Slider* slider_opacity = new Fl_Value_Slider(205, 155, 175, 25, 0);
	Fl_Value_Slider* slider_contour_low = new Fl_Value_Slider(20, 210, 175, 25, 0);
	Fl_Value_Input* input_contour_low = new Fl_Value_Input(205, 210, 175, 25, 0);
	Fl_Value_Slider* slider_contour_high = new Fl_Value_Slider(20, 265, 175, 25, 0);
	Fl_Value_Input* input_contour_high = new Fl_Value_Input(205, 265, 175, 25, 0);
	Fl_Value_Slider* slider_scalar_low = new Fl_Value_Slider(20, 320, 175, 25, 0);
	Fl_Value_Input* input_scalar_low = new Fl_Value_Input(205, 320, 175, 25, 0);
	Fl_Value_Slider* slider_scalar_high = new Fl_Value_Slider(20, 375, 175, 25, 0);
	Fl_Value_Input* input_scalar_high = new Fl_Value_Input(205, 375, 175, 25, 0);
	Fl_Value_Slider* slider_bscale = new Fl_Value_Slider(20, 430, 175, 25, 0);
	Fl_Value_Slider* slider_hbscale = new Fl_Value_Slider(205, 430, 175, 25, 0);
	Fl_Button* but_save_par = new Fl_Button(20, 500, 175, 25, 0);
	Fl_Button* but_load_par = new Fl_Button(20, 530, 175, 25, 0);
	Fl_Button* but_save_screen_shot = new Fl_Button(205, 500, 175, 55, 0);
};

#endif
#endif