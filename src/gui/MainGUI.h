/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _MainGUI_h_
#define _MainGUI_h_

#include "header.h"
#include "GenFunc.h"
#include "DisplayMolecule.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Relate with the fltk window and settings.
******************************************************************************/
class fltkgui {
public:
	fltkgui(int mywin_ww, int mywin_hh);
	~fltkgui();
	/*general*/
	void activate_menu_item(char* name);
	void deactivate_menu_item(char* name);
	static void close_win_cb(Fl_Widget*, void*); // callback close window
	static void hide_widget_cb(Fl_Widget* widget, void*); // callback hide the widget
	/*load molecules*/
	void loadmolsetting();
	void setting_reset();
	void setting_activate_mol_tab();
	void setting_deactivate_mol_tab();
	void setting_activate_groups(int option);
	void setting_molslider_cub(int contourlines, double cube_opacity,
		int cub_box_status, double value_contour_i, double value_contour_f,
		double value_scalars_i, double value_scalars_f, int rep);
	void setting_molslider_log(int nmolecule);
	void setting_molslider_xyz(int nmolecule);
	void setting_molslider_xyz_animation(int stnum, int num);
	void setting_xyz_video_widget(int framerate, int quality, int bondorder);
private:
	Fl_Window* myflwin_main; 
	Fl_Menu_Bar* mymenubar_main;
	/*load molecules*/
	Fl_Tabs* mymoltabs = new Fl_Tabs(5, 30, 405, 265); // tabs relate with molecules
	// gjf
	Fl_Group* flgroup_main_gjf = new Fl_Group(5, 55, 405, 265, "GEO"); // group gjf
	Fl_Choice* mysetchoice_gjf = new Fl_Choice(20, 70, 250, 25, 0);
	Fl_Check_Button* my_check_but_gjf = new Fl_Check_Button(290, 70, 50, 25, "VDW Surface");
	Fl_Check_Button* my_check_but_gjf_lb = new Fl_Check_Button(290, 110, 50, 25, "Labels");
	// log
	Fl_Group* flgroup_main_log = new Fl_Group(5, 55, 405, 265, "LOG"); // group log
	Fl_Choice* mysetchoice_log = new Fl_Choice(20, 70, 250, 25, 0);
	Fl_Check_Button* my_check_but_log = new Fl_Check_Button(290, 70, 50, 25, "VDW Surface");
	Fl_Check_Button* my_check_but_log_lb = new Fl_Check_Button(290, 110, 50, 25, "Labels");
	Fl_Check_Button* my_check_but_log_MC = new Fl_Check_Button(290, 150, 50, 25, "Mulliken");
	Fl_Value_Slider* my_value_slider_log = new Fl_Value_Slider(20, 110, 250, 25, 0);
	Fl_Check_Button* my_check_but_log_optenplot = new Fl_Check_Button(20, 150, 120, 25, "Show SCF Energy");
	Fl_Button* my_but_log_geo2xyz = new Fl_Button(20, 180, 120, 25, "Geo2XYZ");
	// xyz
	Fl_Group* flgroup_main_xyz = new Fl_Group(5, 55, 405, 265, "XYZ"); // group xyz
	Fl_Choice* mysetchoice_xyz = new Fl_Choice(20, 70, 250, 25, 0);
	Fl_Check_Button* my_xyz_check_but1 = new Fl_Check_Button(20, 160, 150, 25, 0);
	Fl_Check_Button* my_check_but_xyz = new Fl_Check_Button(290, 70, 50, 25, "VDW Surface");
	Fl_Check_Button* my_check_but_xyz_lb = new Fl_Check_Button(290, 110, 50, 25, "Labels");
	Fl_Slider* my_xyz_speed_slider = new Fl_Slider(220, 160, 150, 25, 0);
	Fl_Button* my_md_screenshots_but = new Fl_Button(20, 200, 150, 25, 0);
	Fl_Choice* my_md_bond_but = new Fl_Choice(220, 200, 150, 25, "Bond");
	Fl_Button* my_md_video_but = new Fl_Button(20, 235, 150, 25, 0);
	Fl_Button* my_md_video_more_but = new Fl_Button(20, 265, 150, 25, "Many Trajectories ?");
	Fl_Value_Input* my_md_frame_rate = new Fl_Value_Input(200, 235, 80, 25, "F/s");
	Fl_Choice* my_md_quality = new Fl_Choice(290, 235, 100, 25, 0);
	Fl_Value_Slider* my_value_slider_xyz = new Fl_Value_Slider(20, 110, 250, 25, 0);
	// pdb
	Fl_Group* flgroup_main_pdb = new Fl_Group(5, 55, 405, 265, "PDB"); // group pdb
	Fl_Choice* mysetchoice_pdb = new Fl_Choice(20, 70, 250, 25, 0);
	// cube
	Fl_Group* flgroup_main_cub = new Fl_Group(5, 55, 405, 265, "CUBE"); // group cube
	Fl_Value_Slider* my_value_slider_cub = new Fl_Value_Slider(20, 70, 180, 25, 0);
	Fl_Value_Slider* my_value_slider_cub_op = new Fl_Value_Slider(215, 70, 180, 25, 0);
	Fl_Value_Slider* my_value_slider_cub_ci = new Fl_Value_Slider(20, 110, 180, 25, 0);
	Fl_Value_Slider* my_value_slider_cub_cf = new Fl_Value_Slider(20, 150, 180, 25, 0);
	Fl_Value_Slider* my_value_slider_cub_si = new Fl_Value_Slider(215, 110, 180, 25, 0);
	Fl_Value_Slider* my_value_slider_cub_sf = new Fl_Value_Slider(215, 150, 180, 25, 0);
	Fl_Check_Button* my_check_but_cub_box = new Fl_Check_Button(20, 190, 80, 25, "Bounds (Box)");
	Fl_Choice* my_choice_rep = new Fl_Choice(215, 190, 180, 25, 0);
	Fl_Button* my_but_cub_savepar = new Fl_Button(20, 220, 120, 25, "Save Parameters");
	Fl_Button* my_but_cub_loadpar = new Fl_Button(20, 250, 120, 25, "Load Parameters");
	Fl_Button* my_but_cub_more = new Fl_Button(215, 250, 180, 25, "More Settings >>");
	// other
	Fl_Button* my_mol_but1 = new Fl_Button(415, 55, 170, 25, "Open a File");
	Fl_Button* my_screenshot_png_but = new Fl_Button(415, 85, 170, 25, "Save Single ScreenShot");
	Fl_Button* my_backgroud_color_but = new Fl_Button(415, 270, 170, 25, "Backgroud Color");
};

#endif
#endif