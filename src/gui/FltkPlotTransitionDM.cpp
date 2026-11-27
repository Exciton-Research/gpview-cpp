/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "FltkPlotTransitionDM.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltkPlotTransitionDM::fltkPlotTransitionDM()
{
	mywin = new Fl_Double_Window(600, 300, "Transition Density Matrix");
	//mywin->position(30, 100);
	mywin->callback(contourplot_close_win_cb);
	mywin->add(mymenubar);
	mymenubar->add("File/Open a file", 0, contourplot_open_file_cb);
	mymenubar->add("File/Exit", 0, contourplot_close_win_cb);
	mymenubar->add("Settings/Backgroud Color", 0, display_contourplot_background_cb);

	choice_contour_map->add("Matrix -> Contours");
	choice_contour_map->add("Matrix -> ColorMap");
	choice_contour_map->callback(display_contourplot_methods_cb);
	choice_contour_map->deactivate();
	mywin->add(choice_contour_map);

	but_open->callback(contourplot_open_file_cb);
	mywin->add(but_open);

	but_save_screen->callback(display_contourplot_screenshot_save_cb);
	but_save_screen->deactivate();
	mywin->add(but_save_screen);

	but_open_multi->callback(contourplot_open_multi_file_cb);
	mywin->add(but_open_multi);

	but_save_screenshots->callback(display_contourplot_screenshot_multi_save_cb);
	but_save_screenshots->deactivate();
	mywin->add(but_save_screenshots);
	
	but_backgroud_color->callback(display_contourplot_background_cb);
	mywin->add(but_backgroud_color);

	slider_lines->type(FL_HOR_NICE_SLIDER);
	slider_lines->label("Number of lines in contours");
	slider_lines->range(100, 200);
	slider_lines->step(5);
	slider_lines->value(100);
	slider_lines->callback(display_contourplot_lines_cb);
	slider_lines->deactivate();
	mywin->add(slider_lines);

	check_but_axes->callback(display_contourplot_axes_cb);
	check_but_axes->deactivate();
	mywin->add(check_but_axes);

	check_but_colorbar->callback(display_contourplot_colorbar_cb);
	check_but_colorbar->deactivate();
	mywin->add(check_but_colorbar);

	check_but_outline->callback(display_contourplot_outline_cb);
	check_but_outline->deactivate();
	mywin->add(check_but_outline);

	check_but_switchxy->callback(display_contourplot_switchxy_cb);
	check_but_switchxy->deactivate();
	mywin->add(check_but_switchxy);

	//input_xlb->label();
	input_xlb->deactivate();
	input_xlb->callback(display_contourplot_xlabel_cb);
	mywin->add(input_xlb);

	//input_ylb->label("Y");
	input_ylb->deactivate();
	input_ylb->callback(display_contourplot_ylabel_cb);
	mywin->add(input_ylb);

	//my_counter_fontfactor->value(1.5);
	my_counter_fontfactor->type(FL_HOR_NICE_SLIDER);
	my_counter_fontfactor->deactivate();
	my_counter_fontfactor->callback(display_contourplot_font_factor_cb);
	mywin->add(my_counter_fontfactor);

	//my_counter_labelfactor->value(0.8);
	my_counter_labelfactor->type(FL_HOR_NICE_SLIDER);
	my_counter_labelfactor->deactivate();
	my_counter_labelfactor->callback(display_contourplot_label_factor_cb);
	mywin->add(my_counter_labelfactor);

	my_counter_cbarlabel->type(FL_HOR_NICE_SLIDER);
	my_counter_cbarlabel->deactivate();
	my_counter_cbarlabel->callback(display_contourplot_cbar_font_cb);
	//mywin->add(my_counter_cbarlabel);

	mywin->show();
}
/******************************************************************************
Destructor
******************************************************************************/
fltkPlotTransitionDM::~fltkPlotTransitionDM()
{
	mywin->hide();
	/*delete but_open;
	delete but_save_screen;
	delete but_open_multi;
	delete but_save_screenshots;
	delete but_backgroud_color;
	delete choice_contour_map;
	delete slider_lines;
	delete check_but_colorbar;
	delete check_but_outline;
	delete check_but_axes;
	delete check_but_switchxy;*/
}
/******************************************************************************
Reset group widget when load a file.
******************************************************************************/
void fltkPlotTransitionDM::win_open_reset(int contour_map_switch, int num_contour_lines, int colorbar_status,
	int axes_status, int boundbox_status, int labelxy_status, double label_factor, double font_factor, int cbar_font, char* xlabel, char* ylabel)
{
	but_open_multi->activate();
	but_open->activate();
	but_save_screen->activate();
	but_save_screenshots->deactivate();
	check_but_axes->activate();
	check_but_colorbar->activate();
	check_but_outline->activate();
	check_but_switchxy->activate();
	slider_lines->activate();
	choice_contour_map->activate();
	input_xlb->activate();
	input_ylb->activate();
	my_counter_fontfactor->activate();
	my_counter_labelfactor->activate();
	my_counter_cbarlabel->activate();

	choice_contour_map->value(contour_map_switch);
	slider_lines->value(num_contour_lines);
	check_but_colorbar->value(colorbar_status);
	check_but_outline->value(boundbox_status);
	check_but_axes->value(axes_status);
	check_but_switchxy->value(labelxy_status);
	input_xlb->value(xlabel);
	input_ylb->value(ylabel);
	my_counter_fontfactor->value(font_factor);
	my_counter_labelfactor->value(label_factor);
	my_counter_cbarlabel->value(cbar_font);

	mywin->redraw();
	mywin->show();
}
/******************************************************************************
Reset group widget when we open multiple files
******************************************************************************/
void fltkPlotTransitionDM::win_openmulti_reset(int contour_map_switch, int num_contour_lines, int colorbar_status,
	int axes_status, int boundbox_status, int labelxy_status, double label_factor, double font_factor, int cbar_font, char* xlabel, char* ylabel)
{
	but_open_multi->activate();
	but_open->activate();
	but_save_screen->activate();
	but_save_screenshots->activate();
	check_but_axes->activate();
	check_but_colorbar->activate();
	check_but_outline->activate();
	check_but_switchxy->activate();
	slider_lines->activate();
	choice_contour_map->activate();
	input_xlb->activate();
	input_ylb->activate();
	my_counter_fontfactor->activate();
	my_counter_labelfactor->activate();
	my_counter_cbarlabel->activate();

	choice_contour_map->value(contour_map_switch);
	slider_lines->value(num_contour_lines);
	check_but_colorbar->value(colorbar_status);
	check_but_outline->value(boundbox_status);
	check_but_axes->value(axes_status);
	check_but_switchxy->value(labelxy_status);
	input_xlb->value(xlabel);
	input_ylb->value(ylabel);
	my_counter_fontfactor->value(font_factor);
	my_counter_labelfactor->value(label_factor);
	my_counter_cbarlabel->value(cbar_font);

	mywin->redraw();
	mywin->show();
}
/******************************************************************************
Reset group widget when saving png is processing.
******************************************************************************/
void fltkPlotTransitionDM::win_savemulti_begin_reset()
{
	but_open_multi->deactivate();
	but_open->deactivate();
	but_save_screen->deactivate();
	but_save_screenshots->deactivate();
	check_but_axes->deactivate();
	check_but_colorbar->deactivate();
	check_but_outline->deactivate();
	check_but_switchxy->deactivate();
	slider_lines->deactivate();
	choice_contour_map->deactivate();
	input_xlb->deactivate();
	input_ylb->deactivate();
	but_backgroud_color->deactivate();

	mywin->redraw();
	mywin->show();
}
/******************************************************************************
Reset group widget after saving a lot of pngs files.
******************************************************************************/
void fltkPlotTransitionDM::win_savemulti_end_reset()
{
	but_open_multi->activate();
	but_open->activate();
	but_save_screen->deactivate();
	but_save_screenshots->deactivate();
	check_but_axes->deactivate();
	check_but_colorbar->deactivate();
	check_but_outline->deactivate();
	check_but_switchxy->deactivate();
	slider_lines->deactivate();
	choice_contour_map->deactivate();
	input_xlb->deactivate();
	input_ylb->deactivate();
	but_backgroud_color->activate();

	mywin->redraw();
	mywin->show();
}

#endif