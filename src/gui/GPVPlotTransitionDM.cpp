/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "MainGUI.h"
#include "ContourPlot.h"
#include "FltkPlotTransitionDM.h"
#include "AllGPViewFunc.h"

using namespace std;
// vtk
vtkContextView* myview2;
gpv_contour_plot* mycontourvtk;
// fltk
//extern fltkgui* myfltkgui;
fltkPlotTransitionDM* myplottrdm;
// others
string mycpfilename;
string mycpdirname;
string mycpfilekeyword;
vector<string> mycpmultifilename;
int numcount;
vector<double> mytrdn;
int ndimxy;
// parameters
int num_contour_lines = 100;
int colorbar_status = 1;
int axes_status = 1;
int boundbox_status = 1;
int labelxy_status = 0;
int contour_map_switch = -1;
double font_factor = 1.5;
double label_factor = 0.8;
int cbar_font = 12;
char* xlabel = "electron";
char* ylabel = "hole";
/*****************************************************************************
callback: Load the panel for contour plots (fltk)
******************************************************************************/
void contourplot_load_win_cb(Fl_Widget*, void*)
{
	//myfltkgui->deactivate_menu_item("Tools/Visualize a Pair of Cubes");
	//myfltkgui->deactivate_menu_item("Tools/Transition Density Matrix");
	//myfltkgui->deactivate_menu_item("Tools/View GPV-NonAdiabaticMD");
	//myfltkgui->deactivate_menu_item("File/Open a File");
	//myfltkgui->deactivate_menu_item("File/Save Single Screenshot");
	//myfltkgui->deactivate_menu_item("Tools/Plot DOS and Spectrum");
	
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);

	myview2 = vtkContextView::New();
	mycontourvtk = new gpv_contour_plot(myview2);
	myplottrdm = new fltkPlotTransitionDM();

	cout << "Begin Contour Plots of a Matrix." << endl;
}
/*****************************************************************************
callback: close the panel for contour plots
******************************************************************************/
void contourplot_close_win_cb(Fl_Widget*, void*)
{
	if (fl_ask("Do you really want to exit?"))
	{
		//myfltkgui->activate_menu_item("Tools/Visualize a Pair of Cubes");
		//myfltkgui->activate_menu_item("Tools/Transition Density Matrix");
		//myfltkgui->activate_menu_item("Tools/View GPV-NonAdiabaticMD");
		//myfltkgui->activate_menu_item("File/Open a File");
		//myfltkgui->activate_menu_item("File/Save Single Screenshot");
		//myfltkgui->activate_menu_item("Tools/Plot DOS and Spectrum");

		myview2->Delete();
		delete myplottrdm;
		delete mycontourvtk;
	}
}
/*****************************************************************************
callback: Choose a file.
******************************************************************************/
void contourplot_open_file_cb(Fl_Widget*, void*)
{
	// reset parameters
	num_contour_lines = 100;
	colorbar_status = 1;
	axes_status = 1;
	boundbox_status = 0;
	labelxy_status = 0;
	contour_map_switch = -1;
	xlabel = "electron";
	ylabel = "hole";
	font_factor = 1.5;
	label_factor = 0.8;
	cbar_font = 12;

	delete mycontourvtk;
	mycontourvtk = new gpv_contour_plot(myview2);
	mycpfilename = "";
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycpfilename = (char*)myfilechooser->filename();
	cout << "read " << mycpfilename << endl;
	{
		vector<string> words;
		splitsentence(mycpfilename, words, "\\/.");
		mycpfilekeyword = words.at(words.size() - 2);
	}

	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
	mat tdm;
	if (tdm.load(mycpfilename.c_str(), raw_ascii))
	{
		mycontourvtk->gpv_cp_geometry2(tdm);
	}
	else
	{
		read_trdn_matrix(mycpfilename);	
		mycontourvtk->gpv_cp_geometry(mytrdn);
	}
	mycontourvtk->gpv_cp_render(num_contour_lines, label_factor, font_factor, cbar_font);

	myplottrdm->win_open_reset(contour_map_switch, num_contour_lines, 
		colorbar_status, axes_status, boundbox_status, labelxy_status, label_factor, font_factor, cbar_font = 12, xlabel, ylabel);
}
/*****************************************************************************
callback: Change the number of lines in contours.
******************************************************************************/
void display_contourplot_lines_cb(Fl_Widget* widget, void* data)
{
	Fl_Value_Slider* mywid = (Fl_Value_Slider*)widget;
	num_contour_lines = (int)mywid->value();
	mycontourvtk->gpv_cp_change_lines(num_contour_lines);
}
/*****************************************************************************
callback: Show/hide the colorbar.
******************************************************************************/
void display_contourplot_colorbar_cb(Fl_Widget* widget, void* data)
{
	Fl_Check_Button* mywid = (Fl_Check_Button*)widget;
	colorbar_status = (int)mywid->value();
	mycontourvtk->gpv_cp_color_bar(colorbar_status);
}
/*****************************************************************************
callback: show/hide the outlines.
******************************************************************************/
void display_contourplot_outline_cb(Fl_Widget* widget, void* data)
{
	Fl_Check_Button* mywid = (Fl_Check_Button*)widget;
	boundbox_status = (int)mywid->value();
	mycontourvtk->gpv_cp_outline(boundbox_status);
}
/*****************************************************************************
callback: Show/hide the axes
******************************************************************************/
void display_contourplot_axes_cb(Fl_Widget* widget, void* data)
{
	Fl_Check_Button* mywid = (Fl_Check_Button*)widget;
	axes_status = (int)mywid->value();
	mycontourvtk->gpv_cp_axes(axes_status);
}
/*****************************************************************************
callback: Switch the label for the XY direction.
******************************************************************************/
void display_contourplot_switchxy_cb(Fl_Widget* widget, void* data)
{
	Fl_Check_Button* mywid = (Fl_Check_Button*)widget;
	labelxy_status = (int)mywid->value();
	mycontourvtk->gpv_cp_sitch_xy(labelxy_status);
}
/*****************************************************************************
callback: Change xlabel
******************************************************************************/
void display_contourplot_xlabel_cb(Fl_Widget* widget, void* data)
{
	Fl_Input* mywid = (Fl_Input*)widget;
	xlabel = (char *)mywid->value();
	mycontourvtk->gpv_cp_label_xy(xlabel, ylabel, label_factor, font_factor);
}
/*****************************************************************************
callback: Change ylabel
******************************************************************************/
void display_contourplot_ylabel_cb(Fl_Widget* widget, void* data)
{
	Fl_Input* mywid = (Fl_Input*)widget;
	ylabel = (char *)mywid->value();
	mycontourvtk->gpv_cp_label_xy(xlabel, ylabel, label_factor, font_factor);
}
/*****************************************************************************
callback: Change label factor
******************************************************************************/
void display_contourplot_label_factor_cb(Fl_Widget* widget, void* data)
{
	Fl_Counter* mywid = (Fl_Counter*)widget;
	label_factor = (double)mywid->value();
	mycontourvtk->gpv_cp_label_xy(xlabel, ylabel, label_factor, font_factor);
}
/*****************************************************************************
callback: Change font factor
******************************************************************************/
void display_contourplot_font_factor_cb(Fl_Widget* widget, void* data)
{
	Fl_Counter* mywid = (Fl_Counter*)widget;
	font_factor = (double)mywid->value();
	mycontourvtk->gpv_cp_label_xy(xlabel, ylabel, label_factor, font_factor);
}
/*****************************************************************************
callback: Change color bar font
******************************************************************************/
void display_contourplot_cbar_font_cb(Fl_Widget* widget, void* data)
{
	Fl_Counter* mywid = (Fl_Counter*)widget;
	cbar_font = (double)mywid->value();
	mycontourvtk->gpv_cp_color_bar_format(cbar_font);
}
/*****************************************************************************
callback: Change the method to display figure
******************************************************************************/
void display_contourplot_methods_cb(Fl_Widget* widget, void* data)
{
	Fl_Choice* mywid = (Fl_Choice*)widget;
	contour_map_switch = (int)mywid->value();
	mycontourvtk->gpv_cp_display_methods(contour_map_switch + 1);
}
/*****************************************************************************
callback: Change the background
******************************************************************************/
void display_contourplot_background_cb(Fl_Widget* widget, void* data)
{
	mycontourvtk->gpv_cp_background();
}
/*****************************************************************************
Callback: Save the screenshot
******************************************************************************/
void display_contourplot_screenshot_save_cb(Fl_Widget*, void*)
{
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);

	string tmpfile = mycpfilekeyword;
	tmpfile.append(".png");
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file(tmpfile.c_str());
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	mycpfilename = (char*)mychooser->filename();
	if (!fl_filename_match(mycpfilename.c_str(), "*.png"))
	{
		string tmpstr = (string)mycpfilename;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		mycpfilename = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mycpfilename.c_str());
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		mycontourvtk->gpv_cp_save_png(mycpfilename); // Write .png
	}
}
/*****************************************************************************
callback: Choose multiple files.
******************************************************************************/
void contourplot_open_multi_file_cb(Fl_Widget*, void*)
{
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);

	num_contour_lines = 100;
	colorbar_status = 1;
	axes_status = 1;
	boundbox_status = 0;
	labelxy_status = 0;
	contour_map_switch = -1;
	xlabel = "electron";
	ylabel = "hole";
	font_factor = 1.5;
	label_factor = 0.8;
	cbar_font = 12;

	mycpmultifilename.clear();
	delete mycontourvtk;
	mycontourvtk = new gpv_contour_plot(myview2);
	mycpfilename = "";
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_MULTI_FILE);
	myfilechooser->title("Open files");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycpfilename = myfilechooser->filename(0);
	{
		vector<string> words;
		splitsentence(mycpfilename, words, "\\/.");
		mycpfilekeyword = words.at(words.size() - 2);
	}
	for (int i = 0; i <= myfilechooser->count() - 1; i++)
	{
		mycpmultifilename.push_back(myfilechooser->filename(i));
	}

	read_trdn_matrix(mycpfilename);
	mycontourvtk->gpv_cp_geometry(mytrdn);
	mycontourvtk->gpv_cp_render(num_contour_lines, label_factor, font_factor, cbar_font);

	myplottrdm->win_openmulti_reset(contour_map_switch, num_contour_lines, 
		colorbar_status, axes_status, boundbox_status, labelxy_status, label_factor, font_factor, cbar_font, xlabel, ylabel);
}
/*****************************************************************************
Callback: Save the screenshots
******************************************************************************/
void display_contourplot_screenshot_multi_save_cb(Fl_Widget*, void* data)
{
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_DIRECTORY);
	mychooser->title("Save ScreenShots");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	mycpdirname = mychooser->filename();

	numcount = 0;
	myplottrdm->win_openmulti_reset(contour_map_switch, num_contour_lines,
		colorbar_status, axes_status, boundbox_status, labelxy_status, label_factor, font_factor, cbar_font, xlabel, ylabel);
	myplottrdm->win_savemulti_begin_reset();
	Fl::add_timeout(0.001, display_contourplot_timeout_screenshot_save_cb);
}
/*****************************************************************************
Callback: Save all ScreenShots (Repeat timeout)
******************************************************************************/
void display_contourplot_timeout_screenshot_save_cb(void* data)
{
	mycontourvtk = new gpv_contour_plot(myview2);

	if (numcount >= mycpmultifilename.size())
	{
		Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
		myplottrdm->win_savemulti_end_reset();
		return;
	}

	string tmpfile;

	mycpfilename = mycpmultifilename.at(numcount);
	{
		vector<string> words;
		splitsentence(mycpfilename, words, "\\/.");
		mycpfilekeyword = words.at(words.size() - 2);

		tmpfile = mycpdirname;
		tmpfile.append("/");
		tmpfile.append(mycpfilekeyword);
		tmpfile.append(".png");
	}
	cout << "read " << mycpfilename << endl;
	// vtk load
	read_trdn_matrix(mycpfilename);
	mycontourvtk->gpv_cp_geometry(mytrdn);
	mycontourvtk->gpv_cp_render(num_contour_lines, label_factor, font_factor, cbar_font);
	// vtk reset parameters
	mycontourvtk->gpv_cp_change_lines(num_contour_lines);
	mycontourvtk->gpv_cp_color_bar(colorbar_status);
	mycontourvtk->gpv_cp_display_methods(contour_map_switch + 1);
	mycontourvtk->gpv_cp_axes(axes_status);
	mycontourvtk->gpv_cp_outline(boundbox_status);
	mycontourvtk->gpv_cp_sitch_xy(labelxy_status);
	mycontourvtk->gpv_cp_label_xy(xlabel, ylabel, label_factor, font_factor);
	// vtk saving png
	mycontourvtk->gpv_cp_save_png(tmpfile);
	
	delete mycontourvtk;
	Fl::repeat_timeout(0.001, display_contourplot_timeout_screenshot_save_cb, data);

	numcount++;
}
/*****************************************************************************
Read the matrix from a file.
******************************************************************************/
void read_trdn_matrix(string myname)
{	
	mytrdn.clear();

	ifstream in_data;
	double getsome;
	
	in_data.open(myname.c_str());
	do
	{
		in_data >> getsome;
		if (!in_data.good())
		{
			break;
		}
		mytrdn.push_back(getsome);
	} while (in_data.good());
	in_data.close();

	cout << "Dimension of the matrix "<< sqrt(mytrdn.size()) << endl;
}

#endif