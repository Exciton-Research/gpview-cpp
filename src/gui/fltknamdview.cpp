/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "fltknamdview.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltknamdview::fltknamdview()
{
	mywin = new Fl_Double_Window(600, 400, "GPView GPV-NAMD");
	//mywin->position(30, 120);
	mywin->callback(namd_close_win_cb);
	mymenu->add("Exit", 0, namd_close_win_cb);
	mymenu->add("Setting/Background", 0, namd_vtk_win_background_cb);
	mymenu->add("Tools/Plot Average Populations", 0, namd_plot_avg_popu_cb);
	mywin->add(mymenu);

	but_load_log->callback(namd_load_log_file_cb);
	mywin->add(but_load_log);
	but_load_all->callback(namd_load_all_files_cb);
	mywin->add(but_load_all);
	// molecule xyz
	choice_display_mode->add("UseBallAndStickSettings");
	choice_display_mode->add("UseLiquoriceStickSettings");
	choice_display_mode->add("UseVDWSpheresSettings");
	choice_display_mode->add("UseFastSettings");
	choice_display_mode->callback(namd_molecule_setting_display_cb);
	mygroup_mol->add(choice_display_mode);
	but_load_geo->callback(namd_load_xyz_file_cb);
	mygroup_mol->add(but_load_geo);

	check_atom_label->callback(namd_label_switch_cb);
	mygroup_mol->add(check_atom_label);
	but_save_all->callback(namd_animation_screenshot_save_cb);
	mygroup_mol->add(but_save_all);
	but_save_single->callback(namd_screenshot_save_cb);
	mygroup_mol->add(but_save_single);
	mytabs->add(mygroup_mol);
	// PES
	check_pes_legend_label->callback(namd_pes_showlegend_cb);
	mygroup_pes->add(check_pes_legend_label);
	but_load_pes->callback(namd_load_pes_cb);
	mygroup_pes->add(but_load_pes);
	but_pes_save_png->callback(namd_save_png_pes_cb);
	mygroup_pes->add(but_pes_save_png);
	mytabs->add(mygroup_pes);
	// populations
	but_load_popu->callback(namd_load_popu_cb);
	mygroup_popu->add(but_load_popu);
	but_popu_save_png->callback(namd_save_png_popu_cb);
	mygroup_popu->add(but_popu_save_png);
	check_popu_legend_label->callback(namd_popu_showlegend_cb);
	mygroup_popu->add(check_popu_legend_label);
	mytabs->add(mygroup_popu);
	// nact
	but_nact_save_png->callback(namd_save_png_nact_cb);
	mygroup_nact->add(but_nact_save_png);
	but_load_nact->callback(namd_load_nact_cb);
	mygroup_nact->add(but_load_nact);
	check_nact_legend_label->callback(namd_nact_showlegend_cb);
	mygroup_nact->add(check_nact_legend_label);
	input_nact_sel->callback(namd_nact_sel_cb);
	mygroup_nact->add(input_nact_sel);
	mytabs->add(mygroup_nact);
	// hopping porb
	but_prob_save_png->callback(namd_save_png_prob_cb);
	mygroup_prob->add(but_prob_save_png);
	but_load_prob->callback(namd_load_prob_cb);
	mygroup_prob->add(but_load_prob);
	check_prob_legend_label->callback(namd_prob_showlegend_cb);
	mygroup_prob->add(check_prob_legend_label);
	input_prob_sel->callback(namd_prob_sel_cb);
	mygroup_prob->add(input_prob_sel);
	mytabs->add(mygroup_prob);
	// bond length
	check_lbond->callback(namd_bond_len_cb);
	mygroup_lbond->add(check_lbond);
	input_atom1_sel->callback(namd_lbond_atom1_sel_cb);
	mygroup_lbond->add(input_atom1_sel);
	input_atom2_sel->callback(namd_lbond_atom2_sel_cb);
	mygroup_lbond->add(input_atom2_sel);
	check_lbond_legend_label->callback(namd_lbond_showlegend_cb);
	mygroup_lbond->add(check_lbond_legend_label);
	but_lbond_save_png->callback(namd_save_png_lbond_cb);
	mygroup_lbond->add(but_lbond_save_png);
	mytabs->add(mygroup_lbond);
	// animation
	slider_step->type(FL_HOR_NICE_SLIDER);
	slider_step->callback(namd_slider_mol_struct_cb);
	mywin->add(slider_step);
	input_dt->callback(namd_deltat_cb);
	mywin->add(input_dt);
	check_animation->callback(namd_animation_switch_xyz_mol_cb);
	mywin->add(check_animation);

	mywin->add(mytabs);
	mywin->show();
}
/******************************************************************************
Destructor
******************************************************************************/
fltknamdview::~fltknamdview()
{
	mywin->hide();
}
/******************************************************************************
Deactive the tab
******************************************************************************/
void fltknamdview::deactivate_tabs()
{
	mytabs->deactivate();
}
/******************************************************************************
Deactive the slider
******************************************************************************/
void fltknamdview::deactivate_slider()
{
	slider_step->deactivate();
}
/******************************************************************************
Deactive the animation
******************************************************************************/
void fltknamdview::deactivate_but_animation()
{
	check_animation->deactivate();
}
/******************************************************************************
active the tab
******************************************************************************/
void fltknamdview::activate_tabs()
{
	mytabs->activate();
}
/******************************************************************************
active the slider
******************************************************************************/
void fltknamdview::activate_slider()
{
	slider_step->activate();
}
/******************************************************************************
active the animation
******************************************************************************/
void fltknamdview::activate_but_animation()
{
	check_animation->activate();
}
/******************************************************************************
reset value of all widget relate with mol
******************************************************************************/
void fltknamdview::reset_mol_set(double dt)
{
	choice_display_mode->value(-1);
	input_dt->value(dt);
	check_animation->value(0);
	check_atom_label->value(0);

	slider_step->value(dt);
	slider_step->step(dt);
	slider_step->range(dt, 10.0*dt);
}
/******************************************************************************
reset value of all widget relate with pes
******************************************************************************/
void fltknamdview::reset_pes_set()
{
	check_pes_legend_label->value(1);
}
/******************************************************************************
reset value of all widget relate with popu
******************************************************************************/
void fltknamdview::reset_popu_set()
{
	check_popu_legend_label->value(1);
}
/******************************************************************************
reset value of all widget relate with nact
******************************************************************************/
void fltknamdview::reset_nact_set()
{
	check_nact_legend_label->value(1);
	input_nact_sel->value(0);
}
/******************************************************************************
reset value of all widget relate with prob
******************************************************************************/
void fltknamdview::reset_prob_set()
{
	check_prob_legend_label->value(1);
}
/******************************************************************************
reset value of all widget relate with lbond
******************************************************************************/
void fltknamdview::reset_lbond_set()
{
	check_lbond_legend_label->value(1);
	input_atom1_sel->value(1);
	input_atom2_sel->value(2);
}
/******************************************************************************
reset the slider
******************************************************************************/
void fltknamdview::set_mol_slider(int nmolecules, double dt)
{
	slider_step->value(dt);
	slider_step->step(dt);
	slider_step->range(dt, inttodouble(nmolecules-1)*dt);
}
/******************************************************************************
reset the slider and check button
******************************************************************************/
void fltknamdview::set_mol_anibut_slider(int anicho, int select_mol, double dt)
{
	slider_step->value(inttodouble(select_mol)*dt);
	switch (anicho)
	{
	case 0:
		check_animation->label("Animation Stopped");
		break;
	case 1:
		check_animation->label("Animation Started");
		break;
	default:
		check_animation->label("Animation");
	}
	
	slider_step->redraw();
	check_animation->redraw();
	//mywin->redraw();
	//mywin->show(); 
}
/******************************************************************************
Plot average populations
******************************************************************************/
void fltknamdview::fltk_avg_popu()
{
	//myavgwin->position(30, 120);
	myavgwin->callback(namd_close_win_avg_popu_cb);
	
	but_avg_load->callback(namd_load_avg_popu_cb);
	myavgwin->add(but_avg_load);
	
	but_avg_save->callback(namd_save_png_avg_popu_cb);
	myavgwin->add(but_avg_save);

	input_avg_dt->callback(namd_avg_popu_dt_cb);
	input_avg_dt->value(1.0);
	myavgwin->add(input_avg_dt);
	
	but_avg_legend->callback(namd_avg_popu_showlegend_cb);
	myavgwin->add(but_avg_legend);

	myavgwin->show();
}
/******************************************************************************
Plot average populations close window
******************************************************************************/
void fltknamdview::fltk_avg_popu_close()
{
	myavgwin->hide();
}
/******************************************************************************
Plot average populations close window
******************************************************************************/
void fltknamdview::fltk_avg_popu_reset_legend()
{
	but_avg_legend->value(1);
}

#endif