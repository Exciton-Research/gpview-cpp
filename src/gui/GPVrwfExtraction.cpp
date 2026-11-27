/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "GenFunc.h"
#include "ReadG09log.h"
#include "ReadG09rwf.h"
#include "AllGPViewFunc.h"
#include "FltkrwfExtraction.h"

using namespace std;
using namespace arma;

fltkrwfextraction* myflrwfwin;
string rwflogfilename = "";
string rwfrwffilename = "";
string rwfoutdirname = "";
int rwfoption = 0;
/*****************************************************************************
Load the fltk window
******************************************************************************/
void rwf_extract_load_cb(Fl_Widget* widget, void* data)
{
	cout << "-----> Function: G09 rwf file Extraction" << endl;
	cout << "Command for dumping an G09 rwf file (example):" << endl;
	cout << "    rwfdump filename.rwf outfile.txt 633R" << endl;
	cout << "Check the gaussian website for more details." << endl;
	
	rwflogfilename = "";
	rwfrwffilename = "";
	rwfoutdirname = "";
	rwfoption = 0;

	myflrwfwin = new fltkrwfextraction();
}
/*****************************************************************************
close fltk window
******************************************************************************/
void rwf_extract_close_cb(Fl_Widget* widget, void* data)
{
	if (fl_ask("Do you really want to exit?"))
	{
		delete myflrwfwin;
	}
}
/******************************************************************************
Load the log file
******************************************************************************/
void rwf_extract_load_log_cb(Fl_Widget* widget, void* data)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	rwflogfilename = (string)myfilechooser->filename();
	if (!fl_filename_match(rwflogfilename.c_str(), "*.log"))
	{
		Fl::error("You need to choose a .log file.");
		return;
	}
	if (rwflogfilename.size() > 2 && rwfoutdirname.size() < 2)
	{
		vector<string> words;
		string outdir = "";

		splitsentence(rwflogfilename, words, "\\/");
		for (int i = 0; i <= words.size() - 2; i++)
		{
			outdir.append(words.at(i));
			outdir.append("/");
		}
		words.clear();
		rwfoutdirname = outdir;
	}
	cout << "Read " << rwflogfilename << endl;
	cout << "Output Dir: " << rwfoutdirname << endl;
}
/******************************************************************************
The option
******************************************************************************/
void rwf_extract_option_cb(Fl_Widget* widget, void* data)
{
	Fl_Choice* mywid = (Fl_Choice*)widget;
	switch ((int)mywid->value())
	{
	case 0:
		rwfoption = 514;
		break;
	case 1:
		rwfoption = 522;
		break;
	case 2:
		rwfoption = 524;
		break;
	case 3:
		rwfoption = 526;
		break;
	case 4:
		rwfoption = 528;
		break;
	case 5:
		rwfoption = 530;
		break;
	case 6:
		rwfoption = 532;
		break;
	case 7:
		rwfoption = 534;
		break;
	case 8:
		rwfoption = 536;
		break;
	case 9:
		rwfoption = 538;
		break;
	case 10:
		rwfoption = 571;
		break;
	case 11:
		rwfoption = 633;
		break;
	case 12:
		rwfoption = 635;
		break;
	default:
		rwfoption = 514;
		break;
	}
	cout << "You are goint to extract " << rwfoption << endl;
}
/******************************************************************************
Load the rwf dumped file
******************************************************************************/
void rwf_extract_load_rwf_cb(Fl_Widget* widget, void* data)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	rwfrwffilename = (string)myfilechooser->filename();
	cout << rwfrwffilename << endl;
	if (rwfrwffilename.size() > 2 && rwfoutdirname.size() < 2)
	{
		vector<string> words;
		string outdir = "";

		splitsentence(rwfrwffilename, words, "\\/");
		for (int i = 0; i <= words.size() - 2; i++)
		{
			outdir.append(words.at(i));
			outdir.append("/");
		}
		words.clear();
		rwfoutdirname = outdir;
		cout << "Output Dir: " << rwfoutdirname << endl;
	}
}
/******************************************************************************
Load save dir
******************************************************************************/
void rwf_extract_save_dir_cb(Fl_Widget* widget, void* data)
{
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
	rwfoutdirname = (char*)mychooser->filename();
	cout << rwfoutdirname << endl;
}
/******************************************************************************
begin to extract
******************************************************************************/
void rwf_extract_begin_cb(Fl_Widget* widget, void* data)
{
	if (rwflogfilename.size() < 2)
	{
		Fl::error("No log file specified.");
		return;
	}
	if (rwfrwffilename.size() < 2)
	{
		Fl::error("No rwf file specified.");
		return;
	}
	if (rwfoutdirname.size() < 2)
	{
		Fl::error("No output directory.");
		return;
	}
	if (rwfoption == 0)
	{
		Fl::error("Please choose which link you want to extract.");
		return;
	}
	// begin to extract
	readg09log myreadlog;
	myreadlog.g09logpathfile = rwflogfilename;
	myreadlog.g09_set();
	cout << "Number of Atoms = " << myreadlog.getNumberofAtoms() << endl;
	cout << "Number of Basis Functions = " << myreadlog.getNumofBasisFunctions() << endl;

	readg09rwf myreadrwf;
	myreadrwf.setup(rwfoutdirname, rwfrwffilename, myreadlog.getNumofBasisFunctions());
	
	if (rwfoption == 633)
	{
		cout << "Number of Excited States = " << myreadlog.getNumberofExcitedStates() << endl;
		myreadrwf.get001(myreadlog.getNumberofExcitedStates());
		return;
	}
	if (rwfoption == 514 || rwfoption == 528 || rwfoption == 530 || 
		rwfoption == 532 || rwfoption == 534 || rwfoption == 536 || 
		rwfoption == 538 || rwfoption == 571 || rwfoption == 655 || 
		rwfoption == 659)
	{
		myreadrwf.get002(rwfoption);
		return;
	}
	if (rwfoption == 524 || rwfoption == 526)
	{
		myreadrwf.get003(rwfoption);
		return;
	}
	if (rwfoption == 522)
	{
		myreadrwf.get004();
		return;
	}
	if (rwfoption == 635)
	{
		vector<int> para;
		myreadlog.get635Parameters(para);
		int mseek = para.at(10);
		int noa = para.at(6);
		int nob = para.at(7);
		int nva = para.at(8);
		int nvb = para.at(9);

		myreadrwf.get005(mseek, noa, nob, nva, nvb);
		return;
	}
}

#endif