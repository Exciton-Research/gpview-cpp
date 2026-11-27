/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "header.h"
#include "GenFunc.h"
#include "MainGUI.h"
#include "ReadG09Cube.h"
#include "WriteG09Cube.h"
#include "FltkDensityAnaSingle.h"
#include "AllGPViewFunc.h"

using namespace std;
// fltk
//extern fltkgui* myfltkgui;
fltkDensityAnalysisSingle* myflwin4;
// parameter
string mycubfilename4, mycubsavefilename4;
vector<double> center4;
vector<int> atn4;
vector<double> charge4, xx4, yy4, zz4;
vector<double> IX4, IY4, IZ4;
vector<double> gridscalar4;
vector<string> keywords4;
vector<int> griddim4;
int natoms4;
int iflag4;
int N1sign4;
int NMOs4;
int convertoption4 = -1;
double scalefactor = 1.0;
/*****************************************************************************
Load the fltk window
******************************************************************************/
void single_cube_load_cb(Fl_Widget* widget, void* data)
{
	//myfltkgui->deactivate_menu_item("Tools/Density Analysis (Cube)/Single Cube");
	myflwin4 = new fltkDensityAnalysisSingle();
	myflwin4->HideScaleFactor();
}
/*****************************************************************************
Load the fltk window
******************************************************************************/
void single_cube_close_cb(Fl_Widget* widget, void* data)
{
	if (fl_ask("Do you really want to exit?"))
	{
		//myfltkgui->activate_menu_item("Tools/Density Analysis (Cube)/Single Cube");
		delete myflwin4;
	}
}
/*****************************************************************************
Open a cube file.
******************************************************************************/
void single_cube_open_file_cb(Fl_Widget*, void*)
{
	scalefactor = 1.0;
	convertoption4 = -1;
	mycubfilename4 = "";
	myflwin4->win_reset(convertoption4);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->filter("*.cub*");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycubfilename4 = myfilechooser->filename();
	load_molecule_density();
	delete myfilechooser;
}
/*****************************************************************************
Save the cube file.
******************************************************************************/
void single_cube_save_file_cb(Fl_Widget*, void*)
{
	mycubfilename4 = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	myfilechooser->title("Save a file");
	myfilechooser->directory(".");
	myfilechooser->preset_file("new.cub");
	myfilechooser->filter("*.cub");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycubsavefilename4 = myfilechooser->filename();

	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mycubsavefilename4.c_str());
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		save_molecule_density();
	}

	delete myfilechooser;
}
/*****************************************************************************
Load a cube file
******************************************************************************/
void load_molecule_density()
{
	if (fl_filename_match(mycubfilename4.c_str(), "*.cub*"))
	{
		ReadGaussianCube* mygausscube = new ReadGaussianCube();

		mygausscube->LoadFile(mycubfilename4);
		mygausscube->GetMolecule(atn4, charge4, xx4, yy4, zz4);
		mygausscube->GetCenter(center4);
		mygausscube->GetGridNumberPoints(griddim4);
		mygausscube->GetIncreasement(IX4, IY4, IZ4);
		mygausscube->GetOribital(1, gridscalar4);
		iflag4 = mygausscube->GetIflag();
		natoms4 = mygausscube->GetNumberofAtoms();
		N1sign4 = mygausscube->GetN1sign();
		mygausscube->GetKeyWords(keywords4);
		NMOs4 = mygausscube->GetNumberofOrbitals();

		delete mygausscube;
	}
	else
	{
		Fl::error("File type doesn't match!");
		return;
	}
}
/*****************************************************************************
Write a new cube file
******************************************************************************/
void save_molecule_density()
{
	WriteGaussianCube* mywritegcube = new WriteGaussianCube();

	mywritegcube->atn = atn4;
	mywritegcube->center = center4;
	mywritegcube->charge = charge4;
	mywritegcube->FileName = mycubsavefilename4;
	mywritegcube->griddim = griddim4;
	mywritegcube->N1sign = N1sign4;
	mywritegcube->iflag = iflag4;
	mywritegcube->IX = IX4;
	mywritegcube->IY = IY4;
	mywritegcube->IZ = IZ4;
	mywritegcube->keywords = keywords4;
	mywritegcube->natoms = natoms4;
	mywritegcube->NMOs = NMOs4;
	mywritegcube->outputinform = "GPView Density Analysis";
	mywritegcube->xx = xx4;
	mywritegcube->yy = yy4;
	mywritegcube->zz = zz4;
	mywritegcube->WriteCubeFile(convertoption4, gridscalar4, scalefactor);

	delete mywritegcube;
}
/*****************************************************************************
Change option.
******************************************************************************/
void single_cube_convet_option_setting_cb(Fl_Widget* widget, void* data)
{
	Fl_Choice* mychose = (Fl_Choice*)widget;
	convertoption4 = (int)mychose->value();
	if (convertoption4 == 3)
	{
		myflwin4->ShowScaleFactor();
	}
	else
	{
		myflwin4->HideScaleFactor();
	}
}
/*****************************************************************************
Scale Factor
******************************************************************************/
void single_cube_scale_factor_cb(Fl_Widget* widget, void* data)
{
	Fl_Value_Input* myinput = (Fl_Value_Input*)widget;
	scalefactor = (double)myinput->value();
}

#endif