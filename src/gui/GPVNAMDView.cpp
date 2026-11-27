/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "AllGPViewFunc.h"
#include "fltknamdview.h"
#include "DisplayMolecule.h"
#include "MainGUI.h"
#include "ReadG09log.h"
#include "ReadMDxyz.h"
#include "ChartPlot.h"
#include "GenFunc.h"

using namespace std;
// fltk
extern fltkgui* myfltkgui;
fltknamdview* myfltknamdwin;
// vtk
extern vtkRenderWindow* gpvrenwin;
extern DisplayMolecule* mydisplay;
DisplayMolecule* mydisplaynamd;
// vtk scatter plot
vtkContextView* namdpesview;
chartplot* namdpesplot;
vtkContextView* namdpopuview;
chartplot* namdpopuplot;
vtkContextView* namdnactview;
chartplot* namdnactplot;
vtkContextView* namdprobview;
chartplot* namdprobplot;
vtkContextView* namdlbondview;
chartplot* namdlbondplot;
vtkContextView* namdavgpopuview;
chartplot* namdavgpopuplot;
// files
string mylogfilename12;
string myxyzfilename12;
string mypopufilename12;
string mynactfilename12;
string myprobfilename12;
string mypesfilename12;
string myavgpopufilename12;
char* myfilename12;
char* mypespngfile12;
char* mypopupngfile12;
char* mynactpngfile12;
char* myprobpngfile12;
char* mylbondpngfile12;
char* myavgpopupngfile12;
char* mycurrdir12;
// parameters
int natoms12 = 0;
int nstates12 = 1;
int nmolecules12 = 3;
int select_mol12 = 1;
int md_mol_num12 = 0;
int nact_sel = 0;
int prob_sel = 0;
vector<int> atn12;
vector<double> xx12, yy12, zz12;
vector<double> lbond12;
int lbatom1 = 1;
int lbatom2 = 2;
double namddt = 1.0;
double namddt2 = 1.0;
/*****************************************************************************
callback: load the fltk window
******************************************************************************/
void namd_load_win_cb(Fl_Widget*, void*)
{
	myfltkgui->setting_deactivate_mol_tab();
	//myfltkgui->deactivate_menu_item("Tools/Plot DOS and Spectrum");
	//myfltkgui->deactivate_menu_item("Tools/Visualize a Pair of Cubes");
	//myfltkgui->deactivate_menu_item("Tools/Transition Density Matrix");
	//myfltkgui->deactivate_menu_item("Tools/View GPV-NonAdiabaticMD");
	//myfltkgui->deactivate_menu_item("File/Open a File");
	//myfltkgui->deactivate_menu_item("File/Save Single Screenshot");
	myfltkgui->setting_activate_groups(999);
	//delete mydisplay;
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	Fl::remove_timeout(namd_animation_timeout_screenshot_save_cb);
	// fltk
	myfltknamdwin = new fltknamdview();
	myfltknamdwin->deactivate_tabs();
	myfltknamdwin->deactivate_but_animation();
	myfltknamdwin->deactivate_slider();
	// vtk
	if (mydisplay != NULL)
	{
		mydisplay->enable_off_axes_widget();
		delete mydisplay;
	}
	mydisplaynamd = new DisplayMolecule(gpvrenwin);
	mydisplaynamd->reset();
	mydisplaynamd->reset_win_size(400, 300);
}
/*****************************************************************************
callback: close the fltk window
******************************************************************************/
void namd_close_win_cb(Fl_Widget*, void*)
{
	if (fl_ask("Do you really want to exit?"))
	{
		exit(0);
		//myfltkgui->activate_menu_item("Tools/Visualize a Pair of Cubes");
		//myfltkgui->activate_menu_item("Tools/Transition Density Matrix");
		//myfltkgui->activate_menu_item("Tools/View GPV-NonAdiabaticMD");
		//myfltkgui->activate_menu_item("File/Open a File");
		//myfltkgui->activate_menu_item("File/Save Single Screenshot");
		//myfltkgui->activate_menu_item("Tools/Plot DOS and Spectrum");
		myfltkgui->setting_activate_mol_tab();
		// fltk
		Fl::remove_timeout(namd_animation_timeout_xyz_cb);
		delete myfltknamdwin;
		// vtk
		if (mydisplaynamd != NULL)
		{
			mydisplaynamd->enable_off_axes_widget();
			delete mydisplaynamd;
		}
		mydisplay = new DisplayMolecule(gpvrenwin, 0);
		if (namdpesplot != NULL && namdpesview != NULL)
		{
			namdpesview->Delete();
			delete namdpesplot;
		}
		if (namdpopuplot != NULL && namdpopuview != NULL)
		{
			delete namdpopuplot;
			namdpopuview->Delete();
		}
		if (namdnactplot != NULL && namdnactview != NULL)
		{
			delete namdnactplot;
			namdnactview->Delete();
		}
		if (namdprobplot != NULL && namdprobview != NULL)
		{
			delete namdprobplot;
			namdprobview->Delete();
		}
		if (namdlbondplot != NULL && namdlbondview != NULL)
		{
			delete namdlbondplot;
			namdlbondview->Delete();
		}
	}
}
/*****************************************************************************
callback: load the log file
******************************************************************************/
void namd_load_log_file_cb(Fl_Widget*, void*)
{
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	if (mydisplaynamd != NULL)
	{
		mydisplaynamd->enable_off_axes_widget();
		delete mydisplaynamd;
	}
	mydisplaynamd = new DisplayMolecule(gpvrenwin);
	mydisplaynamd->reset();
	mydisplaynamd->reset_win_size(400, 300);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		myfltknamdwin->deactivate_tabs();
		return;
	}
	myfltknamdwin->activate_tabs();
	myfltknamdwin->deactivate_but_animation();
	myfltknamdwin->deactivate_slider();
	mylogfilename12 = (string)myfilechooser->filename();
	cout << "read " << mylogfilename12 << endl;

	namd_load_log();
}
/*****************************************************************************
Function: Read .log file. Display the molecules in VTK.
******************************************************************************/
void namd_load_log()
{
	natoms12 = 0;
	atn12.clear();
	xx12.clear();
	yy12.clear();
	zz12.clear();
	lbatom1 = 1;
	lbatom2 = 2;
	myfltknamdwin->reset_mol_set(namddt);
	// read files and display molecules
	if (fl_filename_match(mylogfilename12.c_str(), "*.log") || fl_filename_match(mylogfilename12.c_str(), "*.out"))
	{
		cout << "File type matchs *.log" << endl;
		// read data
		readg09log tmpreadlog;
		tmpreadlog.g09logpathfile = mylogfilename12;
		if (tmpreadlog.g09_set())
		{
			natoms12 = tmpreadlog.g09_0001();
			nstates12 = tmpreadlog.g09_0002();
			if (natoms12 == 0)
			{
				Fl::error("No molecule found!");
				return;
			}
			tmpreadlog.g09_0004(1, atn12, xx12, yy12, zz12);
		}
		if (natoms12 != 0)
		{
			cout << "Total number of atoms in each molecule = " << natoms12 << endl;
			cout << "Total number of States = " << nstates12+1 << endl;
			mydisplaynamd->gjf_log_xyz(atn12.size() / natoms12 - 1, natoms12, atn12, xx12, yy12, zz12, 0, 1);
		}

	}
	else
	{
		Fl::error("File type doesn't match!");
		return;
	}
}
/*****************************************************************************
callback: load the log file
******************************************************************************/
void namd_load_all_files_cb(Fl_Widget*, void*)
{
	//delete mydisplay;
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	Fl::remove_timeout(namd_animation_timeout_screenshot_save_cb);
	myfltknamdwin->deactivate_but_animation();
	// choose the folder
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_DIRECTORY);
	if (mycurrdir12 != NULL)
	{
		mychooser->directory(mycurrdir12);
	}
	mychooser->title("Save ScreenShots");
	mychooser->show();
	mycurrdir12 = (char *)mychooser->filename();
	// check if select cancel
	if (mychooser->count() == 0) return;

	nact_sel = 0;
	prob_sel = 0;
	atn12.clear();
	xx12.clear();
	yy12.clear();
	zz12.clear();
	lbatom1 = 1;
	lbatom2 = 2;
	
	// geometry
	if (mydisplaynamd != NULL)
	{
		mydisplaynamd->enable_off_axes_widget();
		delete mydisplaynamd;
	}
	mydisplaynamd = new DisplayMolecule(gpvrenwin);
	mydisplaynamd->reset();
	mydisplaynamd->reset_win_size(400, 300);

	myfltknamdwin->activate_but_animation();
	myfltknamdwin->activate_slider();

	myxyzfilename12 = (string)mychooser->filename();
	myxyzfilename12.append("/gpv_geom_ang.xyz");
	cout << "read " << myxyzfilename12 << endl;

	namd_load_xyz();
	// PES
	mypesfilename12 = (string)mychooser->filename();
	mypesfilename12.append("/gpv_en.txt");
	cout << "read " << mypesfilename12 << endl;

	if (namdpesplot != NULL && namdpesview != NULL)
	{
		delete namdpesplot;
		namdpesview->Delete();
	}
	namdpesview = vtkContextView::New();
	namdpesplot = new chartplot(namdpesview);
	myfltknamdwin->reset_pes_set();
	namdpesplot->plotpes(mypesfilename12, nmolecules12, nstates12, true, namddt);
	// popu
	mypopufilename12 = (string)mychooser->filename();
	mypopufilename12.append("/gpv_popu.txt");
	cout << "read " << mypopufilename12 << endl;

	if (namdpopuplot != NULL && namdpopuview != NULL)
	{
		delete namdpopuplot;
		namdpopuview->Delete();
	}
	namdpopuview = vtkContextView::New();
	namdpopuplot = new chartplot(namdpopuview);

	myfltknamdwin->reset_popu_set();
	namdpopuplot->plotpopu(mypopufilename12, nmolecules12, nstates12, true, namddt);
	// nact 
	mynactfilename12 = (string)mychooser->filename();
	mynactfilename12.append("/gpv_nact_plot.txt");
	cout << "read " << mynactfilename12 << endl;

	if (namdnactplot != NULL && namdnactview != NULL)
	{
		delete namdnactplot;
		namdnactview->Delete();
	}
	namdnactview = vtkContextView::New();
	namdnactplot = new chartplot(namdnactview);

	myfltknamdwin->reset_nact_set();
	namdnactplot->plotnact(mynactfilename12, nmolecules12, nstates12, true, namddt);
	// prob
	myprobfilename12 = (string)mychooser->filename();
	myprobfilename12.append("/gpv_prob.txt");
	cout << "read " << myprobfilename12 << endl;

	if (namdprobplot != NULL && namdprobview != NULL)
	{
		delete namdprobplot;
		namdprobview->Delete();
	}
	namdprobview = vtkContextView::New();
	namdprobplot = new chartplot(namdprobview);

	myfltknamdwin->reset_prob_set();
	namdprobplot->plotprob(myprobfilename12, nmolecules12, nstates12, true, namddt);
	// bond len
	if (namdlbondplot != NULL && namdlbondview != NULL)
	{
		delete namdlbondplot;
		namdlbondview->Delete();
	}
	namdlbondview = vtkContextView::New();
	namdlbondplot = new chartplot(namdlbondview);

	myfltknamdwin->reset_lbond_set();
	calculate_bond_len();
	namdlbondplot->plotlbond(lbond12, nmolecules12, nstates12, true, namddt);
}
/*****************************************************************************
callback: load the xyz file
******************************************************************************/
void namd_load_xyz_file_cb(Fl_Widget*, void*)
{
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	if (mydisplaynamd != NULL)
	{
		mydisplaynamd->enable_off_axes_widget();
		delete mydisplaynamd;
	}
	mydisplaynamd = new DisplayMolecule(gpvrenwin);
	mydisplaynamd->reset();
	mydisplaynamd->reset_win_size(400, 300);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		myfltknamdwin->deactivate_but_animation();
		myfltknamdwin->deactivate_slider();
		return;
	}
	myfltknamdwin->activate_but_animation();
	myfltknamdwin->activate_slider();

	myxyzfilename12 = (char*)myfilechooser->filename();
	cout << "read " << myxyzfilename12 << endl;

	namd_load_xyz();
}
/*****************************************************************************
Function: Read .xyz file. Display the molecules in VTK.
******************************************************************************/
void namd_load_xyz()
{
	select_mol12 = 1;
	nmolecules12 = 3;
	md_mol_num12 = 0;
	natoms12 = 0;
	atn12.clear();
	xx12.clear();
	yy12.clear();
	zz12.clear();
	myfltknamdwin->reset_mol_set(namddt);
	// read files and display molecules
	if (fl_filename_match(myxyzfilename12.c_str(), "*.xyz"))
	{
		vector<int> moln;
		cout << "File type matches *.xyz" << endl;
		cout << "read " << myxyzfilename12 << endl;
		// read data
		readmdxyzfile tmpreadxyz;
		tmpreadxyz.mdxyzpathfile = myxyzfilename12;
		if (tmpreadxyz.mdxyz_set())
		{
			tmpreadxyz.mdxyz_0001(moln, atn12, xx12, yy12, zz12);
			natoms12 = moln.at(0);
			if (natoms12 == 0)
			{
				Fl::error("No molecule found!");
				return;
			}
		}
		nmolecules12 = atn12.size() / natoms12;
		if (atn12.size() != 0)
		{
			cout << "Total number of molecules = " << atn12.size() / natoms12 << endl;
			cout << "Total number of atoms in each molecule = " << natoms12 << endl;

			myfltknamdwin->set_mol_slider(nmolecules12, namddt);
			mydisplaynamd->gjf_log_xyz(0, natoms12, atn12, xx12, yy12, zz12, 0, 0);
		}
	}
	else
	{
		Fl::error("File type doesn't match!");
		return;
	}
}
/*****************************************************************************
Callback: Show/hide the labels for atoms.
******************************************************************************/
void namd_label_switch_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	if (mydisplaynamd != NULL)
	{
		mydisplaynamd->sh_atlabels((int)tmpwidget->value());
	}
}
/*****************************************************************************
Callback: Reset the method to display a molecule.
******************************************************************************/
void namd_molecule_setting_display_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Choice* tmpwidget = (Fl_Choice*)mywidget;
	if (mydisplaynamd != NULL)
	{
		mydisplaynamd->gjflogxyz_setting(tmpwidget->value() + 1);
	}
}
/*****************************************************************************
Callback: Change the molecular structure to display. Useful for .log and .xyz
******************************************************************************/
void namd_slider_mol_struct_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Slider* myslider = (Fl_Value_Slider*)mywidget;
	if (mydisplaynamd != NULL)
	{
		mydisplaynamd->gjf_log_xyz(myslider->value() - 1, natoms12, atn12, xx12, yy12, zz12, 0, 0);
	}
	double num;
	num = (double)myslider->value()/namddt;
	select_mol12 = (int)num;
	if (namdpesplot != NULL)
	{
		namdpesplot->plotpesdy(select_mol12, nstates12, namddt);
	}
	if (namdpopuplot != NULL)
	{
		namdpopuplot->plotpopudy(select_mol12, nstates12, namddt);
	}
	if (namdnactplot != NULL)
	{
		namdnactplot->plotnactdy(nmolecules12, select_mol12, nstates12, nact_sel, namddt);
	}
	if (namdprobplot != NULL)
	{
		namdprobplot->plotprobdy(nmolecules12, select_mol12, nstates12, prob_sel, namddt);
	}
	if (namdlbondplot != NULL)
	{
		calculate_bond_len();
		namdlbondplot->plotlbonddy(lbond12, nmolecules12, select_mol12, namddt);
	}
}
/*****************************************************************************
Callback: Begin/Stop the animation. (Use the timeout in FLTK)
add_timeout
******************************************************************************/
void namd_animation_switch_xyz_mol_cb(Fl_Widget* mywid, void* data)
{
	int num1;
	Fl_Check_Button* mycheck = (Fl_Check_Button*)mywid;
	num1 = (int)mycheck->value();
	if (num1)
	{
		Fl::remove_timeout(animation_timeout_xyz_cb);
		Fl::remove_timeout(animation_timeout_screenshot_save_cb);
		Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
		Fl::remove_timeout(namd_animation_timeout_xyz_cb);
		Fl::remove_timeout(namd_animation_timeout_screenshot_save_cb);

		Fl::add_timeout(0.01, namd_animation_timeout_xyz_cb);
	}
	else
	{
		myfltknamdwin->set_mol_anibut_slider(0, select_mol12, namddt);
		Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	}
}
/*****************************************************************************
Callback: Repeat the timeout.
******************************************************************************/
void namd_animation_timeout_xyz_cb(void* data)
{
	if (select_mol12 >= nmolecules12)
	{
		select_mol12 = 1;
	}
	myfltknamdwin->set_mol_anibut_slider(1, select_mol12, namddt);
	if (mydisplaynamd != NULL)
	{
		mydisplaynamd->gjf_log_xyz(select_mol12, natoms12, atn12, xx12, yy12, zz12, 0, 0);
	}
	if (namdpesplot != NULL)
	{
		namdpesplot->plotpesdy(select_mol12, nstates12, namddt);
	}
	if (namdpopuplot != NULL)
	{
		namdpopuplot->plotpopudy(select_mol12, nstates12, namddt);
	}
	if (namdnactplot != NULL)
	{
		namdnactplot->plotnactdy(nmolecules12, select_mol12, nstates12, nact_sel, namddt);
	}
	if (namdprobplot != NULL)
	{
		namdprobplot->plotprobdy(nmolecules12, select_mol12, nstates12, prob_sel, namddt);
	}
	if (namdlbondplot != NULL)
	{
		calculate_bond_len();
		namdlbondplot->plotlbonddy(lbond12, nmolecules12, select_mol12, namddt);
	}

	select_mol12 = select_mol12 + 1;
	
	Fl::repeat_timeout(0.01, namd_animation_timeout_xyz_cb, data);
}
/******************************************************************************
reset the namddt
******************************************************************************/
void namd_deltat_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Input* tmpwidget = (Fl_Value_Input*)mywidget;
	namddt = (double)tmpwidget->value();
	if (myfltknamdwin != NULL)
	{
		myfltknamdwin->set_mol_slider(nmolecules12, namddt);
	}
	if (namdpesplot != NULL)
	{
		namdpesplot->plotpesdy(select_mol12, nstates12, namddt);
	}
	if (namdpopuplot != NULL)
	{
		namdpopuplot->plotpopudy(select_mol12, nstates12, namddt);
	}
	if (namdnactplot != NULL)
	{
		namdnactplot->plotnactdy(nmolecules12, select_mol12, nstates12, nact_sel, namddt);
	}
	if (namdprobplot != NULL)
	{
		namdprobplot->plotprobdy(nmolecules12, select_mol12, nstates12, prob_sel, namddt);
	}
	if (namdlbondplot != NULL)
	{
		calculate_bond_len();
		namdlbondplot->plotlbonddy(lbond12, nmolecules12, select_mol12, namddt);
	}
}
/******************************************************************************
Callback: Set the background color for vtk window
******************************************************************************/
void namd_vtk_win_background_cb(Fl_Widget*, void*)
{
	mydisplaynamd->background_color();
}
/*****************************************************************************
Callback: To save all screenshots. (Timeout in FLTK)
******************************************************************************/
void namd_animation_screenshot_save_cb(Fl_Widget* mywid, void* data)
{
	// choose the file
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_DIRECTORY);
	mychooser->title("Save ScreenShots");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)
	{
		return;
	}
	myfilename12 = (char*)mychooser->filename();
	// reset parameters.
	md_mol_num12 = 1;
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	select_mol12 = 1;

	Fl::add_timeout(0.01, namd_animation_timeout_screenshot_save_cb);
}
/*****************************************************************************
Callback: Save all ScreenShots (Repeat timeout)
******************************************************************************/
void namd_animation_timeout_screenshot_save_cb(void* data)
{
	if (md_mol_num12 == nmolecules12)
	{
		myfltkgui->setting_molslider_xyz_animation(3, 1);
		Fl::remove_timeout(namd_animation_timeout_screenshot_save_cb);
		return;
	}
	// The filename
	string tmpstr = (string)myfilename12;
	tmpstr.append("/p");
	tmpstr.append(inttostring(md_mol_num12 + 1));
	tmpstr.append(".png");
	char * tmpchar = new char[tmpstr.size() + 1];
	strcpy(tmpchar, tmpstr.c_str());
	cout << "write " << tmpstr << endl;

	myfltknamdwin->set_mol_anibut_slider(2, md_mol_num12, namddt);
	if (mydisplaynamd != NULL)
	{
		mydisplaynamd->gjf_log_xyz(md_mol_num12, natoms12, atn12, xx12, yy12, zz12, 0, 0);
		mydisplaynamd->window2image2(tmpchar); // write .png
	}

	md_mol_num12++;
	Fl::repeat_timeout(0.01, namd_animation_timeout_screenshot_save_cb, data);

	delete[] tmpchar;
}
/*****************************************************************************
Callback: Save the screenshot
******************************************************************************/
void namd_screenshot_save_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("Untitled.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0) return;
	myfilename12 = (char*)mychooser->filename();
	if (!fl_filename_match(myfilename12, "*.png"))
	{
		string tmpstr = (string)myfilename12;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		myfilename12 = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(myfilename12);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		if (mydisplaynamd != NULL)
		{
			mydisplaynamd->window2image2(myfilename12); // Write .png
		}
	}
}
/*****************************************************************************
Callback: load PES file
******************************************************************************/
void namd_load_pes_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	mypesfilename12 = (char*)myfilechooser->filename();
	cout << "read " << mypesfilename12 << endl;
	
	if (namdpesplot != NULL && namdpesview != NULL)
	{
		delete namdpesplot;
		namdpesview->Delete();
	}
	namdpesview = vtkContextView::New();
	namdpesplot = new chartplot(namdpesview);
	
	myfltknamdwin->reset_pes_set();
	namdpesplot->plotpes(mypesfilename12, nmolecules12, nstates12, true, namddt);
}
/*****************************************************************************
Callback: load Populations file
******************************************************************************/
void namd_load_popu_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	mypopufilename12 = (char*)myfilechooser->filename();
	cout << "read " << mypopufilename12 << endl;

	if (namdpopuplot != NULL && namdpopuview != NULL)
	{
		delete namdpopuplot;
		namdpopuview->Delete();
	}
	namdpopuview = vtkContextView::New();
	namdpopuplot = new chartplot(namdpopuview);

	myfltknamdwin->reset_popu_set();
	namdpopuplot->plotpopu(mypopufilename12, nmolecules12, nstates12, true, namddt);
}
/*****************************************************************************
Callback: load nact file
******************************************************************************/
void namd_load_nact_cb(Fl_Widget*, void*)
{
	nact_sel = 0;

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	mynactfilename12 = (char*)myfilechooser->filename();
	cout << "read " << mynactfilename12 << endl;

	if (namdnactplot != NULL && namdnactview != NULL)
	{
		delete namdnactplot;
		namdnactview->Delete();
	}
	namdnactview = vtkContextView::New();
	namdnactplot = new chartplot(namdnactview);

	myfltknamdwin->reset_nact_set();
	namdnactplot->plotnact(mynactfilename12, nmolecules12, nstates12, true, namddt);
}
/*****************************************************************************
Callback: load prob file
******************************************************************************/
void namd_load_prob_cb(Fl_Widget*, void*)
{
	prob_sel = 0;

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	myprobfilename12 = (char*)myfilechooser->filename();
	cout << "read " << myprobfilename12 << endl;

	if (namdprobplot != NULL && namdprobview != NULL)
	{
		delete namdprobplot;
		namdprobview->Delete();
	}
	namdprobview = vtkContextView::New();
	namdprobplot = new chartplot(namdprobview);

	myfltknamdwin->reset_prob_set();
	namdprobplot->plotprob(myprobfilename12, nmolecules12, nstates12, true, namddt);
}
/*****************************************************************************
Callback: load bond length
******************************************************************************/
void namd_bond_len_cb(Fl_Widget*, void*)
{
	lbatom1 = 1;
	lbatom2 = 2;

	if (namdlbondplot != NULL && namdlbondview != NULL)
	{
		delete namdlbondplot;
		namdlbondview->Delete();
	}
	namdlbondview = vtkContextView::New();
	namdlbondplot = new chartplot(namdlbondview);

	myfltknamdwin->reset_lbond_set();
	calculate_bond_len();
	namdlbondplot->plotlbond(lbond12, nmolecules12, nstates12, true, namddt);
}
/*****************************************************************************
Callback: save pes png
******************************************************************************/
void namd_save_png_pes_cb(Fl_Widget*, void*)
{
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	Fl::remove_timeout(namd_animation_timeout_screenshot_save_cb);

	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("pes.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	mypespngfile12 = (char*)mychooser->filename();
	if (!fl_filename_match(mypespngfile12, "*.png"))
	{
		string tmpstr = (string)mypespngfile12;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		mypespngfile12 = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mypespngfile12);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		if (namdpesplot != NULL)
		{
			namdpesplot->gpv_cp_save_png(mypespngfile12); // Write .png
		}
	}
}
/*****************************************************************************
Callback: save popu png
******************************************************************************/
void namd_save_png_popu_cb(Fl_Widget*, void*)
{
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	Fl::remove_timeout(namd_animation_timeout_screenshot_save_cb);

	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("popu.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	mypopupngfile12 = (char*)mychooser->filename();
	if (!fl_filename_match(mypopupngfile12, "*.png"))
	{
		string tmpstr = (string)mypopupngfile12;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		mypopupngfile12 = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mypopupngfile12);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		if (namdpopuplot != NULL)
		{
			namdpopuplot->gpv_cp_save_png(mypopupngfile12); // Write .png
		}
	}
}
/*****************************************************************************
Callback: save nact png
******************************************************************************/
void namd_save_png_nact_cb(Fl_Widget*, void*)
{
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	Fl::remove_timeout(namd_animation_timeout_screenshot_save_cb);

	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("nact.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	mynactpngfile12 = (char*)mychooser->filename();
	if (!fl_filename_match(mynactpngfile12, "*.png"))
	{
		string tmpstr = (string)mynactpngfile12;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		mynactpngfile12 = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mynactpngfile12);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		if (namdnactplot)
		{
			namdnactplot->gpv_cp_save_png(mynactpngfile12); // Write .png
		}
	}
}
/*****************************************************************************
Callback: save prob png
******************************************************************************/
void namd_save_png_prob_cb(Fl_Widget*, void*)
{
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	Fl::remove_timeout(namd_animation_timeout_screenshot_save_cb);

	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("prob.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	myprobpngfile12 = (char*)mychooser->filename();
	if (!fl_filename_match(myprobpngfile12, "*.png"))
	{
		string tmpstr = (string)myprobpngfile12;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		myprobpngfile12 = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(myprobpngfile12);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		if (namdprobplot != NULL)
		{
			namdprobplot->gpv_cp_save_png(myprobpngfile12); // Write .png
		}
	}
}
/*****************************************************************************
Callback: save bond length png
******************************************************************************/
void namd_save_png_lbond_cb(Fl_Widget*, void*)
{
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
	Fl::remove_timeout(namd_animation_timeout_xyz_cb);
	Fl::remove_timeout(namd_animation_timeout_screenshot_save_cb);

	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("bond_length.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	mylbondpngfile12 = (char*)mychooser->filename();
	if (!fl_filename_match(mylbondpngfile12, "*.png"))
	{
		string tmpstr = (string)mylbondpngfile12;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		mylbondpngfile12 = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(mylbondpngfile12);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		if (namdlbondplot != NULL)
		{
			namdlbondplot->gpv_cp_save_png(mylbondpngfile12); // Write .png
		}
	}
}
/*****************************************************************************
Callback: pes legend
******************************************************************************/
void namd_pes_showlegend_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	if (namdpesplot != NULL) namdpesplot->showlegend((int)tmpwidget->value());
}
/*****************************************************************************
Callback: popu legend
******************************************************************************/
void namd_popu_showlegend_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	if (namdpopuplot != NULL) namdpopuplot->showlegend((int)tmpwidget->value());
}
/*****************************************************************************
Callback: nact legend
******************************************************************************/
void namd_nact_showlegend_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	if (namdnactplot != NULL) namdnactplot->showlegend((int)tmpwidget->value());
}
/*****************************************************************************
Callback: prob legend
******************************************************************************/
void namd_prob_showlegend_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	if (namdprobplot != NULL) namdprobplot->showlegend((int)tmpwidget->value());
}
/*****************************************************************************
Callback: bond length legend
******************************************************************************/
void namd_lbond_showlegend_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	if (namdlbondplot != NULL) namdlbondplot->showlegend((int)tmpwidget->value());
}
/*****************************************************************************
Callback: chooose nact
******************************************************************************/
void namd_nact_sel_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Input* tmpwidget = (Fl_Value_Input*)mywidget;
	nact_sel = abs(tmpwidget->value());
	nact_sel = nact_sel % ((nstates12 + 1)*(nstates12 + 1));
	if (namdnactplot != NULL) namdnactplot->plotnactdy(nmolecules12, select_mol12, nstates12, nact_sel, namddt);
}
/*****************************************************************************
Callback: chooose prob
******************************************************************************/
void namd_prob_sel_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Input* tmpwidget = (Fl_Value_Input*)mywidget;
	prob_sel = abs(tmpwidget->value());
	prob_sel = prob_sel % ((nstates12 + 1));
	if (namdprobplot != NULL) namdprobplot->plotprobdy(nmolecules12, select_mol12, nstates12, prob_sel, namddt);
}
/*****************************************************************************
Callback: chooose lbond atom1
******************************************************************************/
void namd_lbond_atom1_sel_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Input* tmpwidget = (Fl_Value_Input*)mywidget;
	lbatom1 = abs(tmpwidget->value());
	lbatom1 = lbatom1 % (natoms12 + 1);
	if (lbatom1 <= 1)
	{
		lbatom1 = 1;
	}	
	if (namdlbondplot != NULL)
	{
		calculate_bond_len();
		namdlbondplot->plotlbonddy(lbond12, nmolecules12, select_mol12, namddt);
	}
}
/*****************************************************************************
Callback: chooose lbond atom2
******************************************************************************/
void namd_lbond_atom2_sel_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Input* tmpwidget = (Fl_Value_Input*)mywidget;
	lbatom2 = abs(tmpwidget->value());
	lbatom2 = lbatom2 % (natoms12 + 1);
	if (lbatom2 <= 1)
	{
		lbatom2 = 1;
	}
	if (namdlbondplot != NULL)
	{
		calculate_bond_len();
		namdlbondplot->plotlbonddy(lbond12, nmolecules12, select_mol12, namddt);
	}
}
/*****************************************************************************
calculate bond length
******************************************************************************/
void calculate_bond_len()
{
	lbond12.clear();
	for (int i = 0; i <= nmolecules12 - 1; i++)
	{
		double dx, dy, dz;
		dx = xx12.at(i*natoms12 + lbatom1 - 1) - xx12.at(i*natoms12 + lbatom2 - 1);
		dy = yy12.at(i*natoms12 + lbatom1 - 1) - yy12.at(i*natoms12 + lbatom2 - 1);
		dz = zz12.at(i*natoms12 + lbatom1 - 1) - zz12.at(i*natoms12 + lbatom2 - 1);
		lbond12.push_back(sqrt(dx*dx + dy*dy + dz*dz));
	}
}
/*****************************************************************************
load double window for plotting average populations.
******************************************************************************/
void namd_plot_avg_popu_cb(Fl_Widget* mywidget, void* data)
{
	myfltknamdwin->fltk_avg_popu();
	namdavgpopuview = vtkContextView::New();
	namdavgpopuplot = new chartplot(namdavgpopuview);
}
/*****************************************************************************
callback: close the fltk window
******************************************************************************/
void namd_close_win_avg_popu_cb(Fl_Widget*, void*)
{
	if (fl_ask("Do you really want to exit?"))
	{
		myfltknamdwin->fltk_avg_popu_close();
		// vtk
		if (namdavgpopuplot != NULL && namdavgpopuview != NULL)
		{
			delete namdavgpopuplot;
			namdavgpopuview->Delete();
		}
	}
}
/*****************************************************************************
Callback: load avergae Populations file
******************************************************************************/
void namd_load_avg_popu_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	myavgpopufilename12 = (char*)myfilechooser->filename();
	cout << "read " << myavgpopufilename12 << endl;

	delete namdavgpopuplot;
	namdavgpopuview->Delete();
	namdavgpopuview = vtkContextView::New();
	namdavgpopuplot = new chartplot(namdavgpopuview);

	myfltknamdwin->fltk_avg_popu_reset_legend();
	namdavgpopuplot->plotavgpopu(myavgpopufilename12, namddt2);
}
/*****************************************************************************
Callback: avg popu legend
******************************************************************************/
void namd_avg_popu_showlegend_cb(Fl_Widget* mywidget, void*)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	if (namdavgpopuplot != NULL) namdavgpopuplot->showlegend((int)tmpwidget->value());
}
/*****************************************************************************
Callback: avg popu delta t.
******************************************************************************/
void namd_avg_popu_dt_cb(Fl_Widget* mywidget, void*)
{
	Fl_Value_Input* tmpwidget = (Fl_Value_Input*)mywidget;
	namddt2 = (double)tmpwidget->value();
	namdavgpopuplot->replotavgpopu(myavgpopufilename12, namddt2);
}
/*****************************************************************************
Callback: save avg popu png
******************************************************************************/
void namd_save_png_avg_popu_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save ScreenShot");
	mychooser->directory(".");
	mychooser->preset_file("popu_avg.png");
	mychooser->filter("*.png");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)	return;
	myavgpopupngfile12 = (char*)mychooser->filename();
	if (!fl_filename_match(myavgpopupngfile12, "*.png"))
	{
		string tmpstr = (string)myavgpopupngfile12;
		tmpstr.append(".png");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		myavgpopupngfile12 = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(myavgpopupngfile12);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		if (namdavgpopuplot != NULL)
		{
			namdavgpopuplot->gpv_cp_save_png(myavgpopupngfile12); // Write .png 
		}
	}
}

#endif