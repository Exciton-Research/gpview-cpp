/******************************************************************************
<GPView>
Copyright(C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _FltkPlotTransitionDM_h_
#define _FltkPlotTransitionDM_h_

#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Relate with Density Analysis
Reduced Density Gradient
******************************************************************************/
class fltkPlotTransitionDM {
public:
	fltkPlotTransitionDM();
	~fltkPlotTransitionDM();
	void win_open_reset(int contour_map_switch, int num_contour_lines, int colorbar_status,
		int axes_status, int boundbox_status, int labelxy_status, double label_factor, double font_factor, int cbar_font, char* xlabel, char* ylabel);
	void win_openmulti_reset(int contour_map_switch, int num_contour_lines, int colorbar_status,
		int axes_status, int boundbox_status, int labelxy_status, double label_factor, double font_factor, int cbar_font, char* xlabel, char* ylabel);
	void win_savemulti_begin_reset();
	void win_savemulti_end_reset();
private:
	Fl_Double_Window* mywin;
	Fl_Menu_Bar* mymenubar = new Fl_Menu_Bar(0, 0, 600, 25);
	/*contour plots*/
	Fl_Button* but_open = new Fl_Button(415, 35, 170, 25, "Open a File");
	Fl_Button* but_save_screen = new Fl_Button(415, 65, 170, 25, "Save Single ScreenShot");
	Fl_Button* but_open_multi = new Fl_Button(415, 95, 170, 25, "Load Multiple Files");
	Fl_Button* but_save_screenshots = new Fl_Button(415, 125, 170, 25, "Save All Screenshots");
	Fl_Button* but_backgroud_color = new Fl_Button(415, 270, 170, 25, "Backgroud Color");
	Fl_Choice* choice_contour_map = new Fl_Choice(20, 35, 150, 25, 0);
	Fl_Value_Slider* slider_lines = new Fl_Value_Slider(200, 35, 180, 25, 0);
	Fl_Check_Button* check_but_colorbar = new Fl_Check_Button(20, 80, 50, 25, "Color Bar");
	Fl_Check_Button* check_but_outline = new Fl_Check_Button(200, 80, 50, 25, "Frame");
	Fl_Check_Button* check_but_axes = new Fl_Check_Button(20, 110, 50, 25, "Axes");
	Fl_Check_Button* check_but_switchxy = new Fl_Check_Button(200, 110, 50, 25, "Switch XY Label");
	Fl_Input* input_xlb = new Fl_Input(20, 140, 120, 25);
	Fl_Input* input_ylb = new Fl_Input(20, 170, 120, 25);
	Fl_Counter* my_counter_fontfactor = new Fl_Counter(200, 155, 80, 25, "Font Factor");
	Fl_Counter* my_counter_labelfactor = new Fl_Counter(300, 155, 80, 25, "Label Factor");
	Fl_Counter* my_counter_cbarlabel = new Fl_Counter(300, 185, 80, 25, "ColorBar Font");
};

#endif
#endif