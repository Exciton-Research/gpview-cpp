/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "CubeSetting.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
cubedetailsetting::cubedetailsetting()
{
	mycubewin = new Fl_Double_Window(400, 300, "Cube Setting");
	mycubewin->callback(orbital_cube_detail_setting_close_cb);

	my_value_slider_bscale->type(FL_HOR_NICE_SLIDER);
	my_value_slider_bscale->label("BScale");
	my_value_slider_bscale->range(0.0, 200.0);
	my_value_slider_bscale->step(1.0);
	my_value_slider_bscale->callback(orbital_cube_detail_setting_bscale_cb);
	mycubewin->add(my_value_slider_bscale);

	my_value_slider_hbscale->type(FL_HOR_NICE_SLIDER);
	my_value_slider_hbscale->label("HBScale");
	my_value_slider_hbscale->range(0.0, 200.0);
	my_value_slider_hbscale->step(1.0);
	my_value_slider_hbscale->callback(orbital_cube_detail_setting_hbscale_cb);
	mycubewin->add(my_value_slider_hbscale);

	my_plane_normal_x->type(FL_SIMPLE_COUNTER);
	my_plane_origin_x->step(0.1);
	my_plane_origin_x->callback(orbital_cube_setting_cutplane_ox_cb);
	mycubewin->add(my_plane_normal_x);

	my_plane_normal_y->type(FL_SIMPLE_COUNTER);
	my_plane_origin_y->step(0.1);
	my_plane_origin_y->callback(orbital_cube_setting_cutplane_oy_cb);
	mycubewin->add(my_plane_normal_y);

	my_plane_normal_z->type(FL_SIMPLE_COUNTER);
	my_plane_origin_z->step(0.1);
	my_plane_origin_z->callback(orbital_cube_setting_cutplane_oz_cb);
	mycubewin->add(my_plane_normal_z);

	my_plane_origin_x->type(FL_SIMPLE_COUNTER);
	my_plane_normal_x->step(0.1);
	my_plane_normal_x->callback(orbital_cube_setting_cutplane_vx_cb);
	mycubewin->add(my_plane_origin_x);

	my_plane_origin_y->type(FL_SIMPLE_COUNTER);
	my_plane_normal_y->step(0.1);
	my_plane_normal_y->callback(orbital_cube_setting_cutplane_vy_cb);
	mycubewin->add(my_plane_origin_y);

	my_plane_origin_z->type(FL_SIMPLE_COUNTER);
	my_plane_normal_z->step(0.1);
	my_plane_normal_z->callback(orbital_cube_setting_cutplane_vz_cb);
	mycubewin->add(my_plane_origin_z);

	my_check_but_cub_cut_plane->callback(orbital_cube_setting_cutplane_switch_cb);
	mycubewin->add(my_check_but_cub_cut_plane);

	mycubewin->add(my_scale_name);

	mycubewin->add(my_cutplane_origin);
	mycubewin->add(my_cutplane_normal);
}
/******************************************************************************
Destructor
******************************************************************************/
cubedetailsetting::~cubedetailsetting()
{
	mycubewin->hide();
}
/******************************************************************************
Reset values of all widgets
******************************************************************************/
void cubedetailsetting::cube_datail_widgets_reset(int cut_plane_status, double cutox, 
	double cutoy, double cutoz, double cutvx, double cutvy, double cutvz, double hbscalefactor,
double bscalefactor)
{
	my_check_but_cub_cut_plane->value(cut_plane_status);

	my_plane_origin_x->value(cutox);
	my_plane_origin_y->value(cutoy);
	my_plane_origin_z->value(cutoz);

	my_plane_normal_x->value(cutvx);
	my_plane_normal_y->value(cutvy);
	my_plane_normal_z->value(cutvz);

	my_value_slider_bscale->value(bscalefactor);
	my_value_slider_hbscale->value(hbscalefactor);

	mycubewin->redraw();
	mycubewin->show();
}

#endif