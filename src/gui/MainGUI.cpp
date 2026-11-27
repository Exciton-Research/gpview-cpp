/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "MainGUI.h"

using namespace std;
/******************************************************************************
Constructor
******************************************************************************/
fltkgui::fltkgui(int mywin_ww, int mywin_hh)
{
	myflwin_main = new Fl_Window(mywin_ww, mywin_hh, "GPView GUI");
	//myflwin_main->position(30, 450);
	myflwin_main->begin();
	mymenubar_main = new Fl_Menu_Bar(0, 0, mywin_ww, 25);
	mymenubar_main->add("File/Open a File", 0, load_molecule_open_cb);
	mymenubar_main->add("File/Save Single Screenshot", 0, screenshot_save_cb);
	mymenubar_main->add("File/Exit", 0, close_win_cb);
	mymenubar_main->add("Graphics/Visualize a Single Cube", 0, cube1_load_win_cb);
	mymenubar_main->add("Graphics/Visualize a Pair of Cubes", 0, cube2_load_win_cb);
	mymenubar_main->add("Graphics/Plot DOS and Spectrum", 0, plds_load_win_cb);
	mymenubar_main->add("Graphics/Matrix Contours and Color Maps", 0, contourplot_load_win_cb);
	mymenubar_main->add("Graphics/View NonAdiabaticESMD", 0, namd_load_win_cb);
	mymenubar_main->add("Graphics/Images to Movie", 0, img2avi_load_cb);
	//mymenubar_main->add("Tools/Density Analysis (Cube)/Reduced Density Gradient", 0, RDG_cube_load_cb, 0, FL_MENU_INACTIVE);
	mymenubar_main->add("Analysis/Extract G09 rwf dumped files", 0, rwf_extract_load_cb);
	mymenubar_main->add("Analysis/Density Matrix Analysis/1TDM Analysis", 0, tdm_ana_load_cb);
	mymenubar_main->add("Analysis/Density Matrix Analysis/DM Analysis", 0, dm_ana_load_cb);
	mymenubar_main->add("Analysis/Interface G09 fchk file", 0, fchk_int_load_cb);
	mymenubar_main->add("Analysis/Interface G09 wfx file", 0, wfx_int_load_cb);
	mymenubar_main->add("Analysis/Cube Analysis/Single Cube", 0, single_cube_load_cb);
	mymenubar_main->add("Analysis/Cube Analysis/Two Cubes", 0, double_cube_load_cb);
	
	myflwin_main->end();
	myflwin_main->callback(close_win_cb);
	myflwin_main->show();
}
/******************************************************************************
Destructor
******************************************************************************/
fltkgui::~fltkgui()
{
	delete mymenubar_main;
	delete myflwin_main;
}
/******************************************************************************
activate the menu item.
******************************************************************************/
void fltkgui::activate_menu_item(char* name)
{
	Fl_Menu_Item* newitem = (Fl_Menu_Item *)mymenubar_main->find_item(name);
	newitem->activate();
	myflwin_main->show();
}
/******************************************************************************
deactivate the menu item.
******************************************************************************/
void fltkgui::deactivate_menu_item(char* name)
{
	Fl_Menu_Item* newitem = (Fl_Menu_Item *)mymenubar_main->find_item(name);
	newitem->deactivate();
	myflwin_main->show();
}
/******************************************************************************
callback: close window
******************************************************************************/
void fltkgui::close_win_cb(Fl_Widget* widget, void*)
{
	if (fl_ask("Do you really want to exit?"))
		exit(0);
}
/******************************************************************************
callback: hide widget
******************************************************************************/
void fltkgui::hide_widget_cb(Fl_Widget* widget, void*)
{
	widget->deactivate();
	widget->hide();
}
/******************************************************************************
Relate with Load molecules.
Show the tabs, groups and buttons.
******************************************************************************/
void fltkgui::loadmolsetting()
{
	my_but_cub_more->callback(orbital_cube_detail_setting_load_cb);
	flgroup_main_cub->add(my_but_cub_more);

	my_value_slider_cub_ci->type(FL_HOR_NICE_SLIDER);
	my_value_slider_cub_ci->label("Isosurface Low");
	flgroup_main_cub->add(my_value_slider_cub_ci);

	my_value_slider_cub_cf->type(FL_HOR_NICE_SLIDER);
	my_value_slider_cub_cf->label("Isosurface High");
	flgroup_main_cub->add(my_value_slider_cub_cf);

	my_value_slider_cub_si->type(FL_HOR_NICE_SLIDER);
	my_value_slider_cub_si->label("Scalar Low");
	flgroup_main_cub->add(my_value_slider_cub_si);

	my_value_slider_cub_sf->type(FL_HOR_NICE_SLIDER);
	my_value_slider_cub_sf->label("Scalar High");
	flgroup_main_cub->add(my_value_slider_cub_sf);

	my_value_slider_cub_op->type(FL_HOR_NICE_SLIDER);
	my_value_slider_cub_op->label("Opacity");
	flgroup_main_cub->add(my_value_slider_cub_op);

	my_value_slider_cub->type(FL_HOR_NICE_SLIDER);
	my_value_slider_cub->label("Number of Contour Lines");
	flgroup_main_cub->add(my_value_slider_cub);

	my_check_but_cub_box->callback(orbital_cube_setting_bounds_switch_cb);
	flgroup_main_cub->add(my_check_but_cub_box);

	my_choice_rep->add("Surface");
	my_choice_rep->add("WireFrame");
	my_choice_rep->value(0);
	my_choice_rep->callback(orbital_cube_setting_change_rep_cb);
	flgroup_main_cub->add(my_choice_rep);

	my_but_cub_savepar->callback(orbital_cube_save_parameter_cb);
	flgroup_main_cub->add(my_but_cub_savepar);

	my_but_cub_loadpar->callback(orbital_cube_load_parameter_cb);
	flgroup_main_cub->add(my_but_cub_loadpar);

	my_value_slider_xyz->type(FL_HOR_NICE_SLIDER);
	my_value_slider_xyz->label("Molecular Structure");
	flgroup_main_xyz->add(my_value_slider_xyz);

	my_value_slider_log->type(FL_HOR_NICE_SLIDER);
	my_value_slider_log->label("Select Molecular Structure");
	flgroup_main_log->add(my_value_slider_log);

	my_xyz_check_but1->label("Animation");
	my_xyz_check_but1->callback(animation_switch_xyz_mol_cb);
	flgroup_main_xyz->add(my_xyz_check_but1);

	my_md_video_but->label("Save Video");
	my_md_video_but->callback(video_write_xyz_cb);
	flgroup_main_xyz->add(my_md_video_but);

	my_md_bond_but->add("Single Bond");
	my_md_bond_but->add("Multi-Bonds");
	my_md_bond_but->add("No Bond");
	my_md_bond_but->value(0);
	my_md_bond_but->callback(video_write_bond_order);
	flgroup_main_xyz->add(my_md_bond_but);

	my_md_video_more_but->callback(video_write_xyz_more_cb);
	flgroup_main_xyz->add(my_md_video_more_but);

	my_md_frame_rate->callback(video_write_frame_rate);
	my_md_frame_rate->value(20);
	flgroup_main_xyz->add(my_md_frame_rate);

	my_md_quality->callback(video_write_quality);
	my_md_quality->add("Coarse");
	my_md_quality->add("Medium");
	my_md_quality->add("Fine");
	my_md_quality->value(2);
	flgroup_main_xyz->add(my_md_quality);

	my_md_screenshots_but->label("Save All ScreenShots");
	my_md_screenshots_but->callback(animation_screenshot_save_cb);
	flgroup_main_xyz->add(my_md_screenshots_but);

	my_xyz_speed_slider->label("Speed");
	my_xyz_speed_slider->type(FL_HOR_NICE_SLIDER);
	flgroup_main_xyz->add(my_xyz_speed_slider);

	mysetchoice_gjf->add("UseBallAndStickSettings");
	mysetchoice_gjf->add("UseLiquoriceStickSettings");
	mysetchoice_gjf->add("UseVDWSpheresSettings");
	mysetchoice_gjf->add("UseFastSettings");
	
	mysetchoice_log->add("UseBallAndStickSettings");
	mysetchoice_log->add("UseLiquoriceStickSettings");
	mysetchoice_log->add("UseVDWSpheresSettings");
	mysetchoice_log->add("UseFastSettings");

	mysetchoice_xyz->add("UseBallAndStickSettings");
	mysetchoice_xyz->add("UseLiquoriceStickSettings");
	mysetchoice_xyz->add("UseVDWSpheresSettings");
	mysetchoice_xyz->add("UseFastSettings");

	mysetchoice_pdb->add("UseBallAndStickSettings");
	mysetchoice_pdb->add("UseLiquoriceStickSettings");
	mysetchoice_pdb->add("UseVDWSpheresSettings");
	mysetchoice_pdb->add("UseFastSettings");
	mysetchoice_pdb->add("UseRibbonSettings");
	mysetchoice_pdb->add("UseSphereAndTubeSettings");
	mysetchoice_pdb->add("UsePointAndLineSettings");

	mysetchoice_gjf->callback(molecule_setting_display_cb);
	mysetchoice_log->callback(molecule_setting_display_cb);
	mysetchoice_xyz->callback(molecule_setting_display_cb);
	mysetchoice_pdb->callback(molecule_setting_display_pdb_cb);
	flgroup_main_gjf->add(mysetchoice_gjf);
	flgroup_main_log->add(mysetchoice_log);
	flgroup_main_xyz->add(mysetchoice_xyz);
	flgroup_main_pdb->add(mysetchoice_pdb);

	my_check_but_gjf->callback(vdw_surface_switch_cb);
	my_check_but_log->callback(vdw_surface_switch_cb);
	my_check_but_xyz->callback(vdw_surface_switch_cb);
	flgroup_main_gjf->add(my_check_but_gjf);
	flgroup_main_log->add(my_check_but_log);
	flgroup_main_xyz->add(my_check_but_xyz);

	my_check_but_gjf_lb->callback(atom_label_switch_cb);
	my_check_but_log_lb->callback(atom_label_switch_cb);
	my_check_but_log_MC->callback(mulliken_charge_label_switch_cb);
	my_check_but_log_optenplot->callback(molecule_setting_log_opten_cb);
	my_but_log_geo2xyz->callback(molecule_log_geo2xyz_cb);
	my_check_but_xyz_lb->callback(atom_label_switch_cb);
	flgroup_main_gjf->add(my_check_but_gjf_lb);
	flgroup_main_log->add(my_check_but_log_lb);
	flgroup_main_log->add(my_check_but_log_MC);
	flgroup_main_log->add(my_check_but_log_optenplot);
	flgroup_main_log->add(my_but_log_geo2xyz);
	flgroup_main_xyz->add(my_check_but_xyz_lb);
	// deactivate all group
	flgroup_main_gjf->deactivate();
	flgroup_main_log->deactivate();
	flgroup_main_xyz->deactivate();
	flgroup_main_pdb->deactivate();
	flgroup_main_cub->deactivate();

	mymoltabs->add(flgroup_main_gjf);
	mymoltabs->add(flgroup_main_log);
	mymoltabs->add(flgroup_main_xyz);
	mymoltabs->add(flgroup_main_pdb);
	mymoltabs->add(flgroup_main_cub);
	// buttons
	my_mol_but1->callback(load_molecule_open_cb);
	my_screenshot_png_but->callback(screenshot_save_cb);
	my_backgroud_color_but->callback(vtk_win_background_cb);

	myflwin_main->add(my_screenshot_png_but);
	myflwin_main->add(my_mol_but1);
	myflwin_main->add(my_backgroud_color_but);
	myflwin_main->add(mymoltabs);

	myflwin_main->show();
	myflwin_main->redraw();
}
/******************************************************************************
Reset the value of Widgets
******************************************************************************/
void fltkgui::setting_reset()
{
	mysetchoice_gjf->value(-1);
	mysetchoice_log->value(-1);
	mysetchoice_xyz->value(-1);
	mysetchoice_pdb->value(-1);
	my_xyz_check_but1->value(0);
	my_xyz_speed_slider->value(0.1);

	myflwin_main->show();
	myflwin_main->redraw();
}
/******************************************************************************
Show tabs.
******************************************************************************/
void fltkgui::setting_activate_mol_tab()
{
	mymoltabs->activate();
	my_mol_but1->activate();
	my_screenshot_png_but->activate();
	my_backgroud_color_but->activate();
	myflwin_main->show();
	myflwin_main->redraw();
}
/******************************************************************************
Hide tabs.
******************************************************************************/
void fltkgui::setting_deactivate_mol_tab()
{
	mymoltabs->deactivate();
	my_mol_but1->deactivate();
	my_screenshot_png_but->deactivate();
	my_backgroud_color_but->deactivate();
	myflwin_main->show();
	myflwin_main->redraw();
}
/******************************************************************************
Activate/deactivate the groups by the type of files loaded.
******************************************************************************/
void fltkgui::setting_activate_groups(int option)
{
	my_check_but_gjf->value(0);
	my_check_but_log->value(0);
	my_check_but_xyz->value(0);
	my_check_but_gjf_lb->value(0);
	my_check_but_log_lb->value(0);
	my_check_but_log_MC->value(0);
	my_check_but_log_optenplot->value(0);
	my_check_but_xyz_lb->value(0);
	switch (option)
	{
	case 1:
		
		flgroup_main_gjf->activate();
		flgroup_main_log->deactivate();
		flgroup_main_xyz->deactivate();
		flgroup_main_pdb->deactivate();
		flgroup_main_cub->deactivate();
		break;
	case 2:
		flgroup_main_gjf->deactivate();
		flgroup_main_log->activate();
		flgroup_main_xyz->deactivate();
		flgroup_main_pdb->deactivate();
		flgroup_main_cub->deactivate();
		break;
	case 3:
		flgroup_main_gjf->deactivate();
		flgroup_main_log->deactivate();
		flgroup_main_xyz->activate();
		flgroup_main_pdb->deactivate();
		flgroup_main_cub->deactivate();
		break;
	case 4:
		flgroup_main_gjf->deactivate();
		flgroup_main_log->deactivate();
		flgroup_main_xyz->deactivate();
		flgroup_main_pdb->activate();
		flgroup_main_cub->deactivate();
		break;
	case 5:
		flgroup_main_gjf->deactivate();
		flgroup_main_log->deactivate();
		flgroup_main_xyz->deactivate();
		flgroup_main_pdb->deactivate();
		flgroup_main_cub->activate();
		break;
	default:
		flgroup_main_gjf->deactivate();
		flgroup_main_log->deactivate();
		flgroup_main_xyz->deactivate();
		flgroup_main_pdb->deactivate();
		flgroup_main_cub->deactivate();
		break;
	}
	myflwin_main->show();
	myflwin_main->redraw();
}
/******************************************************************************
Initialize the values of widgets for cub file
******************************************************************************/
void fltkgui::setting_molslider_cub(int contourlines, double cube_opacity, 
	int cub_box_status, double value_contour_i, double value_contour_f, 
	double value_scalars_i, double value_scalars_f, int rep)
{
	my_check_but_cub_box->value(cub_box_status);

	my_choice_rep->value(rep);

	my_value_slider_cub->range(1, 10);
	my_value_slider_cub->value(contourlines);
	my_value_slider_cub->step(1);
	my_value_slider_cub->callback(orbital_cube_setting_contourlines_cb);

	my_value_slider_cub_op->range(0, 1);
	my_value_slider_cub_op->value(cube_opacity);
	my_value_slider_cub_op->step(0.01);
	my_value_slider_cub_op->callback(orbital_cube_setting_opacity_cb);

	my_value_slider_cub_ci->range(-0.5, 0.5);
	my_value_slider_cub_ci->value(value_contour_i);
	my_value_slider_cub_ci->step(0.0001);
	my_value_slider_cub_ci->callback(orbital_cube_setting_contourlines_start_cb);

	my_value_slider_cub_cf->range(-0.5, 0.5);
	my_value_slider_cub_cf->value(value_contour_f);
	my_value_slider_cub_cf->step(0.0001);
	my_value_slider_cub_cf->callback(orbital_cube_setting_contourlines_end_cb);

	my_value_slider_cub_si->range(-0.5, 0.5);
	my_value_slider_cub_si->value(value_scalars_i);
	my_value_slider_cub_si->step(0.0001);
	my_value_slider_cub_si->callback(orbital_cube_setting_contourscalar_start_cb);

	my_value_slider_cub_sf->range(-0.5, 0.5);
	my_value_slider_cub_sf->value(value_scalars_f);
	my_value_slider_cub_sf->step(0.0001);
	my_value_slider_cub_sf->callback(orbital_cube_setting_contourscalar_end_cb);

	myflwin_main->show();
	myflwin_main->redraw();
}
/******************************************************************************
Initialize the values of widgets for log file
******************************************************************************/
void fltkgui::setting_molslider_log(int nmolecule)
{
	my_value_slider_log->range(1, nmolecule);
	my_value_slider_log->value(nmolecule);
	my_value_slider_log->step(1);
	my_value_slider_log->callback(slider_log_mol_cb);

	myflwin_main->show();
	myflwin_main->redraw();
}
/******************************************************************************
Initialize the values of widgets for xyz file.
******************************************************************************/
void fltkgui::setting_molslider_xyz(int nmolecule)
{	
	my_value_slider_xyz->range(1, nmolecule);
	my_value_slider_xyz->value(1);
	my_value_slider_xyz->step(1);
	my_value_slider_xyz->callback(slider_xyz_mol_cb);

	my_xyz_speed_slider->range(0.0005, 0.05);
	my_xyz_speed_slider->step(0.0001);
	my_xyz_speed_slider->value(0.005);
	my_xyz_speed_slider->callback(speed_xyz_mol_cb);

	myflwin_main->redraw();
}
/******************************************************************************
Check button for starting and stopping animation of xyz related files.
******************************************************************************/
void fltkgui::setting_molslider_xyz_animation(int stnum, int num)
{
	my_value_slider_xyz->value(num);
	switch (stnum)
	{
	case 0:
		my_xyz_check_but1->label("Animation Stopped");
		break;
	case 1:
		my_xyz_check_but1->label("Animation Started");
		break;
	case 2:
		my_xyz_check_but1->value(0);
		my_xyz_check_but1->deactivate();
		break;
	case 3:
		my_xyz_check_but1->activate();
		break;
	default:
		my_xyz_check_but1->activate();
		my_xyz_check_but1->label("Animation");
		break;
	}
	
	my_value_slider_xyz->redraw();
	my_xyz_check_but1->redraw();
	//myflwin_main->redraw();
}
/******************************************************************************
xyz file video: framerate, quality
******************************************************************************/
void fltkgui::setting_xyz_video_widget(int framerate, int quality, int bondorder)
{
	my_md_frame_rate->value(framerate);
	my_md_quality->value(quality);
	my_md_bond_but->value(bondorder);

	myflwin_main->redraw();
	myflwin_main->show();
}

#endif