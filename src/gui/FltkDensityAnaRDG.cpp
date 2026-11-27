/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "FltkDensityAnaRDG.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltkDensityAnalysisRDG::fltkDensityAnalysisRDG()
{
	mywin = new Fl_Double_Window(300, 200, "Reduced Density Gradient");
	mywin->callback(RDG_cube_close_cb);

	mywin->add(box1);
	mywin->add(box2);
	mywin->add(box3);

	but_open1->callback(RDG_cube1_open_file_cb);
	mywin->add(but_open1);

	but_open2->callback(RDG_cube2_open_file_cb);
	mywin->add(but_open2);

	but_save->callback(RDG_cube_save_file_cb);
	mywin->add(but_save);

	choice_option->add("Reduced Density Gradient");
	choice_option->callback(RDG_cube_convet_option_setting_cb);
	mywin->add(choice_option);

	mywin->show();
}
/******************************************************************************
Destructor
******************************************************************************/
fltkDensityAnalysisRDG::~fltkDensityAnalysisRDG()
{
	delete mywin;
}
/******************************************************************************
Reset
******************************************************************************/
void fltkDensityAnalysisRDG::win_reset(int option)
{
	choice_option->value(option);
}

#endif