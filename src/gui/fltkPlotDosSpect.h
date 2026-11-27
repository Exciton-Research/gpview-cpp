/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _fltkplotdosspect_
#define _fltkplotdosspect_
#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;

class fltkplotdosspect {
public:
	fltkplotdosspect();
	~fltkplotdosspect();
	// dos
	void activate_check_dos_legend();
	void deactivate_check_dos_legend();
	void activate_but_dos_png();
	void deactivate_but_dos_png();
	void reset_dos_widget(int legendopt, double innum);
	// spect
	void activate_check_spect_legend();
	void deactivate_check_spect_legend();
	void activate_but_spect_png();
	void deactivate_but_spect_png();
	void reset_spect_widget(int legendopt, double innum);
private:
	Fl_Double_Window* mywin;
	Fl_Menu_Bar* mymenu = new Fl_Menu_Bar(0, 0, 415, 25, 0);
	Fl_Tabs* mytabs = new Fl_Tabs(5, 30, 405, 315);
	// dos
	Fl_Group* mygroup_dos = new Fl_Group(5, 60, 405, 280, "Density of States");
	Fl_Button* but_load_dos = new Fl_Button(10, 90, 120, 25, "Load DOS File");
	Fl_Button* but_dos_save_png = new Fl_Button(10, 120, 120, 25, "Save ScreenShot");
	Fl_Check_Button* check_dos_legend_label = new Fl_Check_Button(160, 90, 120, 25, "Legend");
	Fl_Check_Button* check_dos_lorentzian = new Fl_Check_Button(160, 120, 120, 25, "Lorentzian");
	Fl_Check_Button* check_dos_norm = new Fl_Check_Button(160, 150, 120, 25, "Normalize");
	Fl_Value_Input* input_dos_sigma = new Fl_Value_Input(200, 180, 120, 25, "Sigma");
	// spectrum
	Fl_Group* mygroup_spect = new Fl_Group(5, 60, 405, 280, "Spectrum");
	Fl_Button* but_load_spect = new Fl_Button(10, 90, 120, 25, "Load Spect File");
	Fl_Button* but_spect_save_png = new Fl_Button(10, 120, 120, 25, "Save ScreenShot");
	Fl_Check_Button* check_spect_legend_label = new Fl_Check_Button(160, 90, 120, 25, "Legend");
	Fl_Check_Button* check_spect_lorentzian = new Fl_Check_Button(160, 120, 120, 25, "Lorentzian");
	Fl_Check_Button* check_spect_norm = new Fl_Check_Button(160, 150, 120, 25, "Normalize");
	Fl_Value_Input* input_spect_sigma = new Fl_Value_Input(200, 180, 120, 25, "Sigma");
};

#endif
#endif