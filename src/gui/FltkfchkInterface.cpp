/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "FltkfchkInterface.h"

using namespace std;
/*****************************************************************************
constructor
******************************************************************************/
interfacefchk::interfacefchk()
{
	mywin = new Fl_Double_Window(420, 320, "FCHK");
	//mywin->position(30, 300);
	mywin->callback(fchk_int_close_cb);

	mywin->add(box1);
	mywin->add(box2);
	mywin->add(box3);
	mywin->add(box4);
	mywin->add(box5);
	mywin->add(box6);
	mywin->add(box7);

	but_open_fchk->callback(fchk_int_load_fchk_cb);
	mywin->add(but_open_fchk);

	choice_method_option->add("Restricted");
	choice_method_option->add("UnRestricted");
	choice_method_option->add("Restricted-Open");
	choice_method_option->callback(fchk_int_method_option_cb);
	choice_method_option->value(0);
	mywin->add(choice_method_option);

	but_open_log->callback(fchk_int_load_log_cb);
	mywin->add(but_open_log);

	but_out_dir->callback(fchk_int_save_dir_cb);
	mywin->add(but_out_dir);

	but_load_coemt->callback(fchk_int_load_mtcoe_cb);
	mywin->add(but_load_coemt);

	but_load_eigen->callback(fchk_int_load_mteigen_cb);
	mywin->add(but_load_eigen);

	choice_option->add("Get Current Coordinates -> XYZ");//0
	choice_option->add("Get Current Coordinates -> gjf");//1
	choice_option->add("Get Mulliken Charges -> txt");//2
	choice_option->add("fchk2wfx -> wfx (MO)");//3
	choice_option->add("fchk2wfx -> wfx (LCMO)");//4
	choice_option->add("fchk2wfx -> wfx (NTO, CIS)");//5
	choice_option->add("fchk2wfx -> wfx (NO, Total-CI)");//6
	choice_option->add("fchk2wfx -> wfx (NDO, Total-CI)");//7
	choice_option->add("fchk2wfx -> wfx (NTO2NTO)");//8
	choice_option->add("fchk2wfx -> wfx (NO, Total-Rho-CI)");//9
	choice_option->add("fchk2wfx -> wfx (NDO, Total-Rho-CI)");//10
	choice_option->add("fchk2wfx -> wfx (NTO, TDMAO)");//11
	choice_option->callback(fchk_int_option_cb);
	choice_option->value(-1);
	mywin->add(choice_option);

	but_go->callback(fchk_int_begin_cb);
	mywin->add(but_go);

	mywin->show();
}
/*****************************************************************************
destructor
******************************************************************************/
interfacefchk::~interfacefchk()
{
	mywin->hide();
}

#endif