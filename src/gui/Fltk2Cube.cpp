/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "Fltk2Cube.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltk2Cube::fltk2Cube()
{
	mywin = new Fl_Double_Window(400, 600, "GPView Cube");
	mywin->callback(cube2_close_win_cb);
	mymenu->add("File/Open Cube File A", 0, cube2_open_cubeA_cb);
	mymenu->add("File/Open Cube File B", 0, cube2_open_cubeB_cb);
	mymenu->add("File/Save Screen Shot", 0, cube2_screenshot_save_cb);
	mymenu->add("Setting/Background Color", 0, cube2_vtkwin_background_cb);
	mymenu->add("File/Exit", 0, cube2_close_win_cb);
	mywin->add(mymenu);

	but_openA->callback(cube2_open_cubeA_cb);
	mywin->add(but_openA);
	but_openB->callback(cube2_open_cubeB_cb);
	mywin->add(but_openB);

	mywin->add(tab_AB);
	tab_AB->add(group_AB);

	but_bounding_box->callback(cube2_bounding_box_cb);
	group_AB->add(but_bounding_box);

	choice_setrep->add("Surface");
	choice_setrep->add("WireFrame");
	choice_setrep->callback(cube2_representation_cb);
	choice_setrep->value(0);
	group_AB->add(choice_setrep);

	slider_contour_lines->type(FL_HOR_NICE_SLIDER);
	slider_contour_lines->label("Number of Contour Lines");
	slider_contour_lines->range(1, 10);
	slider_contour_lines->step(1);
	slider_contour_lines->callback(cube2_slider_contourlines_cb);
	group_AB->add(slider_contour_lines);

	slider_opacity->type(FL_HOR_NICE_SLIDER);
	slider_opacity->label("Opacity");
	slider_opacity->range(0, 1);
	slider_opacity->step(0.01);
	slider_opacity->callback(cube2_slider_opacity_cb);
	group_AB->add(slider_opacity);

	slider_contour_low->type(FL_HOR_NICE_SLIDER);
	slider_contour_low->label("Isosurface Low");
	slider_contour_low->range(-0.5, 0.5);
	slider_contour_low->step(0.0001);
	slider_contour_low->callback(cube2_slider_iso_low_cb);
	group_AB->add(slider_contour_low);

	slider_contour_high->type(FL_HOR_NICE_SLIDER);
	slider_contour_high->label("Isosurface High");
	slider_contour_high->range(-0.5, 0.5);
	slider_contour_high->step(0.0001);
	slider_contour_high->callback(cube2_slider_iso_high_cb);
	group_AB->add(slider_contour_high);

	slider_scalar_low->type(FL_HOR_NICE_SLIDER);
	slider_scalar_low->label("Scalar Low");
	slider_scalar_low->range(-0.5, 0.5);
	slider_scalar_low->step(0.0001);
	slider_scalar_low->callback(cube2_slider_sca_low_cb);
	group_AB->add(slider_scalar_low);

	slider_scalar_high->type(FL_HOR_NICE_SLIDER);
	slider_scalar_high->label("Scalar high");
	slider_scalar_high->range(-0.5, 0.5);
	slider_scalar_high->step(0.0001);
	slider_scalar_high->callback(cube2_slider_sca_high_cb);
	group_AB->add(slider_scalar_high);

	slider_bscale->type(FL_HOR_NICE_SLIDER);
	slider_bscale->label("Bond BScale");
	slider_bscale->range(0, 200);
	slider_bscale->step(1);
	group_AB->add(slider_bscale);

	slider_hbscale->type(FL_HOR_NICE_SLIDER);
	slider_hbscale->label("Bond HBScale");
	slider_hbscale->range(0, 200);
	slider_hbscale->step(1);
	group_AB->add(slider_hbscale);

	input_contour_low->callback(cube2_slider_iso_low_cb);
	group_AB->add(input_contour_low);

	input_contour_high->callback(cube2_slider_iso_high_cb);
	group_AB->add(input_contour_high);

	input_scalar_low->callback(cube2_slider_sca_low_cb);
	group_AB->add(input_scalar_low);

	input_scalar_high->callback(cube2_slider_sca_high_cb);
	group_AB->add(input_scalar_high);

	slider_bscale->callback(cube2_slider_bscale_cb);
	group_AB->add(slider_bscale);

	slider_hbscale->callback(cube2_slider_hbscale_cb);
	group_AB->add(slider_hbscale);

	but_save_par->label("Save Parameters");
	but_save_par->callback(cube2_save_parameter_cb);
	group_AB->add(but_save_par);

	but_load_par->label("Load Parameters");
	but_load_par->callback(cube2_load_parameter_cb);
	group_AB->add(but_load_par);

	but_save_screen_shot->label("Save a Screen Shot");
	but_save_screen_shot->callback(cube2_screenshot_save_cb);
	group_AB->add(but_save_par);

	mywin->show();
}
/******************************************************************************
Destructor
******************************************************************************/
fltk2Cube::~fltk2Cube()
{
	delete but_bounding_box;
	delete choice_setrep;
	delete slider_contour_lines;
	delete slider_opacity;
	delete slider_contour_low;
	delete input_contour_low;
	delete slider_contour_high;
	delete input_contour_high;
	delete slider_scalar_low;
	delete input_scalar_low;
	delete slider_scalar_high;
	delete input_scalar_high;
	delete slider_bscale;
	delete slider_hbscale;
	delete but_save_par;
	delete but_load_par;
	delete but_save_screen_shot;
	delete mymenu;
	delete but_openA;
	delete but_openB;
	delete group_AB;
	delete tab_AB;
	delete mywin;
}
/******************************************************************************
reset widget
******************************************************************************/
void fltk2Cube::widget_reset(int bounding_box, int NO_contour_lines, double opacity,
	double iso_low,double iso_high, double sca_low, double sca_high, 
	int bscale, int hbscale, int rep)
{
	but_bounding_box->value(bounding_box);
	slider_contour_lines->value(NO_contour_lines);
	slider_opacity->value(opacity);
	slider_contour_low->value(iso_low);
	input_contour_low->value(iso_low);
	slider_contour_high->value(iso_high);
	input_contour_high->value(iso_high);
	slider_scalar_low->value(sca_low);
	slider_scalar_high->value(sca_high);
	input_scalar_low->value(sca_low);
	input_scalar_high->value(sca_high);
	slider_bscale->value(bscale);
	slider_hbscale->value(hbscale);
	choice_setrep->value(rep);

	mywin->redraw();
	mywin->show();
}
/******************************************************************************
enable the tab
******************************************************************************/
void fltk2Cube::enable_on_tab()
{
	tab_AB->activate();
	mywin->redraw();
	mywin->show();
}
/******************************************************************************
disable the tab
******************************************************************************/
void fltk2Cube::enable_off_tab()
{
	tab_AB->deactivate();
	mywin->redraw();
	mywin->show();
}


#endif