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
	cout << "This function will convert the selected images to an Ogg Theora movie." << endl;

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
void img2avi_load_img_cb(Fl_Widget*, void*)
{
    Fl_Native_File_Chooser chooser;
    chooser.type(Fl_Native_File_Chooser::BROWSE_MULTI_FILE);
    chooser.title("Choose movie frames");
    chooser.filter("Images\t*.{png,jpg,jpeg,bmp,tif,tiff,pnm}");
    if (chooser.show() != 0 || chooser.count() == 0)
        return;
    vector<string> files;
    for (int i = 0; i < chooser.count(); ++i)
        files.emplace_back(chooser.filename(i));
    string extension = files.front().substr(files.front().find_last_of('.') + 1);
    transform(extension.begin(), extension.end(), extension.begin(),
        [](unsigned char c) { return static_cast<char>(tolower(c)); });
    if (extension == "jpeg") extension = "jpg";
    if (extension == "tiff") extension = "tif";
    if (extension != "png" && extension != "jpg" && extension != "bmp" &&
        extension != "tif" && extension != "pnm") {
        fl_alert("Unsupported image format.");
        return;
    }
    myimg2avifilenames = std::move(files);
    myimg2avitype = extension;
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
void img2avi_save_video_cb(Fl_Widget*, void*)
{
    if (myimg2avifilenames.empty()) {
        fl_alert("Select movie frames first.");
        return;
    }
    Fl_Native_File_Chooser chooser;
    chooser.type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
    chooser.title("Save Ogg Theora movie");
    chooser.preset_file("GPView.ogv");
    chooser.filter("Ogg Theora movie\t*.ogv");
    chooser.options(Fl_Native_File_Chooser::SAVEAS_CONFIRM);
    if (chooser.show() != 0 || chooser.count() == 0)
        return;
    string filename = chooser.filename();
    if (filename.size() < 4 || filename.substr(filename.size() - 4) != ".ogv")
        filename += ".ogv";
    try {
        image2avi writer;
        writer.img2avi1(myimg2avifilenames, filename, myimg2avitype,
            myimg2avifrate, myimg2aviquality);
    } catch (const std::exception& error) {
        fl_alert("%s", error.what());
    }
}
#endif
