/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "GenFunc.h"
#include "FltkrwfExtraction.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltkrwfextraction::fltkrwfextraction()
{
	mywin = new Fl_Double_Window(300, 250, "RWF Extraction");
	//mywin->position(30, 300);
	mywin->callback(rwf_extract_close_cb);

	mywin->add(box1);
	mywin->add(box2);
	mywin->add(box3);
	mywin->add(box4);
	mywin->add(box5);

	but_open_log->callback(rwf_extract_load_log_cb);
	mywin->add(but_open_log);

	choice_option->add("514 Overlap matrix");
	choice_option->add("522 Eigenvalues");
	choice_option->add("524 MO coefficients alpha");
	choice_option->add("526 MO coefficients bata");
	choice_option->add("528 SCF density alpha");
	choice_option->add("530 SCF density beta");
	choice_option->add("532 SCF density real total");
	choice_option->add("534 SCF density real spin");
	choice_option->add("536 Fock matrix alpha");
	choice_option->add("538 Fock matrix beta");
	choice_option->add("571 Energy weighted density matrix");
	choice_option->add("633 Excited-state CI densities");
	choice_option->add("635 CIS coefficients");
	choice_option->callback(rwf_extract_option_cb);
	mywin->add(choice_option);

	but_open_rwf_dump->callback(rwf_extract_load_rwf_cb);
	mywin->add(but_open_rwf_dump);

	but_out_dir->callback(rwf_extract_save_dir_cb);
	mywin->add(but_out_dir);

	but_begin->callback(rwf_extract_begin_cb);
	mywin->add(but_begin);

	mywin->show();
}
/******************************************************************************
destructer
******************************************************************************/
fltkrwfextraction::~fltkrwfextraction()
{
	mywin->hide();
}


#endif