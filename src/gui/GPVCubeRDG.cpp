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
#include "FltkDensityAnaRDG.h"
#include "AllGPViewFunc.h"

using namespace std;
// fltk
//extern fltkgui* myfltkgui;
fltkDensityAnalysisRDG* myflwin6;
// vtk
string mycubfilename6, mycubfilename6a, mycubsavefilename6;
// parameter
vector<double> center6;
vector<int> atn6;
vector<double> charge6, xx6, yy6, zz6;
vector<double> IX6, IY6, IZ6;
vector<double> gridscalar6;
vector<string> keywords6;
vector<int> griddim6;
int natoms6;
int iflag6;
int N1sign6;
int NMOs6;
vector<double> center6a;
vector<int> atn6a;
vector<double> charge6a, xx6a, yy6a, zz6a;
vector<double> IX6a, IY6a, IZ6a;
vector<double> gridscalar6a;
vector<string> keywords6a;
vector<int> griddim6a;
int natoms6a;
int iflag6a;
int N1sign6a;
int NMOs6a;
int convertoption6 = -1;
/*****************************************************************************
callback: load the fltk window
******************************************************************************/
void RDG_cube_load_cb(Fl_Widget* widget, void* data)
{
	myflwin6 = new fltkDensityAnalysisRDG();

	cout << "Calculate the Reduced Density Gradient." << endl;
	cout << "Reference: P. Wu, R. Chaudret, X. Hu, W. Yang, J. Chem. Theory Comput., 9(5), 2013." << endl;
}
/*****************************************************************************
callback: close the fltk window
******************************************************************************/
void RDG_cube_close_cb(Fl_Widget* widget, void* data)
{
	if (fl_ask("Do you really want to exit?"))
	{
		delete myflwin6;
	}
}
/*****************************************************************************
callback: open the first cube file.
******************************************************************************/
void RDG_cube1_open_file_cb(Fl_Widget*, void*)
{
	convertoption6 = -1;
	mycubfilename6 = "";
	myflwin6->win_reset(convertoption6);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->filter("*.cub*");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycubfilename6 = myfilechooser->filename();

	load_molecule_density_RDG1();
	delete myfilechooser;
}
/*****************************************************************************
callback: open the second cube file.
******************************************************************************/
void RDG_cube2_open_file_cb(Fl_Widget*, void*)
{
	convertoption6 = -1;
	mycubfilename6a = "";
	myflwin6->win_reset(convertoption6);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->filter("*.cub*");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycubfilename6a = myfilechooser->filename();

	load_molecule_density_RDG2();
	delete myfilechooser;
}
/*****************************************************************************
callback: save the cube file.
******************************************************************************/
void RDG_cube_save_file_cb(Fl_Widget*, void*)
{
	mycubsavefilename6 = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	myfilechooser->title("Save a file");
	myfilechooser->directory(".");
	myfilechooser->preset_file("RDG.cub");
	myfilechooser->filter("*.cub");
	myfilechooser->show();
	if (myfilechooser->count() == 0)	return;
	mycubsavefilename6 = myfilechooser->filename();

	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mycubsavefilename6.c_str());
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		save_molecule_density_RDG();
	}

	delete myfilechooser;
}
/*****************************************************************************
Load 1st cube file
******************************************************************************/
void load_molecule_density_RDG1()
{
	if (fl_filename_match(mycubfilename6.c_str(), "*.cub") || fl_filename_match(mycubfilename6.c_str(), "*.cube"))
	{
		ReadGaussianCube* mygausscube = new ReadGaussianCube();

		mygausscube->LoadFile(mycubfilename6);
		mygausscube->GetMolecule(atn6, charge6, xx6, yy6, zz6);
		mygausscube->GetCenter(center6);
		mygausscube->GetGridNumberPoints(griddim6);
		mygausscube->GetIncreasement(IX6, IY6, IZ6);
		mygausscube->GetOribital(1, gridscalar6);
		iflag6 = mygausscube->GetIflag();
		natoms6 = mygausscube->GetNumberofAtoms();
		N1sign6 = mygausscube->GetN1sign();
		mygausscube->GetKeyWords(keywords6);
		NMOs6 = mygausscube->GetNumberofOrbitals();

		delete mygausscube;
	}
	else
	{
		Fl::error("File type doesn't match!");
		return;
	}
}
/*****************************************************************************
Load 2nd cube file
******************************************************************************/
void load_molecule_density_RDG2()
{
	if (fl_filename_match(mycubfilename6a.c_str(), "*.cub") || fl_filename_match(mycubfilename6a.c_str(), "*.cube"))
	{
		ReadGaussianCube* mygausscube = new ReadGaussianCube();

		mygausscube->LoadFile(mycubfilename6a);
		mygausscube->GetMolecule(atn6a, charge6a, xx6a, yy6a, zz6a);
		mygausscube->GetCenter(center6a);
		mygausscube->GetGridNumberPoints(griddim6a);
		mygausscube->GetIncreasement(IX6a, IY6a, IZ6a);
		mygausscube->GetOribital(1, gridscalar6a);
		iflag6a = mygausscube->GetIflag();
		natoms6a = mygausscube->GetNumberofAtoms();
		N1sign6a = mygausscube->GetN1sign();
		mygausscube->GetKeyWords(keywords6a);
		NMOs6a = mygausscube->GetNumberofOrbitals();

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
void save_molecule_density_RDG()
{
	if (natoms6 != natoms6a || griddim6.at(0) != griddim6a.at(0)
		|| griddim6.at(1) != griddim6a.at(1) || griddim6.at(2) != griddim6a.at(2))
	{
		Fl::error("Numbers of Grid Points are different!");
		return;
	}
	WriteGaussianCube* mywritegcube = new WriteGaussianCube();

	mywritegcube->atn = atn6;
	mywritegcube->center = center6;
	mywritegcube->charge = charge6;
	mywritegcube->FileName = mycubsavefilename6;
	mywritegcube->griddim = griddim6;
	mywritegcube->N1sign = N1sign6;
	mywritegcube->iflag = iflag6;
	mywritegcube->IX = IX6;
	mywritegcube->IY = IY6;
	mywritegcube->IZ = IZ6;
	mywritegcube->keywords = keywords6;
	mywritegcube->natoms = natoms6;
	mywritegcube->NMOs = NMOs6;
	mywritegcube->outputinform = "GPView Density Analysis";
	mywritegcube->xx = xx6;
	mywritegcube->yy = yy6;
	mywritegcube->zz = zz6;
	mywritegcube->WriteCubeNCIRDGFile(gridscalar6, gridscalar6a);

	delete mywritegcube;
}
/*****************************************************************************
Change option.
******************************************************************************/
void RDG_cube_convet_option_setting_cb(Fl_Widget* widget, void* data)
{
	Fl_Choice* mychose = (Fl_Choice*)widget;
	convertoption6 = (int)mychose->value();
}

#endif