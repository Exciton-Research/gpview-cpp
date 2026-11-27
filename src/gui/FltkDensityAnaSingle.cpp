/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "FltkDensityAnaSingle.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltkDensityAnalysisSingle::fltkDensityAnalysisSingle()
{
	mywin = new Fl_Double_Window(300, 150, "Density Analysis Cube Single");
	mywin->callback(single_cube_close_cb);

	mywin->add(box1);
	mywin->add(box2);
	mywin->add(box3);

	but_open->callback(single_cube_open_file_cb);
	mywin->add(but_open);

	but_save->callback(single_cube_save_file_cb);
	mywin->add(but_save);

	choice_option->add("A.U. -> Angstroms");
	choice_option->add("A.U. <- Angstroms");
	choice_option->add("Square a cube");
	choice_option->add("Scale a cube");
	choice_option->callback(single_cube_convet_option_setting_cb);
	mywin->add(choice_option);

	input1->callback(single_cube_scale_factor_cb);
	mywin->add(input1);

	mywin->show();
}
/******************************************************************************
Destructor
******************************************************************************/
fltkDensityAnalysisSingle::~fltkDensityAnalysisSingle()
{
	delete mywin;
}
/******************************************************************************
Reset
******************************************************************************/
void fltkDensityAnalysisSingle::win_reset(int option)
{
	choice_option->value(option);

	mywin->redraw();
	mywin->show();
}
/******************************************************************************
Reset
******************************************************************************/
void fltkDensityAnalysisSingle::ShowScaleFactor()
{
	input1->show();
	input1->value(1.0);

	mywin->redraw();
	mywin->show();
}
/******************************************************************************
Reset
******************************************************************************/
void fltkDensityAnalysisSingle::HideScaleFactor()
{
	input1->hide();
	input1->value(1.0);

	mywin->redraw();
	mywin->show();
}

#endif