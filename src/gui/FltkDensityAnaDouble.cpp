/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "FltkDensityAnaDouble.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltkDensityAnalysisDouble::fltkDensityAnalysisDouble()
{
	mywin = new Fl_Double_Window(300, 150, "Density Analysis Cube Single");
	mywin->callback(double_cube_close_cb);

	mywin->add(box1);
	mywin->add(box2);
	mywin->add(box3);

	but_open1->callback(double_cube1_open_file_cb);
	mywin->add(but_open1);

	but_open2->callback(double_cube2_open_file_cb);
	mywin->add(but_open2);

	but_save->callback(double_cube_save_file_cb);
	mywin->add(but_save);

	choice_option->add("cube1 - cube2");
	choice_option->add("cube1 + cube2");
	choice_option->callback(double_cube_convet_option_setting_cb);
	mywin->add(choice_option);

	mywin->show();
}
/******************************************************************************
Destructor
******************************************************************************/
fltkDensityAnalysisDouble::~fltkDensityAnalysisDouble()
{
	delete mywin;
}
/******************************************************************************
Reset
******************************************************************************/
void fltkDensityAnalysisDouble::win_reset(int option)
{
	choice_option->value(option);
}

#endif