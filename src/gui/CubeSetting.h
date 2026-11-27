/******************************************************************************
<GPView>
Copyright(C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _CubeSetting_h_
#define _CubeSetting_h_

#include "header.h"
#include "GenFunc.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Relate with more setting for cube
******************************************************************************/
class cubedetailsetting {
public:
	cubedetailsetting();
	~cubedetailsetting();
	void cube_datail_widgets_reset(int cut_plane_status, double cutox,
		double cutoy, double cutoz, double cutvx, double cutvy, double cutvz, 
		double hbscalefactor, double bscalefactor);
private:
	Fl_Double_Window* mycubewin;

	Fl_Check_Button* my_check_but_cub_cut_plane = new Fl_Check_Button(5, 15, 80, 25, "Contours (Cutter Plane)");
	Fl_Box* my_cutplane_origin = new Fl_Box(5, 45, 50, 25, "Origin");
	Fl_Box* my_cutplane_normal = new Fl_Box(5, 75, 50, 25, "Normal");
	Fl_Counter* my_plane_origin_x = new Fl_Counter(60, 45, 60, 25, 0);
	Fl_Counter* my_plane_origin_y = new Fl_Counter(130, 45, 60, 25, 0);
	Fl_Counter* my_plane_origin_z = new Fl_Counter(200, 45, 60, 25, 0);
	Fl_Counter* my_plane_normal_x = new Fl_Counter(60, 75, 60, 25, 0);
	Fl_Counter* my_plane_normal_y = new Fl_Counter(130, 75, 60, 25, 0);
	Fl_Counter* my_plane_normal_z = new Fl_Counter(200, 75, 60, 25, 0);

	Fl_Box* my_scale_name = new Fl_Box(5, 105, 120, 25, "Relate With Bonds");
	Fl_Value_Slider* my_value_slider_bscale = new Fl_Value_Slider(15, 135, 180, 25, 0);
	Fl_Value_Slider* my_value_slider_hbscale = new Fl_Value_Slider(15, 180, 180, 25, 0);
};

#endif
#endif