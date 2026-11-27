/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "fltkPlotDosSpect.h"

using namespace std;

/******************************************************************************
Constructor
******************************************************************************/
fltkplotdosspect::fltkplotdosspect()
{
	mywin = new Fl_Double_Window(415, 350, "GPView Dos-Spect");
	//mywin->position(30, 120);
	mywin->callback(plds_close_win_cb);
	mymenu->add("Exit", 0, plds_close_win_cb);
	mywin->add(mymenu);
	// dos
	check_dos_legend_label->callback(plds_dos_showlegend_cb);
	mygroup_dos->add(check_dos_legend_label);
	but_load_dos->callback(plds_load_dos_cb);
	mygroup_dos->add(but_load_dos);
	but_dos_save_png->callback(plds_save_png_dos_cb);
	mygroup_dos->add(but_dos_save_png);
	input_dos_sigma->callback(plds_dos_sigma_cb);
	mygroup_dos->add(input_dos_sigma);
	check_dos_lorentzian->callback(plds_dos_lorentzian_cb);
	mygroup_dos->add(check_dos_norm);
	check_dos_norm->callback(plds_dos_norm_cb);
	mygroup_dos->add(check_dos_lorentzian);
	mytabs->add(mygroup_dos);
	// spect
	but_load_spect->callback(plds_load_spect_cb);
	mygroup_spect->add(but_load_spect);
	but_spect_save_png->callback(plds_save_png_spect_cb);
	mygroup_spect->add(but_spect_save_png);
	check_spect_legend_label->callback(plds_spect_showlegend_cb);
	mygroup_spect->add(check_spect_legend_label);
	input_spect_sigma->callback(plds_spect_sigma_cb);
	mygroup_spect->add(input_spect_sigma);
	check_spect_lorentzian->callback(plds_spect_lorentzian_cb);
	mygroup_spect->add(check_spect_lorentzian);
	mygroup_spect->add(check_spect_norm);
	check_spect_norm->callback(plds_spect_norm_cb);
	mytabs->add(mygroup_spect);

	mywin->add(mytabs);
	mywin->show();
}
/******************************************************************************
destructor
******************************************************************************/
fltkplotdosspect::~fltkplotdosspect()
{
	mywin->hide();
}
/******************************************************************************
dos
******************************************************************************/
void fltkplotdosspect::activate_check_dos_legend()
{
	check_dos_legend_label->activate();
}
/******************************************************************************
dos
******************************************************************************/
void fltkplotdosspect::deactivate_check_dos_legend()
{
	check_dos_legend_label->activate();
}
/******************************************************************************
dos
******************************************************************************/
void fltkplotdosspect::activate_but_dos_png()
{
	but_dos_save_png->activate();
}
/******************************************************************************
dos
******************************************************************************/
void fltkplotdosspect::deactivate_but_dos_png()
{
	but_dos_save_png->deactivate();
}
/******************************************************************************
dos
******************************************************************************/
void fltkplotdosspect::reset_dos_widget(int legendopt, double innum)
{
	check_dos_legend_label->value(legendopt);
	check_dos_lorentzian->value(0);
	input_dos_sigma->value(innum);
}
/******************************************************************************
spect
******************************************************************************/
void fltkplotdosspect::activate_check_spect_legend()
{
	check_spect_legend_label->activate();
}
/******************************************************************************
spect
******************************************************************************/
void fltkplotdosspect::deactivate_check_spect_legend()
{
	check_spect_legend_label->deactivate();
}
/******************************************************************************
spect
******************************************************************************/
void fltkplotdosspect::activate_but_spect_png()
{
	but_spect_save_png->activate();
}
/******************************************************************************
spect
******************************************************************************/
void fltkplotdosspect::deactivate_but_spect_png()
{
	but_spect_save_png->deactivate();
}
/******************************************************************************
dos
******************************************************************************/
void fltkplotdosspect::reset_spect_widget(int legendopt, double innum)
{
	check_spect_legend_label->value(legendopt);
	check_spect_lorentzian->value(0);
	input_spect_sigma->value(innum);
}

#endif