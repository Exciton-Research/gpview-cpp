/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "GenFunc.h"
#include "AllGPViewFunc.h"
#include "ReadG09wfx.h"
#include "FltkG09wfx.h"
#include "MainGUI.h"

using namespace std;
extern fltkgui* myfltkgui;
interfacewfx* myfltkwfx;

string wfxintwfxfile = "";
int wfxintoptionmethod = 0;
int wfxintoption = -1;
int wfxintoptionorb = -1;
int wfxintoptionden = -1;
int wfxcubquality = 2;
string wfxintoutdir = "";
/*****************************************************************************
Load the fltk window
******************************************************************************/
void wfx_int_load_cb(Fl_Widget* widget, void* data)
{
	cout << "Begin to work with wfx file." << endl;

	wfxintwfxfile = "";
	wfxintoption = -1;
	wfxintoptionmethod = 0;
	wfxintoptionorb = -1;
	wfxintoutdir = "";
	wfxcubquality = 2;
	wfxintoptionden = -1;

	//myfltkgui->setting_deactivate_mol_tab();
	myfltkgui->setting_activate_groups(999);

	myfltkwfx = new interfacewfx();
}
/*****************************************************************************
callback: close the fltk window
******************************************************************************/
void wfx_int_close_cb(Fl_Widget*, void*)
{
	if (fl_ask("Do you really want to exit?"))
	{
		//myfltkgui->setting_activate_mol_tab();
		delete myfltkwfx;
	}
}
/******************************************************************************
Load the wfx file
******************************************************************************/
void wfx_int_load_wfx_cb(Fl_Widget* widget, void* data)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	wfxintwfxfile = (string)myfilechooser->filename();
	if (!fl_filename_match(wfxintwfxfile.c_str(), "*.wfx"))
	{
		Fl::error("You need to choose a .wfx file.");
		return;
	}
	if (wfxintwfxfile.size() > 2 && wfxintoutdir.size() < 2)
	{
		vector<string> words;
		string outdir = "";

		splitsentence(wfxintwfxfile, words, "\\/");
		for (int i = 0; i <= words.size() - 2; i++)
		{
			outdir.append(words.at(i));
			outdir.append("/");
		}
		words.clear();
		wfxintoutdir = outdir;
	}
	cout << "Read " << wfxintwfxfile << endl;
	cout << "Output Dir: " << wfxintoutdir << endl;

	int norbs;
	readg09wfx myread;
	norbs = myread.getNumber_of_Occupied_Molecular_Orbitals(wfxintwfxfile);
	myfltkwfx->set_choice_orbital(norbs);
}
/******************************************************************************
Save
******************************************************************************/
void wfx_int_save_dir_cb(Fl_Widget* widget, void* data)
{
	// choose the file
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_DIRECTORY);
	mychooser->title("Save all files");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)
	{
		Fl::error("No directory selected.");
		return;
	}
	wfxintoutdir = (char*)mychooser->filename();
	cout << "Output Dir: " << wfxintoutdir << endl;
}
/******************************************************************************
The option
******************************************************************************/
void wfx_int_option_method_cb(Fl_Widget* widget, void* data)
{
	wfxintoptionmethod = 0;
	Fl_Choice* mywid = (Fl_Choice*)widget;
	wfxintoptionmethod = (int)mywid->value();
}
/******************************************************************************
The option
******************************************************************************/
void wfx_int_option_cb(Fl_Widget* widget, void* data)
{
	wfxintoption = -1;
	Fl_Choice* mywid = (Fl_Choice*)widget;
	wfxintoption = (int)mywid->value();
}
/******************************************************************************
The option
******************************************************************************/
void wfx_int_option_orbital_cb(Fl_Widget* widget, void* data)
{
	wfxintoptionorb = -1;
	Fl_Choice* mywid = (Fl_Choice*)widget;
	wfxintoptionorb = (int)mywid->value();
}
/******************************************************************************
The option
******************************************************************************/
void wfx_int_option_density_cb(Fl_Widget* widget, void* data)
{
	Fl_Choice* mywid = (Fl_Choice*)widget;
	wfxintoptionden = (int)mywid->value();
}
/******************************************************************************
The option
******************************************************************************/
void wfx_int_option_quality_cb(Fl_Widget* widget, void* data)
{
	wfxcubquality = 2;
	Fl_Choice* mywid = (Fl_Choice*)widget;
	wfxcubquality = (int)mywid->value();
}
/******************************************************************************
The option
******************************************************************************/
void wfx_int_begin_cb(Fl_Widget*, void*)
{
	if (wfxintoption == -1)
	{
		return;
	}
	if (wfxintoptionden == -1)
	{
		wfxintoptionden = 0; // default total density.
	}
	if (wfxintwfxfile.size() < 2)
	{
		Fl::error("wfx file needed.");
		return;
	}
	if (wfxintoutdir.size() < 2)
	{
		Fl::error("Please choose output directory.");
		return;
	}
	readg09wfx myread;
	vector<double> veccoe;
	if (wfxintoption == 0)
	{
		myread.Coordinates2xyz(wfxintwfxfile, wfxintoutdir);
	}
	if (wfxintoption == 1)
	{
		myread.Coordinates2gjf(wfxintwfxfile, wfxintoutdir);
	}
	// cube file generation.
	if (wfxintoption == 0 || wfxintoption == 1 || wfxintoption == -1) return;
	int nbasis = myread.getNumber_of_Occupied_Molecular_Orbitals(wfxintwfxfile);
	myread.getMolecular_Orbital_Primitive_Coefficients(wfxintwfxfile, veccoe, wfxintoptionmethod);
	myread.quality = wfxcubquality;
	if (wfxintoption == 2) // orbitals
	{
		if (wfxintoptionorb == -1)
		{
			wfxintoptionorb = 1;
		}
		if (wfxintoptionmethod == 0) // rcs
		{
			if (wfxintoptionorb == 0) // all
			{
				for (int i = 1; i <= myread.getNumber_of_Occupied_Molecular_Orbitals(wfxintwfxfile); i++)
				{
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, i, veccoe);
				}
			}
			if (wfxintoptionorb == 1) // homo-lumo
			{
				int homo = myread.getNumber_of_Alpha_Electrons(wfxintwfxfile);
				if (homo + 3 >= myread.getNumber_of_Occupied_Molecular_Orbitals(wfxintwfxfile))
				{
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
				}
				else
				{
					cout << "HOMO = " << homo << endl;
					cout << "LUMO = " << homo + 1 << endl;
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo + 1, veccoe);
				}
			}
			if (wfxintoptionorb == 2) // homo-2 lumo+2
			{
				int homo = myread.getNumber_of_Alpha_Electrons(wfxintwfxfile);
				if (homo + 3 >= myread.getNumber_of_Occupied_Molecular_Orbitals(wfxintwfxfile))
				{
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
				}
				else
				{
					cout << "HOMO = " << homo << endl;
					cout << "LUMO = " << homo + 1 << endl;
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo - 2, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo - 1, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo + 1, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo + 2, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo + 3, veccoe);
				}
			}
			if (wfxintoptionorb >= 3) // specified
			{
				myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, wfxintoptionorb - 2, veccoe);
			}
		}
		if (wfxintoptionmethod == 1) // urcs
		{
			if (wfxintoptionorb == 0) // All
			{
				for (int i = 1; i <= myread.getNumber_of_Occupied_Molecular_Orbitals(wfxintwfxfile); i++)
				{
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, i, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + i, veccoe);
				}
			}
			if (wfxintoptionorb == 1) // home-lumo
			{
				int homo = myread.getNumber_of_Alpha_Electrons(wfxintwfxfile);
				if (homo + 3 >= myread.getNumber_of_Occupied_Molecular_Orbitals(wfxintwfxfile))
				{
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo + nbasis, veccoe);
				}
				else
				{
					cout << "HOMO = " << homo << endl;
					cout << "LUMO = " << homo + 1 << endl;
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo + 1, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + homo, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + homo + 1, veccoe);
				}
			}
			if (wfxintoptionorb == 2) // home-2 ~ lumo + 2
			{
				int homo = myread.getNumber_of_Alpha_Electrons(wfxintwfxfile);
				if (homo + 3 >= myread.getNumber_of_Occupied_Molecular_Orbitals(wfxintwfxfile))
				{
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + homo, veccoe);
				}
				else
				{
					cout << "HOMO = " << homo << endl;
					cout << "LUMO = " << homo + 1 << endl;
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo - 2, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo - 1, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo + 1, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo + 2, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, homo + 3, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + homo - 2, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + homo - 1, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + homo, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + homo + 1, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + homo + 2, veccoe);
					myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + homo + 3, veccoe);
				}
			}
			if (wfxintoptionorb >= 3) // specified
			{
				myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, wfxintoptionorb - 2, veccoe);
				myread.wfx2orbcube(wfxintwfxfile, wfxintoutdir, nbasis + wfxintoptionorb - 2, veccoe);
			}
		}
	}

	if (wfxintoption == 3) // scf density
	{
		if (wfxintoptionden == 0) // Total
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2totaldensitycube(wfxintwfxfile, wfxintoutdir, veccoe, "SCF");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 2, "SCF");
			}
		}
		if (wfxintoptionden == 1) // Alpha
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0, "SCF");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0, "SCF");
			}
		}
		if (wfxintoptionden == 2) // Beta
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0, "SCF");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 1, "SCF");
			}
		}
		if (wfxintoptionden == 3) // Spin
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 3, "SCF");// spin
			}
		}
	}
	if (wfxintoption == 4) // hole-particle transition denisity 1-nto
	{
		if (wfxintoptionden == 0) // Total
		{
			if (wfxintoptionmethod == 0)
			{
				int homo = myread.getNumber_of_Alpha_Electrons(wfxintwfxfile);
				cout << "HOMO = " << homo << endl;
				cout << "LUMO = " << homo + 1 << endl;
				myread.wfx2NTOHoleParticledensitycube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
				myread.wfx2NTOHoleParticledensitycube(wfxintwfxfile, wfxintoutdir, homo + 1, veccoe);
				myread.wfx2NTOTransitiondensitycube(wfxintwfxfile, wfxintoutdir, homo, veccoe);
			}
			if (wfxintoptionmethod == 1)
			{
				int homo = myread.getNumber_of_Alpha_Electrons(wfxintwfxfile);
				cout << "Alpha HOMO = " << homo << endl;
				cout << "Alpha LUMO = " << homo + 1 << endl;
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "hole", "total", "single", veccoe);
				homo = myread.getNumber_of_Beta_Electrons(wfxintwfxfile);
				cout << "Beta HOMO = " << homo << endl;
				cout << "Beta LUMO = " << homo + 1 << endl;
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "particle", "total", "single", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "transition", "total", "single", veccoe);
			}
		}
		if (wfxintoptionden == 1) // Alpha
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "hole", "alpha", "single", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "particle", "alpha", "single", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "transition", "alpha", "single", veccoe);
			}
		}
		if (wfxintoptionden == 2) // Beta
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "hole", "beta", "single", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "particle", "beta", "single", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "transition", "beta", "single", veccoe);
			}
		}
		if (wfxintoptionden == 3) // Spin
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "hole", "spin", "single", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "particle", "spin", "single", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "transition", "spin", "single", veccoe);
			}
		}
	}
	if (wfxintoption == 5) // hole-particle, transition
	{
		if (wfxintoptionden == 0) // Total
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2NTOHoleParticledensityFullcube(wfxintwfxfile, wfxintoutdir, 0, veccoe);
				myread.wfx2NTOHoleParticledensityFullcube(wfxintwfxfile, wfxintoutdir, 1, veccoe);
				myread.wfx2NTOTransitiondensityFullcube(wfxintwfxfile, wfxintoutdir, veccoe);
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "hole", "total", "full", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "particle", "total", "full", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "transition", "total", "full", veccoe);
			}
		}
		if (wfxintoptionden == 1) // Alpha
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "hole", "alpha", "full", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "particle", "alpha", "full", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "transition", "alpha", "full", veccoe);
			}
		}
		if (wfxintoptionden == 2) // Beta
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "hole", "beta", "full", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "particle", "beta", "full", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "transition", "beta", "full", veccoe);
			}
		}
		if (wfxintoptionden == 3) // Spin
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "hole", "spin", "full", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "particle", "spin", "full", veccoe);
				myread.wfx2NTOHoleParticledensityalphabetatotalspin(wfxintwfxfile, wfxintoutdir, "transition", "spin", "full", veccoe);
			}
		}
	}
	if (wfxintoption == 6) // detachment attachment
	{
		if (wfxintoptionden == 0) // Total
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2NDOAttDetdensitycube(wfxintwfxfile, wfxintoutdir, 0, veccoe);
				myread.wfx2NDOAttDetdensitycube(wfxintwfxfile, wfxintoutdir, 1, veccoe);
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NDOAttDetdensitycubealphabetatotalspin(wfxintwfxfile, wfxintoutdir, "att", "total", veccoe);
				myread.wfx2NDOAttDetdensitycubealphabetatotalspin(wfxintwfxfile, wfxintoutdir, "det", "total", veccoe);
			}
		}
		if (wfxintoptionden == 1) // Alpha
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NDOAttDetdensitycubealphabetatotalspin(wfxintwfxfile, wfxintoutdir, "att", "alpha", veccoe);
				myread.wfx2NDOAttDetdensitycubealphabetatotalspin(wfxintwfxfile, wfxintoutdir, "det", "alpha", veccoe);
			}
		}
		if (wfxintoptionden == 2) // Beta
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NDOAttDetdensitycubealphabetatotalspin(wfxintwfxfile, wfxintoutdir, "att", "beta", veccoe);
				myread.wfx2NDOAttDetdensitycubealphabetatotalspin(wfxintwfxfile, wfxintoutdir, "det", "beta", veccoe);
			}
		}
		if (wfxintoptionden == 3) // Spin
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2NDOAttDetdensitycubealphabetatotalspin(wfxintwfxfile, wfxintoutdir, "att", "spin", veccoe);
				myread.wfx2NDOAttDetdensitycubealphabetatotalspin(wfxintwfxfile, wfxintoutdir, "det", "spin", veccoe);
			}
		}
	}
	if (wfxintoption == 7) // CI density
	{
		if (wfxintoptionden == 0) // Total
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2totaldensitycube(wfxintwfxfile, wfxintoutdir, veccoe, "CI");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 2, "CI");
			}
		}
		if (wfxintoptionden == 1) // Alpha
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0, "CI");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0, "CI");
			}
		}
		if (wfxintoptionden == 2) // Beta
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0, "CI");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 1, "CI");
			}
		}
		if (wfxintoptionden == 3) // Spin
		{
			if (wfxintoptionmethod == 0)
			{
				Fl::error("Can not complete!");
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2totaldensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 3, "CI");// spin
			}
		}
	}
	if (wfxintoption == 8) // Gradient Norm
	{
		if (wfxintoptionden == 0) // Total
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2Gradientdensity(wfxintwfxfile, wfxintoutdir, veccoe);
			}
			if (wfxintoptionmethod == 1)
			{
				cout << "Use alpha" << endl;
				myread.wfx2gradientnormdensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0);
			}
		}
		if (wfxintoptionden == 1) // Alpha
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2gradientnormdensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0);
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2gradientnormdensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0);
			}
		}
		if (wfxintoptionden == 2) // Beta
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2gradientnormdensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0);
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2gradientnormdensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 1);
			}
		}
		if (wfxintoptionden == 3) // Spin
		{
			cout << "cannot complete!" << endl;
		}
	}
	if (wfxintoption == 9) // Laplacian
	{

		if (wfxintoptionden == 0) // Total
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2Laplaciandensity(wfxintwfxfile, wfxintoutdir, veccoe);
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2Laplaciandensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 2);
			}
		}
		if (wfxintoptionden == 1) // Alpha
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2Laplaciandensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0);
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2Laplaciandensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0);
			}
		}
		if (wfxintoptionden == 2) // Beta
		{
			if (wfxintoptionmethod == 0)
			{
				myread.wfx2Laplaciandensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 0);
			}
			if (wfxintoptionmethod == 1)
			{
				myread.wfx2Laplaciandensityalphabetacube(wfxintwfxfile, wfxintoutdir, veccoe, 1);
			}
		}
		if (wfxintoptionden == 3) // Spin
		{
			cout << "cannot complete!" << endl;
		}
	}
	cout << "Completed." << endl;
	veccoe.clear();
}

#endif