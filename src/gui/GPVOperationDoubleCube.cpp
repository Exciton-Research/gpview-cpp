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
#include "FltkDensityAnaDouble.h"
#include "AllGPViewFunc.h"

using namespace std;
// fltk
//extern fltkgui* myfltkgui;
fltkDensityAnalysisDouble* myflwin5;
// vtk
string mycubfilename5, mycubfilename5a, mycubsavefilename5;
// parameter
vector<double> center5;
vector<int> atn5;
vector<double> charge5, xx5, yy5, zz5;
vector<double> IX5, IY5, IZ5;
vector<double> gridscalar5;
vector<string> keywords5;
vector<int> griddim5;
int natoms5;
int iflag5;
int N1sign5;
int NMOs5;
vector<double> center5a;
vector<int> atn5a;
vector<double> charge5a, xx5a, yy5a, zz5a;
vector<double> IX5a, IY5a, IZ5a;
vector<double> gridscalar5a;
vector<string> keywords5a;
vector<int> griddim5a;
int natoms5a;
int iflag5a;
int N1sign5a;
int NMOs5a;
// para
int convertoption5 = -1;
/*****************************************************************************
Load the fltk window
******************************************************************************/
void double_cube_load_cb(Fl_Widget* widget, void* data)
{
	//myfltkgui->deactivate_menu_item("Tools/Density Analysis (Cube)/Double Cubes");
	myflwin5 = new fltkDensityAnalysisDouble();
}
/*****************************************************************************
Load the fltk window
******************************************************************************/
void double_cube_close_cb(Fl_Widget* widget, void* data)
{
	if (fl_ask("Do you really want to exit?"))
	{
		//myfltkgui->activate_menu_item("Tools/Density Analysis (Cube)/Double Cubes");
		delete myflwin5;
	}
}
/*****************************************************************************
Open the first cube file.
******************************************************************************/
void double_cube1_open_file_cb(Fl_Widget*, void*)
{
	convertoption5 = -1;
	mycubfilename5 = "";
	myflwin5->win_reset(convertoption5);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->filter("*.cub*");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycubfilename5 = myfilechooser->filename();

	load_molecule_density_double1();
	delete myfilechooser;
}
/*****************************************************************************
Open the second cube file.
******************************************************************************/
void double_cube2_open_file_cb(Fl_Widget*, void*)
{
	convertoption5 = -1;
	mycubfilename5a = "";
	myflwin5->win_reset(convertoption5);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->filter("*.cub*");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycubfilename5a = myfilechooser->filename();

	load_molecule_density_double2();
	delete myfilechooser;
}
/*****************************************************************************
Save the cube file.
******************************************************************************/
void double_cube_save_file_cb(Fl_Widget*, void*)
{
	mycubsavefilename5 = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	myfilechooser->title("Save a file");
	myfilechooser->directory(".");
	myfilechooser->preset_file("new.cub");
	myfilechooser->filter("*.cub");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycubsavefilename5 = myfilechooser->filename();

	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mycubsavefilename5.c_str());
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		save_molecule_density_double();
	}

	delete myfilechooser;
}
/*****************************************************************************
Load a cube file
******************************************************************************/
void load_molecule_density_double1()
{
	if (fl_filename_match(mycubfilename5.c_str(), "*.cub*"))
	{
		ReadGaussianCube* mygausscube = new ReadGaussianCube();

		mygausscube->LoadFile(mycubfilename5);
		mygausscube->GetMolecule(atn5, charge5, xx5, yy5, zz5);
		mygausscube->GetCenter(center5);
		mygausscube->GetGridNumberPoints(griddim5);
		mygausscube->GetIncreasement(IX5, IY5, IZ5);
		mygausscube->GetOribital(1, gridscalar5);
		iflag5 = mygausscube->GetIflag();
		natoms5 = mygausscube->GetNumberofAtoms();
		N1sign5 = mygausscube->GetN1sign();
		mygausscube->GetKeyWords(keywords5);
		NMOs5 = mygausscube->GetNumberofOrbitals();

		delete mygausscube;
	}
	else
	{
		Fl::error("File type doesn't match!");
		return;
	}
}
/*****************************************************************************
Load a cube file
******************************************************************************/
void load_molecule_density_double2()
{
	if (fl_filename_match(mycubfilename5a.c_str(), "*.cub*"))
	{
		ReadGaussianCube* mygausscube = new ReadGaussianCube();

		mygausscube->LoadFile(mycubfilename5a);
		mygausscube->GetMolecule(atn5a, charge5a, xx5a, yy5a, zz5a);
		mygausscube->GetCenter(center5a);
		mygausscube->GetGridNumberPoints(griddim5a);
		mygausscube->GetIncreasement(IX5a, IY5a, IZ5a);
		mygausscube->GetOribital(1, gridscalar5a);
		iflag5a = mygausscube->GetIflag();
		natoms5a = mygausscube->GetNumberofAtoms();
		N1sign5a = mygausscube->GetN1sign();
		mygausscube->GetKeyWords(keywords5a);
		NMOs5a = mygausscube->GetNumberofOrbitals();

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
void save_molecule_density_double()
{
	if (natoms5 != natoms5a || griddim5.at(0) != griddim5a.at(0)
		|| griddim5.at(1) != griddim5a.at(1) || griddim5.at(2) != griddim5a.at(2))
	{
		Fl::error("Numbers of Grid Points are different!");
		return;
	}
	WriteGaussianCube* mywritegcube = new WriteGaussianCube();

	mywritegcube->atn = atn5;
	mywritegcube->center = center5;
	mywritegcube->charge = charge5;
	mywritegcube->FileName = mycubsavefilename5;
	mywritegcube->griddim = griddim5;
	mywritegcube->N1sign = N1sign5;
	mywritegcube->iflag = iflag5;
	mywritegcube->IX = IX5;
	mywritegcube->IY = IY5;
	mywritegcube->IZ = IZ5;
	mywritegcube->keywords = keywords5;
	mywritegcube->natoms = natoms5;
	mywritegcube->NMOs = NMOs5;
	mywritegcube->outputinform = "GPView Density Analysis";
	mywritegcube->xx = xx5;
	mywritegcube->yy = yy5;
	mywritegcube->zz = zz5;
	mywritegcube->WriteOperaCubesFile(convertoption5, gridscalar5, gridscalar5a);

	delete mywritegcube;
}
/*****************************************************************************
Change option.
******************************************************************************/
void double_cube_convet_option_setting_cb(Fl_Widget* widget, void* data)
{
	Fl_Choice* mychose = (Fl_Choice*)widget;
	convertoption5 = (int)mychose->value();
}

#endif