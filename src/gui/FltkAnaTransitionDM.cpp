/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "FltkAnaTransitionDM.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltkanatransitiondm::fltkanatransitiondm()
{
	mywin = new Fl_Double_Window(320, 280, "Transition DM Analysis");
	//mywin->position(30, 300);
	mywin->callback(tdm_ana_close_cb);

	mywin->add(box1);
	mywin->add(box2);
	mywin->add(box3);
	mywin->add(box4);
	mywin->add(box5);
	mywin->add(box6);

	but_open_overlap->callback(tdm_ana_load_overlap_cb);
	mywin->add(but_open_overlap);

	but_open_fchk->callback(tdm_ana_load_fchk_cb);
	mywin->add(but_open_fchk);

	but_open_tdm->callback(tdm_ana_load_tdm_cb);
	mywin->add(but_open_tdm);

	choice_option->add("Charge Transfer Number Matrix AO + AT + ATH + SATH");
	choice_option->add("Contracted Transition Density Matrix (M1) AT + ATH");
	choice_option->add("Contracted Transition Density Matrix (M2) AT + ATH");
	choice_option->callback(tdm_ana_option_cb);
	mywin->add(choice_option);

	but_out_dir->callback(tdm_ana_save_dir_cb);
	mywin->add(but_out_dir);

	but_start->callback(tdm_ana_begin_cb);
	mywin->add(but_start);

	mywin->show();
}
/******************************************************************************
destructer
******************************************************************************/
fltkanatransitiondm::~fltkanatransitiondm()
{
	mywin->hide();
}

#endif
