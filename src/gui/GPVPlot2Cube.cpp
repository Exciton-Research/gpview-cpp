/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "header.h"
#include "GenFunc.h"
#include "DisplayMolecule.h"
#include "MainGUI.h"
#include "ReadG09Cube.h"
#include "Fltk2Cube.h"
#include "Display2Cube.h"
#include "AllGPViewFunc.h"

using namespace std;
// fltk
extern fltkgui* myfltkgui;
fltk2Cube* myfltk2cubegui;
// vtk
extern vtkRenderWindow* gpvrenwin;
extern DisplayMolecule* mydisplay;
Display2Cube* mydisplay7;
// parameters
char* myfilename7A;
char* myfilename7B;
char* mypngfilename7;
char* myparfilename7;
int bounding_box7 = 1;
int NO_contour_lines7 = 3;
double opacity7 = 0.3;
double iso_low7 = -0.05;
double iso_high7 = 0.05;
double sca_low7 = -0.05;
double sca_high7 = 0.05;
int bscale7 = 30;
int hbscale7 = 30;
int rep7 = 0;
/*****************************************************************************
callback: load the fltk window
******************************************************************************/
void cube2_load_win_cb(Fl_Widget*, void*)
{
	myfilename7A = NULL;
	myfilename7B = NULL;
	bounding_box7 = 1;
	NO_contour_lines7 = 3;
	opacity7 = 0.3;
	iso_low7 = -0.05;
	iso_high7 = 0.05;
	sca_low7 = -0.05;
	sca_high7 = 0.05;
	bscale7 = 30;
	hbscale7 = 30;
	rep7 = 0;

	myfltkgui->setting_deactivate_mol_tab();
	//myfltkgui->deactivate_menu_item("Tools/Visualize a Pair of Cubes");
	//myfltkgui->deactivate_menu_item("Tools/Transition Density Matrix");
	//myfltkgui->deactivate_menu_item("Tools/View GPV-NonAdiabaticMD");
	//myfltkgui->deactivate_menu_item("File/Open a File");
	//myfltkgui->deactivate_menu_item("File/Save Single Screenshot");
	myfltkgui->setting_activate_groups(999);
	//delete mydisplay;
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);

	mydisplay->enable_off_axes_widget();
	delete mydisplay;
	mydisplay7 = new Display2Cube(gpvrenwin);


	myfltk2cubegui = new fltk2Cube();
	myfltk2cubegui->widget_reset(bounding_box7, NO_contour_lines7, opacity7, iso_low7, 
		iso_high7, sca_low7, sca_high7, bscale7, hbscale7, rep7);
	myfltk2cubegui->enable_off_tab();
}
/*****************************************************************************
callback: close the fltk window
******************************************************************************/
void cube2_close_win_cb(Fl_Widget*, void*)
{
	if (fl_ask("Do you really want to exit?"))
	{
		//myfltkgui->activate_menu_item("Tools/Visualize a Pair of Cubes");
		//myfltkgui->activate_menu_item("Tools/Transition Density Matrix");
		//myfltkgui->activate_menu_item("Tools/View GPV-NonAdiabaticMD");
		//myfltkgui->activate_menu_item("File/Open a File");
		//myfltkgui->activate_menu_item("File/Save Single Screenshot");
		myfltkgui->setting_activate_mol_tab();
		delete myfltk2cubegui;
		mydisplay = new DisplayMolecule(gpvrenwin, 0);
		mydisplay7->enable_off_axes_widget();
		delete mydisplay7;
	}
}
/*****************************************************************************
callback: load first cube
******************************************************************************/
void cube2_open_cubeA_cb(Fl_Widget*, void*)
{
	//fltk
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	myfilename7A = (char*)myfilechooser->filename();
	cout << "read " << myfilename7A << endl;
	if (fl_filename_match(myfilename7A, "*.cub") || fl_filename_match(myfilename7A, "*.cube"))
	{
		cout << "File type matchs *.cub or .cube" << endl;
		mydisplay7->resetL();
		mydisplay7->cubeA(myfilename7A);
		mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
			iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	}
	else
	{
		Fl::error("File type doesn't match!");
		return;
	}
	if (myfilename7A != NULL&&myfilename7B != NULL)
	{
		myfltk2cubegui->enable_on_tab();
	}
}
/*****************************************************************************
callback: load first cube
******************************************************************************/
void cube2_open_cubeB_cb(Fl_Widget*, void*)
{
	//fltk
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	myfilename7B = (char*)myfilechooser->filename();
	cout << "read " << myfilename7B << endl;
	if (fl_filename_match(myfilename7B, "*.cub") || fl_filename_match(myfilename7B, "*.cube"))
	{
		cout << "File type matchs *.cub or .cube" << endl;
		mydisplay7->resetR();
		mydisplay7->cubeB(myfilename7B);
		mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
			iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	}
	else
	{
		Fl::error("File type doesn't match!");
		return;
	}
	if (myfilename7A != NULL&&myfilename7B != NULL)
	{
		myfltk2cubegui->enable_on_tab();
	}
}
/*****************************************************************************
callback: bounding box
******************************************************************************/
void cube2_bounding_box_cb(Fl_Widget* mywid, void*)
{
	Fl_Check_Button* mybut = (Fl_Check_Button*)mywid;
	bounding_box7 = (int)mybut->value();
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
/*****************************************************************************
callback: representation
******************************************************************************/
void cube2_representation_cb(Fl_Widget* mywid, void*)
{
	Fl_Choice* mybut = (Fl_Choice*)mywid;
	rep7 = (int)mybut->value();
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
/*****************************************************************************
callback: Opacity
******************************************************************************/
void cube2_slider_opacity_cb(Fl_Widget* mywid, void*)
{
	Fl_Value_Slider* mysld = (Fl_Value_Slider*)mywid;
	opacity7 = (double)mysld->value();
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
/*****************************************************************************
callback: contour lines
******************************************************************************/
void cube2_slider_contourlines_cb(Fl_Widget* mywid, void*)
{
	Fl_Value_Slider* mysld = (Fl_Value_Slider*)mywid;
	NO_contour_lines7 = (int)mysld->value();
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
/*****************************************************************************
callback: Isosurface
******************************************************************************/
void cube2_slider_iso_low_cb(Fl_Widget* mywid, void*)
{
	Fl_Value_Slider* mysld = (Fl_Value_Slider*)mywid;
	iso_low7 = (double)mysld->value();
	if (iso_low7 >= iso_high7) iso_low7 = iso_high7;
	myfltk2cubegui->widget_reset(bounding_box7, NO_contour_lines7, opacity7, iso_low7,
		iso_high7, sca_low7, sca_high7, bscale7, hbscale7, rep7);
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
void cube2_slider_iso_high_cb(Fl_Widget* mywid, void*)
{
	Fl_Value_Slider* mysld = (Fl_Value_Slider*)mywid;
	iso_high7 = (double)mysld->value();
	if (iso_low7 >= iso_high7) iso_high7 = iso_low7;
	myfltk2cubegui->widget_reset(bounding_box7, NO_contour_lines7, opacity7, iso_low7,
		iso_high7, sca_low7, sca_high7, bscale7, hbscale7, rep7);
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
void cube2_slider_sca_low_cb(Fl_Widget* mywid, void*)
{
	Fl_Value_Slider* mysld = (Fl_Value_Slider*)mywid;
	sca_low7 = (double)mysld->value();
	if (sca_low7 >= sca_high7) sca_low7 = sca_high7;
	myfltk2cubegui->widget_reset(bounding_box7, NO_contour_lines7, opacity7, iso_low7,
		iso_high7, sca_low7, sca_high7, bscale7, hbscale7, rep7);
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
void cube2_slider_sca_high_cb(Fl_Widget* mywid, void*)
{
	Fl_Value_Slider* mysld = (Fl_Value_Slider*)mywid;
	sca_high7 = (double)mysld->value();
	if (sca_low7 >= sca_high7) sca_high7 = sca_low7;
	myfltk2cubegui->widget_reset(bounding_box7, NO_contour_lines7, opacity7, iso_low7,
		iso_high7, sca_low7, sca_high7, bscale7, hbscale7, rep7);
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
/*****************************************************************************
callback: Bond
******************************************************************************/
void cube2_slider_bscale_cb(Fl_Widget* mywid, void*)
{
	Fl_Value_Slider* mysld = (Fl_Value_Slider*)mywid;
	bscale7 = (int)mysld->value();
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
void cube2_slider_hbscale_cb(Fl_Widget* mywid, void*)
{
	Fl_Value_Slider* mysld = (Fl_Value_Slider*)mywid;
	hbscale7 = (int)mysld->value();
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}
/*****************************************************************************
Callback: Save the screenshot
******************************************************************************/
void cube2_screenshot_save_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("Untitled.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0) return;
	mypngfilename7 = (char*)mychooser->filename();
	if (!fl_filename_match(mypngfilename7, "*.png"))
	{
		string tmpstr = (string)mypngfilename7;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		mypngfilename7 = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mypngfilename7);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		mydisplay7->window2image(mypngfilename7);
	}
}
/*****************************************************************************
Callback: Background Color
******************************************************************************/
void cube2_vtkwin_background_cb(Fl_Widget*, void*)
{
	mydisplay7->background_color();
}
/*****************************************************************************
Callback: Save the parameters for molecular orbitals (cube)
******************************************************************************/
void cube2_save_parameter_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save");
	mychooser->directory(".");
	mychooser->preset_file("cube.2par");
	mychooser->filter("*.2par");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	myparfilename7 = (char*)mychooser->filename();
	if (!fl_filename_match(myparfilename7, "*.2par"))
	{
		string tmpstr = (string)myparfilename7;
		tmpstr.append(".2par");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		myparfilename7 = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(myparfilename7);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		ofstream out_data;
		out_data.open(myparfilename7);
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << setw(5) << bounding_box7 << setw(5) << rep7 << endl;
		out_data << setw(5) << NO_contour_lines7 << setw(16) << opacity7 << endl;
		out_data << setw(16) << iso_low7 << endl;
		out_data << setw(16) << iso_high7 << endl;
		out_data << setw(16) << sca_low7 << endl;
		out_data << setw(16) << sca_high7 << endl;
		out_data << setw(5) << bscale7 << setw(5) << hbscale7 << endl;
		out_data.close();
	}
}
/*****************************************************************************
Callback: Load the parameters for molecular orbitals. (cube)
******************************************************************************/
void cube2_load_parameter_cb(Fl_Widget*, void*)
{
	myparfilename7 = NULL;
	// fltk
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->filter("*.2par");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	myparfilename7 = (char*)myfilechooser->filename();
	{
		ifstream in_data;
		in_data.open(myparfilename7);
		in_data >> bounding_box7 >> rep7;
		in_data >> NO_contour_lines7 >> opacity7;
		in_data >> iso_low7;
		in_data >> iso_high7;
		in_data >> sca_low7;
		in_data >> sca_high7;
		in_data >> bscale7 >> hbscale7;
		in_data.close();
	}
	// fltk reset
	myfltk2cubegui->widget_reset(bounding_box7, NO_contour_lines7, opacity7, iso_low7,
		iso_high7, sca_low7, sca_high7, bscale7, hbscale7, rep7);
	// vtk
	mydisplay7->cubeA_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7, 
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
	mydisplay7->cubeB_par_set(bounding_box7, opacity7, NO_contour_lines7, iso_low7,
		iso_high7, sca_low7, sca_high7, hbscale7, bscale7, rep7);
}

#endif