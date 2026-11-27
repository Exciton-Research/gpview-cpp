/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "FltkImage2AVI.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltkimage2avi::fltkimage2avi()
{
	mywin = new Fl_Double_Window(320, 200, "DM");
	//mywin->position(30, 300);
	mywin->callback(img2avi_close_cb);

	//mywin->add(box1);
	//mywin->add(box2);
	//mywin->add(box3);
	//mywin->add(box4);

	but_open_image->callback(img2avi_load_img_cb);
	mywin->add(but_open_image);

	input_framerate->callback(img2avi_frate_cb);
	mywin->add(input_framerate);

	choice_quality->callback(img2avi_quality_cb);
	choice_quality->add("Coarse");
	choice_quality->add("Medium");
	choice_quality->add("Fine");
	mywin->add(choice_quality);

	but_save_avi->callback(img2avi_save_video_cb);
	mywin->add(but_save_avi);

	mywin->show();
}
/******************************************************************************
destructer
******************************************************************************/
fltkimage2avi::~fltkimage2avi()
{
	mywin->hide();
}
/******************************************************************************
settings
******************************************************************************/
void fltkimage2avi::reset_para(int frate, int quality)
{
	choice_quality->value(quality);
	input_framerate->value(frate);

	input_framerate->redraw();
	choice_quality->redraw();
}

#endif