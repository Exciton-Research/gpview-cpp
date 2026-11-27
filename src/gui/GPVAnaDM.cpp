/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "AllGPViewFunc.h"
#include "GenFunc.h"
#include "FltkAnaDM.h"
#include "AnaDensityMatrix.h"

using namespace std;
using namespace arma;

fltkanadensitymatrix* mydmanawin;
string dmoverlapfile = "";
string dmDMalphafile = "";
string dmDMbetafile = "";
string dmMOalphafile = "";
string dmMObetafile = "";
string dmDMfchkfile = "";
int dmoption = -1;
string dmDMoutfile = "";

/*****************************************************************************
Load the fltk window
******************************************************************************/
void dm_ana_load_cb(Fl_Widget* widget, void* data)
{
	cout << "This function will perform analysis based on Density Matrix." << endl;

	dmoverlapfile = "";
	dmDMalphafile = "";
	dmDMbetafile = "";
	dmMOalphafile = "";
	dmMObetafile = "";
	dmDMfchkfile = "";
	dmoption = -1;
	dmDMoutfile = "";

	mydmanawin = new fltkanadensitymatrix();
}
/*****************************************************************************
close fltk window
******************************************************************************/
void dm_ana_close_cb(Fl_Widget* widget, void* data)
{
	if (fl_ask("Do you really want to exit?"))
	{
		delete mydmanawin;
	}
}
/******************************************************************************
Load the overlap matrix
******************************************************************************/
void dm_ana_load_overlap_cb(Fl_Widget* widget, void* data)
{
	dmoverlapfile = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	dmoverlapfile = (string)myfilechooser->filename();
	cout << "Read " << dmoverlapfile << endl;
}
/******************************************************************************
Load alpha density matrix
******************************************************************************/
void dm_ana_load_DMalpha_cb(Fl_Widget* widget, void* data)
{
	dmDMalphafile = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	dmDMalphafile = (string)myfilechooser->filename();
	cout << "Read " << dmDMalphafile << endl;
}
/******************************************************************************
Load beta density matrix
******************************************************************************/
void dm_ana_load_DMbeta_cb(Fl_Widget* widget, void* data)
{
	dmDMbetafile = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	dmDMbetafile = (string)myfilechooser->filename();
	cout << "Read " << dmDMbetafile << endl;
}
/******************************************************************************
Load alpha density matrix
******************************************************************************/
void dm_ana_load_MOalpha_cb(Fl_Widget* widget, void* data)
{
	dmMOalphafile = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	dmMOalphafile = (string)myfilechooser->filename();
	cout << "Read " << dmMOalphafile << endl;
}
/******************************************************************************
Load beta density matrix
******************************************************************************/
void dm_ana_load_MObeta_cb(Fl_Widget* widget, void* data)
{
	dmMObetafile = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	dmMObetafile = (string)myfilechooser->filename();
	cout << "Read " << dmMObetafile << endl;
}
/******************************************************************************
Load fchk
******************************************************************************/
void dm_ana_load_DMfchk_cb(Fl_Widget* widget, void* data)
{
	dmDMfchkfile = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	dmDMfchkfile = (string)myfilechooser->filename();
	cout << "Read " << dmDMfchkfile << endl;
}
/******************************************************************************
The option
******************************************************************************/
void dm_ana_option_cb(Fl_Widget* widget, void* data)
{
	dmoption = -1;
	Fl_Choice* mywid = (Fl_Choice*)widget;
	dmoption = (int)mywid->value();
}
/******************************************************************************
Load save
******************************************************************************/
void dm_ana_save_dir_cb(Fl_Widget* widget, void* data)
{
	dmDMoutfile = "";
	// choose the file
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_DIRECTORY);
	mychooser->title("Save all files");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)
	{
		return;
	}
	dmDMoutfile = (string)mychooser->filename();
	cout << "Write " << dmDMoutfile << endl;
}
/******************************************************************************
begin to calculate
******************************************************************************/
void dm_ana_begin_cb(Fl_Widget* widget, void* data)
{
	if (dmDMfchkfile.size() < 2)
	{
		Fl::error("No fchk file loaded.");
		return;
	}
	if (dmDMoutfile.size() < 2)
	{
		vector<string> words;
		string outdir = "";

		splitsentence(dmDMfchkfile, words, "\\/");
		for (int i = 0; i <= words.size() - 2; i++)
		{
			outdir.append(words.at(i));
			outdir.append("/");
		}
		words.clear();
		dmDMoutfile = outdir;
		cout << "OutDir " << dmDMoutfile << endl;
	}

	anadensitymatrix myanadm;
	{
		if (dmoverlapfile.size() < 2)
		{
			Fl::error("No Overlap Matrix file loaded.");
			return;
		}
		myanadm.computeMayerBondOrder(dmoverlapfile, dmDMalphafile,
			dmDMbetafile, dmDMfchkfile, dmDMoutfile, dmoption);
	}
}

#endif