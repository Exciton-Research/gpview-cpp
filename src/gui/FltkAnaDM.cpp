/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "FltkAnaDM.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltkanadensitymatrix::fltkanadensitymatrix()
{
	mywin = new Fl_Double_Window(540, 320, "DM");
	//mywin->position(30, 300);
	mywin->callback(dm_ana_close_cb);

	mywin->add(box1);
	mywin->add(box2);
	mywin->add(box3);
	mywin->add(box4);
	mywin->add(box5);
	mywin->add(box6);
	mywin->add(box7);

	but_open_overlap->callback(dm_ana_load_overlap_cb);
	mywin->add(but_open_overlap);

	but_open_fchk->callback(dm_ana_load_DMfchk_cb);
	mywin->add(but_open_fchk);

	but_open_DMa->callback(dm_ana_load_DMalpha_cb);
	mywin->add(but_open_DMa);

	but_open_DMb->callback(dm_ana_load_DMbeta_cb);
	mywin->add(but_open_DMb);

	but_open_MOa->callback(dm_ana_load_DMalpha_cb);
	mywin->add(but_open_MOa);

	but_open_MOb->callback(dm_ana_load_DMbeta_cb);
	mywin->add(but_open_MOb);

	choice_option->add("Mayer Bond Order (Valences)");
	choice_option->add("Wiberg Bond Order (Valences)");
	choice_option->add("Mulliken Bond Order");
	choice_option->callback(dm_ana_option_cb);
	mywin->add(choice_option);

	but_out_dir->callback(dm_ana_save_dir_cb);
	mywin->add(but_out_dir);

	but_start->callback(dm_ana_begin_cb);
	mywin->add(but_start);

	mywin->show();
}
/******************************************************************************
destructer
******************************************************************************/
fltkanadensitymatrix::~fltkanadensitymatrix()
{
	mywin->hide();
}

#endif
