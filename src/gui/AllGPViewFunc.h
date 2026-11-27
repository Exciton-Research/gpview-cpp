/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _AllGPViewFunc_h_
#define _AllGPViewFunc_h_


#include "header.h"
#include "GenFunc.h"

using namespace std;
/*****************************************************************************
Read and Plot molecular structure
including Gaussgjf, Gausslog, xyz, pdb, cube files.
******************************************************************************/
void load_molecule_open_cb(Fl_Widget*, void*);
bool open_molecule_file(const string& path, string& error);
void screenshot_save_cb(Fl_Widget*, void*);
void load_molecule_func();
void molecule_setting_log_opten_cb(Fl_Widget*, void*);
void molecule_log_geo2xyz_cb(Fl_Widget*, void*);
void molecule_setting_display_cb(Fl_Widget*, void*);
void molecule_setting_display_pdb_cb(Fl_Widget*, void*);
void orbital_cube_setting_contourlines_cb(Fl_Widget*, void*);
void orbital_cube_setting_contourlines_start_cb(Fl_Widget*, void*);
void orbital_cube_setting_contourlines_end_cb(Fl_Widget*, void*);
void orbital_cube_setting_contourscalar_start_cb(Fl_Widget*, void*);
void orbital_cube_setting_contourscalar_end_cb(Fl_Widget*, void*);
void orbital_cube_setting_opacity_cb(Fl_Widget*, void*);
void orbital_cube_setting_bounds_switch_cb(Fl_Widget*, void*);
void orbital_cube_setting_change_rep_cb(Fl_Widget*, void*);
void orbital_cube_setting_cutplane_switch_cb(Fl_Widget*, void*);
void orbital_cube_setting_cutplane_ox_cb(Fl_Widget*, void*);
void orbital_cube_setting_cutplane_oy_cb(Fl_Widget*, void*);
void orbital_cube_setting_cutplane_oz_cb(Fl_Widget*, void*);
void orbital_cube_setting_cutplane_vx_cb(Fl_Widget*, void*);
void orbital_cube_setting_cutplane_vy_cb(Fl_Widget*, void*);
void orbital_cube_setting_cutplane_vz_cb(Fl_Widget*, void*);
void orbital_cube_save_parameter_cb(Fl_Widget*, void*);
void orbital_cube_load_parameter_cb(Fl_Widget*, void*);
void orbital_cube_detail_setting_load_cb(Fl_Widget*, void*);
void orbital_cube_detail_setting_close_cb(Fl_Widget*, void*);
void orbital_cube_detail_setting_bscale_cb(Fl_Widget*, void*);
void orbital_cube_detail_setting_hbscale_cb(Fl_Widget*, void*);
void vdw_surface_switch_cb(Fl_Widget*, void*);
void atom_label_switch_cb(Fl_Widget*, void*);
void mulliken_charge_label_switch_cb(Fl_Widget*, void*);
void slider_xyz_mol_cb(Fl_Widget*, void*);
void slider_log_mol_cb(Fl_Widget*, void*);
void speed_xyz_mol_cb(Fl_Widget*, void*);
void animation_switch_xyz_mol_cb(Fl_Widget*, void*);
void animation_timeout_xyz_cb(void*);
void video_write_frame_rate(Fl_Widget*, void*);
void video_write_quality(Fl_Widget*, void*);
void video_write_bond_order(Fl_Widget*, void*);
void video_write_xyz_cb(Fl_Widget*, void*);
void video_write_xyz_more_cb(Fl_Widget*, void*);
void animation_screenshot_save_cb(Fl_Widget*, void*);
void animation_timeout_screenshot_save_cb(void*);
void vtk_win_background_cb(Fl_Widget*, void*);
/*****************************************************************************
Read Transition Density Matrices (in reduced form, or Charge Transfer matrices) 
and plot them.
******************************************************************************/
void contourplot_load_win_cb(Fl_Widget*, void*);
void contourplot_close_win_cb(Fl_Widget*, void*);
void contourplot_open_file_cb(Fl_Widget*, void*);
void display_contourplot_lines_cb(Fl_Widget*, void*);
void display_contourplot_colorbar_cb(Fl_Widget*, void*);
void display_contourplot_outline_cb(Fl_Widget*, void*);
void display_contourplot_axes_cb(Fl_Widget*, void*);
void display_contourplot_switchxy_cb(Fl_Widget*, void*);
void display_contourplot_xlabel_cb(Fl_Widget* widget, void* data);
void display_contourplot_ylabel_cb(Fl_Widget* widget, void* data);
void display_contourplot_label_factor_cb(Fl_Widget* widget, void* data);
void display_contourplot_font_factor_cb(Fl_Widget* widget, void* data);
void display_contourplot_cbar_font_cb(Fl_Widget* widget, void* data);
void display_contourplot_methods_cb(Fl_Widget*, void*);
void display_contourplot_background_cb(Fl_Widget*, void*);
void display_contourplot_screenshot_save_cb(Fl_Widget*, void*);
void contourplot_open_multi_file_cb(Fl_Widget*, void*);
void display_contourplot_screenshot_multi_save_cb(Fl_Widget*, void*);
void display_contourplot_timeout_screenshot_save_cb(void*);
void read_trdn_matrix(string);
/*****************************************************************************
Perform simple calculations from a single cube file.
******************************************************************************/
void single_cube_load_cb(Fl_Widget*, void*);
void single_cube_close_cb(Fl_Widget*, void*);
void single_cube_open_file_cb(Fl_Widget*, void*);
void single_cube_save_file_cb(Fl_Widget*, void*);
void load_molecule_density();
void save_molecule_density();
void single_cube_convet_option_setting_cb(Fl_Widget*, void*);
void single_cube_scale_factor_cb(Fl_Widget*, void*);
/*****************************************************************************
Perform simple calculations from two cube files.
******************************************************************************/
void double_cube_load_cb(Fl_Widget*, void*);
void double_cube_close_cb(Fl_Widget*, void*);
void double_cube1_open_file_cb(Fl_Widget*, void*);
void double_cube2_open_file_cb(Fl_Widget*, void*);
void double_cube_save_file_cb(Fl_Widget*, void*);
void load_molecule_density_double1();
void load_molecule_density_double2();
void save_molecule_density_double();
void double_cube_convet_option_setting_cb(Fl_Widget*, void*);
/*****************************************************************************
Perform RDG calculation From Gradient and Density cube files.
Reference:
P. Wu, R. Chaudret, X. Hu, W. Yang, J. Chem. Theory Comput., 9(5), 2013.
******************************************************************************/
void RDG_cube_load_cb(Fl_Widget*, void*);
void RDG_cube_close_cb(Fl_Widget*, void*);
void RDG_cube1_open_file_cb(Fl_Widget*, void*);
void RDG_cube2_open_file_cb(Fl_Widget*, void*);
void RDG_cube_save_file_cb(Fl_Widget*, void*);
void load_molecule_density_RDG1();
void load_molecule_density_RDG2();
void save_molecule_density_RDG();
void RDG_cube_convet_option_setting_cb(Fl_Widget*, void*);
/*****************************************************************************
Visualzie density or orbitals.
******************************************************************************/
void cube1_load_win_cb(Fl_Widget*, void*);
void cube1_close_win_cb(Fl_Widget*, void*);
/*****************************************************************************
Visualzie density or orbital in pairs, like HOMO, LOMO.
******************************************************************************/
void cube2_load_win_cb(Fl_Widget*, void*);
void cube2_close_win_cb(Fl_Widget*, void*);
void cube2_open_cubeA_cb(Fl_Widget*, void*);
void cube2_open_cubeB_cb(Fl_Widget*, void*);
void cube2_bounding_box_cb(Fl_Widget* mywid, void*);
void cube2_representation_cb(Fl_Widget* mywid, void*);
void cube2_slider_contourlines_cb(Fl_Widget* mywid, void*);
void cube2_slider_opacity_cb(Fl_Widget* mywid, void*);
void cube2_slider_iso_low_cb(Fl_Widget* mywid, void*);
void cube2_slider_iso_high_cb(Fl_Widget* mywid, void*);
void cube2_slider_sca_low_cb(Fl_Widget* mywid, void*);
void cube2_slider_sca_high_cb(Fl_Widget* mywid, void*);
void cube2_slider_bscale_cb(Fl_Widget* mywid, void*);
void cube2_slider_hbscale_cb(Fl_Widget* mywid, void*);
void cube2_screenshot_save_cb(Fl_Widget*, void*);
void cube2_vtkwin_background_cb(Fl_Widget*, void*);
void cube2_save_parameter_cb(Fl_Widget*, void*);
void cube2_load_parameter_cb(Fl_Widget*, void*);
/*****************************************************************************
Visualize the GPV-NAMD output
Single Trajectory.
******************************************************************************/
void namd_load_win_cb(Fl_Widget*, void*);
void namd_close_win_cb(Fl_Widget*, void*);
void namd_load_log_file_cb(Fl_Widget*, void*);
void namd_load_log();
void namd_load_all_files_cb(Fl_Widget*, void*);
void namd_load_xyz_file_cb(Fl_Widget*, void*);
void namd_load_xyz();
void namd_label_switch_cb(Fl_Widget* mywidget, void* data);
void namd_molecule_setting_display_cb(Fl_Widget* mywidget, void* data);
void namd_slider_mol_struct_cb(Fl_Widget* mywidget, void* data);
void namd_animation_switch_xyz_mol_cb(Fl_Widget* mywid, void* data);
void namd_animation_timeout_xyz_cb(void* data);
void namd_deltat_cb(Fl_Widget*, void*);
void namd_vtk_win_background_cb(Fl_Widget*, void*);
void namd_animation_screenshot_save_cb(Fl_Widget* mywid, void* data);
void namd_animation_timeout_screenshot_save_cb(void* data);
void namd_screenshot_save_cb(Fl_Widget*, void*);
void namd_load_pes_cb(Fl_Widget*, void*);
void namd_load_popu_cb(Fl_Widget*, void*);
void namd_load_nact_cb(Fl_Widget*, void*);
void namd_load_prob_cb(Fl_Widget*, void*);
void namd_bond_len_cb(Fl_Widget*, void*);
void namd_save_png_pes_cb(Fl_Widget*, void*);
void namd_save_png_popu_cb(Fl_Widget*, void*);
void namd_save_png_nact_cb(Fl_Widget*, void*);
void namd_save_png_prob_cb(Fl_Widget*, void*);
void namd_save_png_lbond_cb(Fl_Widget*, void*);
void namd_pes_showlegend_cb(Fl_Widget* mywidget, void*);
void namd_popu_showlegend_cb(Fl_Widget* mywidget, void*);
void namd_nact_showlegend_cb(Fl_Widget* mywidget, void*);
void namd_prob_showlegend_cb(Fl_Widget* mywidget, void*);
void namd_lbond_showlegend_cb(Fl_Widget* mywidget, void*);
void namd_nact_sel_cb(Fl_Widget* mywidget, void* data);
void namd_prob_sel_cb(Fl_Widget* mywidget, void* data);
void namd_lbond_atom1_sel_cb(Fl_Widget* mywidget, void* data);
void namd_lbond_atom2_sel_cb(Fl_Widget* mywidget, void* data);
void calculate_bond_len();
void namd_plot_avg_popu_cb(Fl_Widget* mywidget, void* data);
void namd_load_avg_popu_cb(Fl_Widget*, void*);
void namd_close_win_avg_popu_cb(Fl_Widget*, void*);
void namd_avg_popu_showlegend_cb(Fl_Widget* mywidget, void*);
void namd_avg_popu_dt_cb(Fl_Widget* mywidget, void*);
void namd_save_png_avg_popu_cb(Fl_Widget*, void*);
/*****************************************************************************
Plot Density of States
******************************************************************************/
void plds_load_win_cb(Fl_Widget*, void*);
void plds_close_win_cb(Fl_Widget*, void*);
void plds_load_dos_cb(Fl_Widget*, void*);
void plds_load_spect_cb(Fl_Widget*, void*);
void plds_dos_showlegend_cb(Fl_Widget* mywidget, void*);
void plds_spect_showlegend_cb(Fl_Widget* mywidget, void*);
void plds_dos_lorentzian_cb(Fl_Widget* mywidget, void*);
void plds_spect_lorentzian_cb(Fl_Widget* mywidget, void*);
void plds_dos_norm_cb(Fl_Widget* mywidget, void*);
void plds_spect_norm_cb(Fl_Widget* mywidget, void*);
void plds_dos_sigma_cb(Fl_Widget* mywidget, void* data);
void plds_spect_sigma_cb(Fl_Widget* mywidget, void* data);
void plds_save_png_dos_cb(Fl_Widget*, void*);
void plds_save_png_spect_cb(Fl_Widget*, void*);
/*****************************************************************************
extract rwf dumped files.
******************************************************************************/
void rwf_extract_load_cb(Fl_Widget* widget, void* data);
void rwf_extract_close_cb(Fl_Widget* widget, void* data);
void rwf_extract_load_log_cb(Fl_Widget* widget, void* data);
void rwf_extract_option_cb(Fl_Widget* widget, void* data);
void rwf_extract_load_rwf_cb(Fl_Widget* widget, void* data);
void rwf_extract_save_dir_cb(Fl_Widget* widget, void* data);
void rwf_extract_begin_cb(Fl_Widget* widget, void* data);
/*****************************************************************************
Transition Density Matrix Analysis
******************************************************************************/
void tdm_ana_load_cb(Fl_Widget* widget, void* data);
void tdm_ana_close_cb(Fl_Widget* widget, void* data);
void tdm_ana_load_overlap_cb(Fl_Widget* widget, void* data);
void tdm_ana_load_fchk_cb(Fl_Widget* widget, void* data);
void tdm_ana_load_tdm_cb(Fl_Widget* widget, void* data);
void tdm_ana_option_cb(Fl_Widget* widget, void* data);
void tdm_ana_save_dir_cb(Fl_Widget* widget, void* data);
void tdm_ana_begin_cb(Fl_Widget* widget, void* data);
/*****************************************************************************
Interface with fchk
******************************************************************************/
void fchk_int_load_cb(Fl_Widget* widget, void* data);
void fchk_int_close_cb(Fl_Widget*, void*);
void fchk_int_load_fchk_cb(Fl_Widget* widget, void* data);
void fchk_int_load_log_cb(Fl_Widget* widget, void* data);
void fchk_int_load_mtcoe_cb(Fl_Widget* widget, void* data);
void fchk_int_load_mteigen_cb(Fl_Widget* widget, void* data);
void fchk_int_save_dir_cb(Fl_Widget* widget, void* data);
void fchk_int_method_option_cb(Fl_Widget* widget, void* data);
void fchk_int_option_cb(Fl_Widget* widget, void* data);
void fchk_int_begin_cb(Fl_Widget*, void*);
/*****************************************************************************
Interface with wfx
******************************************************************************/
void wfx_int_load_cb(Fl_Widget* widget, void* data);
void wfx_int_close_cb(Fl_Widget*, void*);
void wfx_int_load_wfx_cb(Fl_Widget* widget, void* data);
void wfx_int_save_dir_cb(Fl_Widget* widget, void* data);
void wfx_int_option_cb(Fl_Widget* widget, void* data);
void wfx_int_option_method_cb(Fl_Widget* widget, void* data);
void wfx_int_option_orbital_cb(Fl_Widget* widget, void* data);
void wfx_int_option_density_cb(Fl_Widget* widget, void* data);
void wfx_int_option_quality_cb(Fl_Widget* widget, void* data);
void wfx_int_begin_cb(Fl_Widget*, void*);
/*****************************************************************************
Related with GPVAnaDM
******************************************************************************/
void dm_ana_load_cb(Fl_Widget* widget, void* data);
void dm_ana_close_cb(Fl_Widget* widget, void* data);
void dm_ana_load_overlap_cb(Fl_Widget* widget, void* data);
void dm_ana_load_DMalpha_cb(Fl_Widget* widget, void* data);
void dm_ana_load_DMbeta_cb(Fl_Widget* widget, void* data);
void dm_ana_load_MOalpha_cb(Fl_Widget* widget, void* data);
void dm_ana_load_MObeta_cb(Fl_Widget* widget, void* data);
void dm_ana_load_DMfchk_cb(Fl_Widget* widget, void* data);
void dm_ana_option_cb(Fl_Widget* widget, void* data);
void dm_ana_save_dir_cb(Fl_Widget* widget, void* data);
void dm_ana_begin_cb(Fl_Widget* widget, void* data);
/*****************************************************************************
Related with Image2AVI
******************************************************************************/
void img2avi_load_cb(Fl_Widget* widget, void* data);
void img2avi_close_cb(Fl_Widget* widget, void* data);
void img2avi_quality_cb(Fl_Widget* widget, void* data);
void img2avi_frate_cb(Fl_Widget* widget, void* data);
void img2avi_load_img_cb(Fl_Widget* widget, void* data);
void img2avi_save_video_cb(Fl_Widget* widget, void* data);


#endif

#endif
