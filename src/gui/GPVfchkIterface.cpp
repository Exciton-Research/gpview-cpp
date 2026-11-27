/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "GenFunc.h"
#include "AllGPViewFunc.h"
#include "ReadG09fchk.h"
#include "FltkfchkInterface.h"
#include "MainGUI.h"

using namespace std;
using namespace arma;

extern fltkgui* myfltkgui;
interfacefchk* myfltkfchk;

string fchkintfchkfile = "";
string fchkintlogfile = "";
int fchkintoption = -1;
int fchkintmethodoption = 0;
string fchkintoutdir = "";
string fchkmtcoefile = "";
string fchkmteigenfile = "";
/*****************************************************************************
Load the fltk window
******************************************************************************/
void fchk_int_load_cb(Fl_Widget* widget, void* data)
{
	cout << "Begin to work with fchk file." << endl;

	fchkintfchkfile = "";
	fchkintlogfile = "";
	fchkintoption = -1;
	fchkintoutdir = "";
	fchkmtcoefile = "";
	fchkmteigenfile = "";
	fchkintmethodoption = 0;

	//myfltkgui->setting_deactivate_mol_tab();
	myfltkgui->setting_activate_groups(999);

	myfltkfchk = new interfacefchk();
}
/*****************************************************************************
callback: close the fltk window
******************************************************************************/
void fchk_int_close_cb(Fl_Widget*, void*)
{
	if (fl_ask("Do you really want to exit?"))
	{
		//myfltkgui->setting_activate_mol_tab();
		delete myfltkfchk;
	}
}
/******************************************************************************
Load the fchk file
******************************************************************************/
void fchk_int_load_fchk_cb(Fl_Widget* widget, void* data)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	fchkintfchkfile = (string)myfilechooser->filename();
	if (!fl_filename_match(fchkintfchkfile.c_str(), "*.fchk") && !fl_filename_match(fchkintfchkfile.c_str(), "*.fch"))
	{
		Fl::error("You need to choose a .fchk file.");
		return;
	}
	if (fchkintfchkfile.size() > 2 && fchkintoutdir.size() < 2)
	{
		vector<string> words;
		string outdir = "";

		splitsentence(fchkintfchkfile, words, "\\/");
		for (int i = 0; i <= words.size() - 2; i++)
		{
			outdir.append(words.at(i));
			outdir.append("/");
		}
		words.clear();
		fchkintoutdir = outdir;
		cout << "Output Dir: " << fchkintoutdir << endl;
	}
	cout << "Read " << fchkintfchkfile << endl;
}
/******************************************************************************
Load the fchk file
******************************************************************************/
void fchk_int_load_log_cb(Fl_Widget* widget, void* data)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	fchkintlogfile = (string)myfilechooser->filename();
	if (!fl_filename_match(fchkintlogfile.c_str(), "*.out") && !fl_filename_match(fchkintlogfile.c_str(), "*.log"))
	{
		Fl::error("You need to choose a .log or .out file.");
		return;
	}
	if (fchkintlogfile.size() > 2 && fchkintoutdir.size() < 2)
	{
		vector<string> words;
		string outdir = "";

		splitsentence(fchkintlogfile, words, "\\/");
		for (int i = 0; i <= words.size() - 2; i++)
		{
			outdir.append(words.at(i));
			outdir.append("/");
		}
		words.clear();
		fchkintoutdir = outdir;
		cout << "Output Dir: " << fchkintoutdir << endl;
	}
	cout << "Read " << fchkintlogfile << endl;
	
}
/******************************************************************************
load mtcoe
******************************************************************************/
void fchk_int_load_mtcoe_cb(Fl_Widget* widget, void* data)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	fchkmtcoefile = (string)myfilechooser->filename();
	cout << "Read " << fchkmtcoefile << endl;
}
/******************************************************************************
load mt eigen
******************************************************************************/
void fchk_int_load_mteigen_cb(Fl_Widget* widget, void* data)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	fchkmteigenfile = (string)myfilechooser->filename();
	cout << "Read " << fchkmteigenfile << endl;
}
/******************************************************************************
Save
******************************************************************************/
void fchk_int_save_dir_cb(Fl_Widget* widget, void* data)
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
	fchkintoutdir = (char*)mychooser->filename();
	cout << "Output Dir: " << fchkintoutdir << endl;
}
/******************************************************************************
The method option
******************************************************************************/
void fchk_int_method_option_cb(Fl_Widget* widget, void* data)
{
	Fl_Choice* mywid = (Fl_Choice*)widget;
	fchkintmethodoption = (int)mywid->value();
}
/******************************************************************************
The option
******************************************************************************/
void fchk_int_option_cb(Fl_Widget* widget, void* data)
{
	Fl_Choice* mywid = (Fl_Choice*)widget;
	fchkintoption = (int)mywid->value();
}
/******************************************************************************
The option
******************************************************************************/
void fchk_int_begin_cb(Fl_Widget*, void*)
{
	if (fchkintoption == -1)
	{
		return;
	}
	if (fchkintfchkfile.size() < 2)
	{
		Fl::error("fchk file needed.");
		return;
	}
	if (fchkintoutdir.size() < 2)
	{
		Fl::error("Please choose output directory.");
		return;
	}
	readg09fchk myread;
	if (fchkintoption == 0)
	{
		myread.CurrentCoordinates2xyz(fchkintfchkfile, fchkintoutdir);
	}
	if (fchkintoption == 1)
	{
		myread.CurrentCoordinates2gjf(fchkintfchkfile, fchkintoutdir);
	}
	if (fchkintoption == 2)
	{
		myread.WriteMullikenCharges(fchkintfchkfile, fchkintoutdir);
	}
	if (fchkintoption == 3)
	{
		if (fchkintmethodoption == 0 || fchkintmethodoption == 2)
		{
			myread.fchk2wfxRestrictClosedShell(fchkintfchkfile, fchkintoutdir);
		}
		if (fchkintmethodoption == 1)
		{
			myread.fchk2wfxUnrestrictClosedShell(fchkintfchkfile, fchkintoutdir);
		}
	}
	if (fchkintoption == 4)
	{
		if (fchkmtcoefile.size() < 2)
		{
			Fl::error("The matrix will set to identity matrix.");
		}
		if (fchkmteigenfile.size() < 2)
		{
			Fl::error("Eigenvalues will set to zero.\n");
		}
		int nbasis = myread.getNumber_of_basis_functions(fchkintfchkfile);
		cout << "Number of Basis Functions " << nbasis << endl;

		mat LL = eye(nbasis, nbasis);
		vec s_eigen = zeros(nbasis);
		LL.load(fchkmtcoefile.c_str(), raw_ascii);
		s_eigen.load(fchkmteigenfile.c_str(), raw_ascii);
		if (nbasis*nbasis != LL.size())
		{
			Fl::error("The size of transformation matrix is not correct.");
			return;
		}
		if (fchkintmethodoption == 0)
		{
			myread.ntofchk2wfx(fchkintfchkfile, fchkintoutdir, "fchktrans", LL, s_eigen, "USO");
		}
		if (fchkintmethodoption == 1)
		{
			cout << "Can not complete." << endl;
		}
	}
	if (fchkintoption == 5)
	{
		if (fchkintlogfile.size() < 2)
		{
			Fl::error("NO g09 log file found.");
			return;
		}
		if (fchkintmethodoption == 0)
		{
			myread.computentoRCS(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
		if (fchkintmethodoption == 1)
		{
			myread.computentoURCS(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
	}
	if (fchkintoption == 6)
	{
		if (fchkintlogfile.size() < 2)
		{
			Fl::error("NO g09 log file found.");
			return;
		}
		if (fchkintmethodoption == 0)
		{
			myread.computeNO(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
		if (fchkintmethodoption == 1)
		{
			cout << "Can not complete." << endl;
		}
	}
	if (fchkintoption == 7)
	{
		if (fchkintlogfile.size() < 2)
		{
			Fl::error("NO g09 log file found.");
			return;
		}
		if (fchkintmethodoption == 0)
		{
			myread.computeNDO(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
		if (fchkintmethodoption == 1)
		{
			cout << "Can not complete." << endl;
		}
	}
	if (fchkintoption == 8)
	{
		if (fchkintmethodoption == 0)
		{
			myread.NTOvecconvert(fchkintfchkfile, fchkintoutdir);
		}
		if (fchkintmethodoption == 1)
		{
			myread.NTOvecconvertURCS(fchkintfchkfile, fchkintoutdir);
		}
	}
	if (fchkintoption == 9)
	{
		if (fchkintlogfile.size() < 2)
		{
			Fl::error("NO g09 log file found.");
			return;
		}
		if (fchkintmethodoption == 0)
		{
			myread.computerhoNO(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
		if (fchkintmethodoption == 1)
		{
			myread.computerhoNOURCS(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
		
	}
	if (fchkintoption == 10)
	{
		if (fchkintlogfile.size() < 2)
		{
			Fl::error("NO g09 log file found.");
			return;
		}
		if (fchkintmethodoption == 0)
		{
			myread.computerhoNDO(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
		if (fchkintmethodoption == 1)
		{
			myread.computerhoNDOURCS(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
	}
	if (fchkintoption == 11)
	{
		if (fchkintlogfile.size() < 2)
		{
			Fl::error("NO g09 log file found.");
			return;
		}
		if (fchkintmethodoption == 0)
		{
			myread.computeNTObyTDMAO(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
		if (fchkintmethodoption == 1)
		{
			myread.computeNTObyTDMAOURCS(fchkintfchkfile, fchkintlogfile, fchkintoutdir);
		}
	}
	cout << "Completed." << endl;
}


#endif