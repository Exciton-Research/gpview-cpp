/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "AllGPViewFunc.h"
#include "GenFunc.h"
#include "FltkImage2AVI.h"
#include "Image2AVI.h"

using namespace std;

fltkimage2avi* myimg2aviwin;
int myimg2avifrate = 20;
int myimg2aviquality = 2;
vector<string> myimg2avifilenames;
string myimg2avivideofile = "";
string myimg2avitype;
/*****************************************************************************
Load the fltk window
******************************************************************************/
void img2avi_load_cb(Fl_Widget* widget, void* data)
{
	cout << "This function will convert all images to an avi video." << endl;

	myimg2avifrate = 20;
	myimg2aviquality = 2;
	myimg2avifilenames.clear();
	myimg2avivideofile = "";

	myimg2aviwin = new fltkimage2avi();
	myimg2aviwin->reset_para(myimg2avifrate, myimg2aviquality);
}
/*****************************************************************************
close fltk window
******************************************************************************/
void img2avi_close_cb(Fl_Widget* widget, void* data)
{
	if (fl_ask("Do you really want to exit?"))
	{
		delete myimg2aviwin;
	}
}
/******************************************************************************
Load the transition density matrix
******************************************************************************/
void img2avi_load_img_cb(Fl_Widget* widget, void* data)
{
	myimg2avifilenames.clear();

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_MULTI_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	for (int i = 0; i <= myfilechooser->count() - 1; i++)
	{
		myimg2avifilenames.push_back((string)myfilechooser->filename(i));
		//cout << "Read " << myimg2avifilenames.at(i) << endl;
	}
	if (myimg2avifilenames.at(0).size() > 2)
	{
		vector<string> words;
		string outdir = "";

		splitsentence(myimg2avifilenames.at(0), words, "\\/.");
		if (words.at(words.size() - 1) == "bmp" || words.at(words.size() - 1) == "BMP") myimg2avitype = "bmp";
		if (words.at(words.size() - 1) == "png" || words.at(words.size() - 1) == "PNG") myimg2avitype = "png";
		if (words.at(words.size() - 1) == "jpeg" || words.at(words.size() - 1) == "JPEG") myimg2avitype = "jpg";
		if (words.at(words.size() - 1) == "pnm" || words.at(words.size() - 1) == "PNM") myimg2avitype = "pnm";
		if (words.at(words.size() - 1) == "tif" || words.at(words.size() - 1) == "TIF") myimg2avitype = "tif";
	}
	if (myimg2avitype.size() < 2)
	{
		Fl::error("File type doesn't support!");
		return;
	}
}
/******************************************************************************
save quality
******************************************************************************/
void img2avi_quality_cb(Fl_Widget* widget, void* data)
{
	Fl_Choice* mywid = (Fl_Choice*)widget;
	myimg2aviquality = (int)mywid->value();
}
/******************************************************************************
save video
******************************************************************************/
void img2avi_frate_cb(Fl_Widget* widget, void* data)
{
	Fl_Value_Input* mywid = (Fl_Value_Input*)widget;
	myimg2avifrate = (int)mywid->value();
}
/******************************************************************************
save video
******************************************************************************/
void img2avi_save_video_cb(Fl_Widget* widget, void* data)
{
	myimg2avivideofile = "";

	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save");
	mychooser->directory(".");
	mychooser->preset_file("video.avi");
	mychooser->filter("*.par");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)
	{
		return;
	}
	myimg2avivideofile = (char*)mychooser->filename();
	if (!fl_filename_match(myimg2avivideofile.c_str(), "*.avi"))
	{
		string tmpstr = (string)myimg2avivideofile;
		tmpstr.append(".par");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		myimg2avivideofile = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(myimg2avivideofile.c_str());
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?"))
		{
			tmplb = 1;
		}
	}
	in_data.close();

	if (tmplb == 1 && myimg2avifilenames.size() > 0)
	{
		image2avi* myimg2avi = new image2avi();
		myimg2avi->img2avi1(myimg2avifilenames, myimg2avivideofile, myimg2avitype, myimg2avifrate, myimg2aviquality);
	}
}

#endif