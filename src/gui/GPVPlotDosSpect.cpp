/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "AllGPViewFunc.h"
#include "ChartPlot.h"
#include "MainGUI.h"
#include "fltkPlotDosSpect.h"

using namespace std;
// fltk
//extern fltkgui* myfltkgui;
fltkplotdosspect* pldsfltk;
// vtk scatter plot
vtkContextView* pldosview;
chartplot* pldosplot;
vtkContextView* plspectview;
chartplot* plspectplot;
// parameter
char* mydsdosfilename;
char* mydsspectfilename;
char* mydsdospngfile;
char* mydsspectpngfile;
double dossigma = 0.01;
double spectsigma = 0.01;
int lzoptdos = 0;
int lzoptspect = 0;
int spectnormcho = 0;
int dosnormcho = 0;
/******************************************************************************
Load the windows
******************************************************************************/
void plds_load_win_cb(Fl_Widget*, void*)
{
	//myfltkgui->deactivate_menu_item("Tools/Plot DOS and Spectrum");
	//myfltkgui->deactivate_menu_item("Tools/Visualize a Pair of Cubes");
	//myfltkgui->deactivate_menu_item("Tools/Transition Density Matrix");
	//myfltkgui->deactivate_menu_item("Tools/View GPV-NonAdiabaticMD");
	//myfltkgui->deactivate_menu_item("File/Open a File");
	//myfltkgui->deactivate_menu_item("File/Save Single Screenshot");

	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);

	pldsfltk = new fltkplotdosspect();

	pldosview = vtkContextView::New();
	pldosplot = new chartplot(pldosview);
	plspectview = vtkContextView::New();
	plspectplot = new chartplot(plspectview);

	cout << "Plot Density of States and Spectrum." << endl;
}
/*****************************************************************************
callback: close the panel
******************************************************************************/
void plds_close_win_cb(Fl_Widget*, void*)
{
	if (fl_ask("Do you really want to exit?"))
	{
		//myfltkgui->activate_menu_item("Tools/Visualize a Pair of Cubes");
		//myfltkgui->activate_menu_item("Tools/Transition Density Matrix");
		//myfltkgui->activate_menu_item("Tools/View GPV-NonAdiabaticMD");
		//myfltkgui->activate_menu_item("File/Open a File");
		//myfltkgui->activate_menu_item("File/Save Single Screenshot");
		//myfltkgui->activate_menu_item("Tools/Plot DOS and Spectrum");

		pldosview->Delete();
		plspectview->Delete();
		delete pldosplot;
		delete plspectplot;
		delete pldsfltk;
	}
}
/*****************************************************************************
Callback: load dos
******************************************************************************/
void plds_load_dos_cb(Fl_Widget*, void*)
{
	dossigma = 0.01;
	lzoptdos = 0;
	dosnormcho = 0;
	
	delete pldosplot;
	pldosplot = new chartplot(pldosview);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	mydsdosfilename = (char*)myfilechooser->filename();
	cout << "read " << mydsdosfilename << endl;

	pldsfltk->reset_dos_widget(1, dossigma);
	pldosplot->plotdos(mydsdosfilename);
}
/*****************************************************************************
Callback: load spect
******************************************************************************/
void plds_load_spect_cb(Fl_Widget*, void*)
{
	spectsigma = 0.01;
	lzoptspect = 0;
	spectnormcho = 0;

	delete plspectplot;
	plspectplot = new chartplot(plspectview);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	mydsspectfilename = (char*)myfilechooser->filename();
	cout << "read " << mydsspectfilename << endl;

	pldsfltk->reset_spect_widget(1, spectsigma);
	plspectplot->plotspectrum(mydsspectfilename);
}
/*****************************************************************************
Callback: dos legend
******************************************************************************/
void plds_dos_showlegend_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	if (pldosplot != NULL) pldosplot->showlegend((int)tmpwidget->value());
}
/*****************************************************************************
Callback: spectrum legend
******************************************************************************/
void plds_spect_showlegend_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	if (plspectplot != NULL) plspectplot->showlegend((int)tmpwidget->value());
}
/*****************************************************************************
Callback: dos lorentzian
******************************************************************************/
void plds_dos_lorentzian_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	lzoptdos = tmpwidget->value();
	if (pldosplot != NULL) pldosplot->replotdos(mydsdosfilename, dossigma, lzoptdos, dosnormcho);
}
/*****************************************************************************
Callback: spectrum lorentzian
******************************************************************************/
void plds_spect_lorentzian_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	lzoptspect = tmpwidget->value();
	if (plspectplot != NULL) plspectplot->replotspectrum(mydsspectfilename, 
		spectsigma, lzoptspect, spectnormcho);
}
/*****************************************************************************
Callback: spectrum normalization
******************************************************************************/
void plds_spect_norm_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	spectnormcho = tmpwidget->value();
	if (plspectplot != NULL) plspectplot->replotspectrum(mydsspectfilename,
		spectsigma, lzoptspect, spectnormcho);
}
/*****************************************************************************
Callback: dos normalization
******************************************************************************/
void plds_dos_norm_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	dosnormcho = tmpwidget->value();
	if (pldosplot != NULL) pldosplot->replotdos(mydsdosfilename, dossigma, lzoptdos, dosnormcho);
}
/*****************************************************************************
input dos sigma
******************************************************************************/
void plds_dos_sigma_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Input* tmpwidget = (Fl_Value_Input*)mywidget;
	dossigma = abs(tmpwidget->value());

	if(pldosplot != NULL) pldosplot->replotdos(mydsdosfilename, dossigma, lzoptdos, dosnormcho);
}
/*****************************************************************************
input spect sigma
******************************************************************************/
void plds_spect_sigma_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Input* tmpwidget = (Fl_Value_Input*)mywidget;
	spectsigma = abs(tmpwidget->value());

	if (plspectplot != NULL) plspectplot->replotspectrum(mydsspectfilename, 
		spectsigma, lzoptspect, spectnormcho);
}
/*****************************************************************************
Callback: save dos png
******************************************************************************/
void plds_save_png_dos_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("dos.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	mydsdospngfile = (char*)mychooser->filename();
	if (!fl_filename_match(mydsdospngfile, "*.png"))
	{
		string tmpstr = (string)mydsdospngfile;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		mydsdospngfile = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mydsdospngfile);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		if (pldosplot != NULL)
		{
			pldosplot->gpv_cp_save_png(mydsdospngfile); // Write .png
		}
	}
}
/*****************************************************************************
Callback: save spect png
******************************************************************************/
void plds_save_png_spect_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("spectrum.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	mydsspectpngfile = (char*)mychooser->filename();
	if (!fl_filename_match(mydsspectpngfile, "*.png"))
	{
		string tmpstr = (string)mydsspectpngfile;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		mydsspectpngfile = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mydsspectpngfile);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		if (plspectplot != NULL)
		{
			plspectplot->gpv_cp_save_png(mydsspectpngfile); // Write .png
		}
	}
}

#endif