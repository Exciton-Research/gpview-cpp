/******************************************************************************
<GPView>
Copyright(C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _fltknamdview_
#define _fltknamdview_

#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Relate with display a pair of cube files.
******************************************************************************/
class fltknamdview {
public:
	fltknamdview();
	~fltknamdview();
	void deactivate_tabs();
	void deactivate_slider();
	void deactivate_but_animation();
	void activate_tabs();
	void activate_slider();
	void activate_but_animation();
	void reset_mol_set(double);
	void set_mol_slider(int, double);
	void set_mol_anibut_slider(int, int, double);
	void reset_pes_set();
	void reset_popu_set();
	void reset_nact_set();
	void reset_prob_set();
	void reset_lbond_set();
	void fltk_avg_popu();
	void fltk_avg_popu_close();
	void fltk_avg_popu_reset_legend();
private:
	Fl_Double_Window* mywin;
	Fl_Menu_Bar* mymenu = new Fl_Menu_Bar(0, 0, 600, 25, 0);
	Fl_Tabs* mytabs = new Fl_Tabs(5, 30, 405, 315);
	// load log file
	Fl_Button* but_load_log = new Fl_Button(420, 60, 170, 25, "Load a G09 log File");
	Fl_Button* but_load_all = new Fl_Button(420, 90, 170, 25, "Load gpv Files");
	// molecule xyz
	Fl_Group* mygroup_mol = new Fl_Group(5, 60, 405, 280, "Molecule");
	Fl_Button* but_load_geo = new Fl_Button(10, 90, 120, 25, "Load Geometry");
	//Fl_Button* but_load_vel = new Fl_Button(10, 120, 120, 25, "Load Velocity");
	//Fl_Button* but_load_force = new Fl_Button(10, 120, 120, 25, "Load Force");
	Fl_Button* but_save_single = new Fl_Button(10, 180, 120, 25, "Save Single Fig");
	Fl_Button* but_save_all = new Fl_Button(10, 210, 120, 25, "Save All Figs");
	Fl_Choice* choice_display_mode = new Fl_Choice(160, 90, 150, 25);
	Fl_Check_Button* check_atom_label = new Fl_Check_Button(320, 90, 80, 25, "Label");
	//Fl_Check_Button* check_display_vel = new Fl_Check_Button(160, 120, 80, 25, "Show Velocity");
	//Fl_Check_Button* check_display_force = new Fl_Check_Button(160, 120, 80, 25, "Show Force");
	// Potential energy surface
	Fl_Group* mygroup_pes = new Fl_Group(5, 60, 405, 280, "PES");
	Fl_Button* but_load_pes = new Fl_Button(10, 90, 120, 25, "Load PES");
	Fl_Button* but_pes_save_png = new Fl_Button(10, 120, 120, 25, "Save ScreenShot");
	Fl_Check_Button* check_pes_legend_label = new Fl_Check_Button(160, 90, 120, 25, "Legend");
	// populations
	Fl_Group* mygroup_popu = new Fl_Group(5, 60, 405, 280, "Populations");
	Fl_Button* but_load_popu = new Fl_Button(10, 90, 120, 25, "Load Population");
	Fl_Button* but_popu_save_png = new Fl_Button(10, 120, 120, 25, "Save ScreenShot");
	Fl_Check_Button* check_popu_legend_label = new Fl_Check_Button(160, 90, 120, 25, "Legend");
	// Nonadiabatic Terms
	Fl_Group* mygroup_nact = new Fl_Group(5, 60, 405, 280, "NACT");
	Fl_Button* but_load_nact = new Fl_Button(10, 90, 120, 25, "Load NACT");
	Fl_Button* but_nact_save_png = new Fl_Button(10, 120, 120, 25, "Save ScreenShot");
	Fl_Check_Button* check_nact_legend_label = new Fl_Check_Button(160, 90, 120, 25, "Legend");
	Fl_Value_Input* input_nact_sel = new Fl_Value_Input(210, 120, 120, 25, "Column");
	// Hopping Prob
	Fl_Group* mygroup_prob = new Fl_Group(5, 60, 405, 280, "Probability");
	Fl_Button* but_load_prob = new Fl_Button(10, 90, 120, 25, "Load Probability");
	Fl_Button* but_prob_save_png = new Fl_Button(10, 120, 120, 25, "Save ScreenShot");
	Fl_Check_Button* check_prob_legend_label = new Fl_Check_Button(160, 90, 120, 25, "Legend");
	Fl_Value_Input* input_prob_sel = new Fl_Value_Input(210, 120, 120, 25, "Column");
	// bond length
	Fl_Group* mygroup_lbond = new Fl_Group(5, 60, 405, 280, "Bond Length");
	Fl_Button* check_lbond = new Fl_Button(10, 90, 150, 25, "Show Bond Length");
	Fl_Button* but_lbond_save_png = new Fl_Button(10, 120, 150, 25, "Save ScreenShot");
	Fl_Check_Button* check_lbond_legend_label = new Fl_Check_Button(180, 90, 120, 25, "Legend");
	Fl_Value_Input* input_atom1_sel = new Fl_Value_Input(230, 120, 120, 25, "Atom 1");
	Fl_Value_Input* input_atom2_sel = new Fl_Value_Input(230, 150, 120, 25, "Atom 2");
	// Animation
	Fl_Value_Slider* slider_step = new Fl_Value_Slider(5, 360, 400, 25);
	Fl_Value_Input* input_dt = new Fl_Value_Input(470, 330, 120, 25, "Delta t");
	Fl_Check_Button* check_animation = new Fl_Check_Button(420, 360, 170, 25, "Animation");
	// average populations
	Fl_Double_Window* myavgwin = new Fl_Double_Window(300, 300, "Plot Average Populations");
	Fl_Button* but_avg_load = new Fl_Button(10, 10, 280, 25, "Load Populations");
	Fl_Button* but_avg_save = new Fl_Button(10, 40, 280, 25, "Save Screenshot");
	Fl_Check_Button* but_avg_legend = new Fl_Check_Button(10, 100, 280, 25, "Legend");
	Fl_Value_Input* input_avg_dt = new Fl_Value_Input(60, 140, 120, 25, "Delta t");
};

#endif
#endif