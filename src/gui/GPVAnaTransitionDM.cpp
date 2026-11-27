/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "AllGPViewFunc.h"
#include "GenFunc.h"
#include "FltkAnaTransitionDM.h"
#include "AnaDensityMatrix.h"

using namespace std;
using namespace arma;

fltkanatransitiondm* mytdmanawin;
string tdmoverlapfile = "";
string tdmfchkfile = "";
vector<string> tdmtdmfile;
string tdmanaoutfile = "";
int tdmoption = -1;
/*****************************************************************************
Load the fltk window
******************************************************************************/
void tdm_ana_load_cb(Fl_Widget* widget, void* data)
{
	cout << "This function will perform analysis based on Transition Density Matrix." << endl;

	tdmoverlapfile = "";
	tdmfchkfile = "";
	tdmtdmfile.clear();
	tdmanaoutfile = "";
	int tdmoption = -1;

	mytdmanawin = new fltkanatransitiondm();
}
/*****************************************************************************
close fltk window
******************************************************************************/
void tdm_ana_close_cb(Fl_Widget* widget, void* data)
{
	if (fl_ask("Do you really want to exit?"))
	{
		delete mytdmanawin;
	}
}
/******************************************************************************
Load the overlap matrix
******************************************************************************/
void tdm_ana_load_overlap_cb(Fl_Widget* widget, void* data)
{
	tdmoverlapfile = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	tdmoverlapfile = (string)myfilechooser->filename();
	cout << "Read " << tdmoverlapfile << endl;
}
/******************************************************************************
Load the fchk file
******************************************************************************/
void tdm_ana_load_fchk_cb(Fl_Widget* widget, void* data)
{
	tdmfchkfile = "";

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	tdmfchkfile = (string)myfilechooser->filename();
	cout << "Read " << tdmfchkfile << endl;
}
/******************************************************************************
Load the transition density matrix
******************************************************************************/
void tdm_ana_load_tdm_cb(Fl_Widget* widget, void* data)
{
	tdmtdmfile.clear();

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_MULTI_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	for (int i = 0; i <= myfilechooser->count() - 1; i++)
	{
		tdmtdmfile.push_back((string)myfilechooser->filename(i));
		cout << "Read " << tdmtdmfile.at(i) << endl;
	}
	if (tdmtdmfile.at(0).size() > 2 && tdmanaoutfile.size() < 2)
	{
		vector<string> words;
		string outdir = "";

		splitsentence(tdmtdmfile.at(0), words, "\\/");
		for (int i = 0; i <= words.size() - 2; i++)
		{
			outdir.append(words.at(i));
			outdir.append("/");
		}
		words.clear();
		tdmanaoutfile = outdir;
	}
	cout << "OutDir " << tdmanaoutfile << endl;
}
/******************************************************************************
The option
******************************************************************************/
void tdm_ana_option_cb(Fl_Widget* widget, void* data)
{
	tdmoption = -1;
	Fl_Choice* mywid = (Fl_Choice*)widget;
	tdmoption = (int)mywid->value();
}
/******************************************************************************
Load the rwf dumped file
******************************************************************************/
void tdm_ana_save_dir_cb(Fl_Widget* widget, void* data)
{
	tdmanaoutfile = "";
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
	tdmanaoutfile = (string)mychooser->filename();
	cout << "Write " << tdmanaoutfile << endl;
}
/******************************************************************************
begin to extract
******************************************************************************/
void tdm_ana_begin_cb(Fl_Widget* widget, void* data)
{
	if (tdmoption == -1)
	{
		return;
	}
	anadensitymatrix myana;
	if (tdmoption == 0)
	{
		if (tdmoverlapfile.size() < 2)
		{
			Fl::error("No Overlap Matrix file loaded.");
			return;
		}
		if (tdmfchkfile.size() < 2)
		{
			Fl::error("No fchk file loaded.");
			return;
		}
		if (tdmtdmfile.size() == 0)
		{
			Fl::error("No TDM file loaded.");
			return;
		}
		for (int i = 0; i <= tdmtdmfile.size() - 1; i++)
		{
			myana.getChargeTransferNumberMatrix(tdmtdmfile.at(i), tdmfchkfile, tdmoverlapfile, tdmanaoutfile, tdmoption);
		}
	}
	if (tdmoption == 1)
	{
		if (tdmfchkfile.size() < 2)
		{
			Fl::error("No fchk file loaded.");
			return;
		}
		if (tdmtdmfile.size() == 0)
		{
			Fl::error("No TDM file loaded.");
			return;
		}
		for (int i = 0; i <= tdmtdmfile.size() - 1; i++)
		{
			myana.getSimplifiedTDM(tdmtdmfile.at(i), tdmfchkfile, tdmanaoutfile, tdmoption);
		}
	}
	if (tdmoption == 2)
	{
		if (tdmfchkfile.size() < 2)
		{
			Fl::error("No fchk file loaded.");
			return;
		}
		if (tdmtdmfile.size() == 0)
		{
			Fl::error("No TDM file loaded.");
			return;
		}
		for (int i = 0; i <= tdmtdmfile.size() - 1; i++)
		{
			myana.getSimplifiedTDM(tdmtdmfile.at(i), tdmfchkfile, tdmanaoutfile, tdmoption);
		}
	}
}

#endif