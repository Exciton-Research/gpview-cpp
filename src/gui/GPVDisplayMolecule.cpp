/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "AllGPViewFunc.h"
#include "GenFunc.h"
#include "ReadG09log.h"
#include "ReadMDxyz.h"
#include "Readgjf.h"
#include "DisplayMolecule.h"
#include "MainGUI.h"
#include "ReadG09Cube.h"
#include "ReadG09fchk.h"
#include "ReadG09wfx.h"
#include "ReadGAMESSinp.h"
#include "ReadMOPACinp.h"
#include "ReadMOPROinp.h"
#include "ReadNWCheminp.h"
#include "ReadQcheminp.h"
#include "CubeSetting.h"
#include "ChartPlot.h"
#include <vtkRendererCollection.h>

using namespace std;
using namespace arma;
// fltk
extern fltkgui* myfltkgui;
extern cubedetailsetting* mycubedetail;
// vtk
extern vtkRenderWindow* gpvrenwin;
extern DisplayMolecule* mydisplay;
vtkContextView* dispmol2Dview;
chartplot* dispmol2Dchart;
// parameters
int select_mol = 200000000;
int md_mol_num = 0;
float animation_speed = 0.005;
char* myfilename;
namespace { string current_molecule_filename; }
string my_mol_log_filename;
char* dispmolavifilename;
int natoms = 0;
int nmolecules = 0;
vector<int> atn;
vector<double> xx, yy, zz;
vector<double> mullikencharge;
vector<double> dispmolscfen;
int contourlines = 3;
double cube_opacity = 0.3;
double value_contour_i = -0.05;
double value_contour_f = 0.05;
double value_scalars_i = -0.05;
double value_scalars_f = 0.05;
int cub_box_status = 1;
int dispmolrep = 0;
int cut_plane_status = 0;
double cutox = 0.0;
double cutoy = 0.0;
double cutoz = 0.0;
double cutvx = 1.0;
double cutvy = -1.0;
double cutvz = 0.0;
double hbscalefactor = 30.0;
double bscalefactor = 30.0;
int dispmolframerate = 20;
int dispmolquality = 2;
int dispmolbond = 0;
/*****************************************************************************
Callback: Browse a file (Choose a file)
******************************************************************************/
bool open_molecule_file(const string& path, string& error)
{
    ifstream input(path);
    if (!input || input.peek() == ifstream::traits_type::eof()) {
        error = "Cannot open an empty or unreadable file: " + path;
        return false;
    }
    const string::size_type dot = path.find_last_of('.');
    const string extension = dot == string::npos ? "" : path.substr(dot);
    const vector<string> supported = {".gjf", ".com", ".fchk", ".fch", ".wfx",
        ".gamin", ".inp", ".gukin", ".mop", ".mopcrt", ".mp", ".nw", ".qcin",
        ".log", ".out", ".xyz", ".pdb", ".cub", ".cube"};
    if (find(supported.begin(), supported.end(), extension) == supported.end()) {
        error = "Unsupported molecular file extension: " + extension;
        return false;
    }
    try {
        mydisplay->enable_off_axes_widget();
        delete mydisplay;
        Fl::remove_timeout(animation_timeout_xyz_cb);
        Fl::remove_timeout(animation_timeout_screenshot_save_cb);
        Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);
        mydisplay = new DisplayMolecule(gpvrenwin);
        mydisplay->reset();
        // File chooser storage ends with the dialog; the document owns this path.
        current_molecule_filename = path;
        myfilename = current_molecule_filename.data();
        myfltkgui->setting_reset();
        myfltkgui->setting_molslider_xyz_animation(999, 1);
        load_molecule_func();
        // Fit every newly opened document, including files selected in the GUI.
        vtkRendererCollection* renderers = gpvrenwin->GetRenderers();
        renderers->InitTraversal();
        while (vtkRenderer* renderer = renderers->GetNextItem())
            renderer->ResetCamera();
        gpvrenwin->Render();
        return true;
    } catch (const std::exception& failure) {
        error = "Unable to load " + path + ": " + failure.what();
        return false;
    }
}

void load_molecule_open_cb(Fl_Widget*, void*)
{
    Fl_Native_File_Chooser chooser;
    chooser.type(Fl_Native_File_Chooser::BROWSE_FILE);
    chooser.title("Open a molecular file");
    chooser.directory(".");
    if (chooser.show() != 0 || chooser.count() == 0)
        return;
    string error;
    if (!open_molecule_file(chooser.filename(), error))
        fl_alert("%s", error.c_str());
}
/*****************************************************************************
Callback: Save the screenshot
******************************************************************************/
void screenshot_save_cb(Fl_Widget*, void*)
{
    Fl_Native_File_Chooser chooser;
    chooser.type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
    chooser.title("Save screenshot");
    chooser.directory(".");
    chooser.preset_file("GPView.png");
    chooser.filter("PNG image\t*.png");
    chooser.options(Fl_Native_File_Chooser::SAVEAS_CONFIRM);
    if (chooser.show() != 0 || chooser.count() == 0)
        return;
    string filename = chooser.filename();
    if (filename.size() < 4 || filename.substr(filename.size() - 4) != ".png")
        filename += ".png";
    mydisplay->window2image(filename.data());
}
/*****************************************************************************
Function: Read .gjf .log .xyz or pdb file. Display the molecules in VTK.
******************************************************************************/
void load_molecule_func()
{
	// reset parameters
	select_mol = 0;
	nmolecules = 0;
	animation_speed = 0.005;
	natoms = 0;
	atn.clear();
	xx.clear();
	yy.clear();
	zz.clear();
	dispmolframerate = 20;
	dispmolquality = 2;
	dispmolbond = 0;
	{
		contourlines = 3;
		cube_opacity = 0.3;
		value_contour_i = -0.05;
		value_contour_f = 0.05;
		value_scalars_i = -0.05;
		value_scalars_f = 0.05;
		cub_box_status = 1;
		dispmolrep = 0;
		cut_plane_status = 0;
		cutox = 0.0;
		cutoy = 0.0;
		cutoz = 0.0;
		cutvx = 1.0;
		cutvy = -1.0;
		cutvz = 0.0;
		hbscalefactor = 30.0;
		bscalefactor = 30.0;
	}
	// read files and display molecules
	if (fl_filename_match(myfilename, "*.gjf") 
		|| fl_filename_match(myfilename, "*.com"))
	{
		cout << "File type matchs *.gjf" << endl;
		// read data
		readgjffile tmpreadgjf;
		tmpreadgjf.gjfpathfile = myfilename;
		if (tmpreadgjf.gjf_set())
		{
			tmpreadgjf.gjf_0001(atn, xx, yy, zz);
			natoms = atn.size();
			if (natoms == 0)
			{
				Fl::error("No molecule found!");
				return;
			}
		}
		if (natoms != 0)
		{
			cout << "Total number of atoms = " << natoms << endl;
			myfltkgui->setting_activate_groups(1); // activate groups
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 1, 1);
		}
	}
	else if (fl_filename_match(myfilename, "*.fchk") 
		|| fl_filename_match(myfilename, "*.fch"))
	{
		cout << "File type matchs *.fchk" << endl;
		// read data
		readg09fchk tmpreadfchk;
		vector<double> geomrr;
		natoms = tmpreadfchk.getNumber_of_atoms((string)myfilename);
		tmpreadfchk.getAtomicNumbers((string)myfilename, atn);
		tmpreadfchk.getCurrentCoordinates((string)myfilename, geomrr);
		for (int i = 0; i <= natoms - 1; i++)
		{
			
			xx.push_back(geomrr.at(3 * i) * CON_AU_LEN);
			yy.push_back(geomrr.at(3 * i + 1) * CON_AU_LEN);
			zz.push_back(geomrr.at(3 * i + 2) * CON_AU_LEN);
		}
		if (natoms != 0)
		{
			cout << "Total number of atoms = " << natoms << endl;
			myfltkgui->setting_activate_groups(1); // activate groups
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 1, 1);
		}
	}
	else if (fl_filename_match(myfilename, "*.wfx"))
	{
		cout << "File type matchs *.wfx" << endl;
		// read data
		readg09wfx tmpreadwfx;
		vector<double> geomrr;
		natoms = tmpreadwfx.getNumber_of_Nuclei((string)myfilename);
		tmpreadwfx.getAtomic_Numbers((string)myfilename, atn);
		tmpreadwfx.getNuclear_Cartesian_Coordinates((string)myfilename, geomrr);
		for (int i = 0; i <= natoms - 1; i++)
		{

			xx.push_back(geomrr.at(3 * i) * CON_AU_LEN);
			yy.push_back(geomrr.at(3 * i + 1) * CON_AU_LEN);
			zz.push_back(geomrr.at(3 * i + 2) * CON_AU_LEN);
		}
		if (natoms != 0)
		{
			cout << "Total number of atoms = " << natoms << endl;
			myfltkgui->setting_activate_groups(1); // activate groups
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 1, 1);
		}
	}
	else if (fl_filename_match(myfilename, "*.gamin") 
		|| fl_filename_match(myfilename, "*.inp"))
	{
		cout << "File type matchs *.gamin" << endl;
		// read data
		readgamessinp tmpgam;
		tmpgam.getCoordinates((string)myfilename, atn, xx, yy, zz);
		natoms = atn.size();
		if (natoms != 0)
		{
			cout << "Total number of atoms = " << natoms << endl;
			myfltkgui->setting_activate_groups(1); // activate groups
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 1, 1);
		}
	}
	else if (fl_filename_match(myfilename, "*.gukin"))
	{
		cout << "File type matchs *.gukin" << endl;
		// read data
		readgamessinp tmpgam;
		tmpgam.getCoordinatesUK((string)myfilename, atn, xx, yy, zz);
		natoms = atn.size();
		if (natoms != 0)
		{
			cout << "Total number of atoms = " << natoms << endl;
			myfltkgui->setting_activate_groups(1); // activate groups
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 1, 1);
		}
	}
	else if (fl_filename_match(myfilename, "*.mop") 
		|| fl_filename_match(myfilename, "*.mopcrt") 
		|| fl_filename_match(myfilename, "*.mpc"))
	{
		cout << "File type matchs *.mop or *.mopcrt" << endl;
		// read data
		readmopacinp tmpgam;
		tmpgam.getCoordinates((string)myfilename, atn, xx, yy, zz);
		natoms = atn.size();
		if (natoms != 0)
		{
			cout << "Total number of atoms = " << natoms << endl;
			myfltkgui->setting_activate_groups(1); // activate groups
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 1, 1);
		}
	}
	else if (fl_filename_match(myfilename, "*.mp"))
	{
		cout << "File type matchs *.mp" << endl;
		// read data
		readmoproinp tmpgam;
		tmpgam.getCoordinates((string)myfilename, atn, xx, yy, zz);
		natoms = atn.size();
		if (natoms != 0)
		{
			cout << "Total number of atoms = " << natoms << endl;
			myfltkgui->setting_activate_groups(1); // activate groups
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 1, 1);
		}
	}
	else if (fl_filename_match(myfilename, "*.nw"))
	{
		cout << "File type matchs *.nw" << endl;
		// read data
		readnwcheminp tmpgam;
		tmpgam.getCoordinates((string)myfilename, atn, xx, yy, zz);
		natoms = atn.size();
		if (natoms != 0)
		{
			cout << "Total number of atoms = " << natoms << endl;
			myfltkgui->setting_activate_groups(1); // activate groups
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 1, 1);
		}
	}
	else if (fl_filename_match(myfilename, "*.qcin"))
	{
		cout << "File type matchs *.qcin" << endl;
		// read data
		readqcheminp tmpgam;
		tmpgam.getCoordinates((string)myfilename, atn, xx, yy, zz);
		natoms = atn.size();
		if (natoms != 0)
		{
			cout << "Total number of atoms = " << natoms << endl;
			myfltkgui->setting_activate_groups(1); // activate groups
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 1, 1);
		}
	}
	else if (fl_filename_match(myfilename, "*.log") 
		|| fl_filename_match(myfilename, "*.out"))
	{
		cout << "File type matchs *.log" << endl;
		my_mol_log_filename = (string)myfilename;
		// read data
		readg09log tmpreadlog;
		tmpreadlog.g09logpathfile = myfilename;
		if (tmpreadlog.g09_set())
		{
			natoms = tmpreadlog.g09_0001();
			if (natoms == 0)
			{
				Fl::error("No molecule found!");
				return;
			}
			tmpreadlog.g09_0004(1, atn, xx, yy, zz);
			tmpreadlog.getMullikenAtomicCharge(mullikencharge);
			tmpreadlog.getSCFEnergy(dispmolscfen);
		}
		if (natoms != 0)
		{
			cout << "Total number of molecules = " << atn.size() / natoms << endl;
			cout << "Total number of atoms in each molecule = " << natoms << endl;
			myfltkgui->setting_activate_groups(2);
			myfltkgui->setting_molslider_log(atn.size() / natoms);
			nmolecules = atn.size() / natoms;
			mydisplay->gjf_log_xyz(atn.size() / natoms - 1, natoms, atn, xx, yy, zz, 1, 1);
			mydisplay->MullikenAtomicCharge(atn.size() / natoms - 1, natoms, atn, xx, yy, zz, 1, mullikencharge);
		}
	}
	else if (fl_filename_match(myfilename, "*.xyz"))
	{
		vector<int> moln;
		cout << "File type matches *.xyz" << endl;
		cout << "read " << myfilename << endl;
		// read data
		readmdxyzfile tmpreadxyz;
		tmpreadxyz.mdxyzpathfile = myfilename;
		if (tmpreadxyz.mdxyz_set())
		{
			tmpreadxyz.mdxyz_0001(moln, atn, xx, yy, zz);
			natoms = moln.at(0);
			if (natoms == 0)
			{
				Fl::error("No molecule found!");
				return;
			}
		}
		nmolecules = atn.size() / natoms;
		if (atn.size() != 0)
		{
			cout << "Total number of molecules = " << atn.size() / natoms << endl;
			cout << "Total number of atoms in each molecule = " << natoms << endl;

			myfltkgui->setting_activate_groups(3);
			myfltkgui->setting_molslider_xyz(atn.size() / natoms);
			mydisplay->gjf_log_xyz(0, natoms, atn, xx, yy, zz, 0, dispmolbond);
		}
	}
	else if (fl_filename_match(myfilename, "*.pdb"))
	{
		cout << "File type matchs *.pdb" << endl;
		mydisplay->pdb(myfilename);
		myfltkgui->setting_activate_groups(4);
	}
	else if (fl_filename_match(myfilename, "*.cub") 
		|| fl_filename_match(myfilename, "*.cube"))
	{
		cout << "File type matchs *.cub or .cube" << endl;
		mydisplay->cube(myfilename);
		myfltkgui->setting_activate_groups(5);
		myfltkgui->setting_molslider_cub(contourlines, cube_opacity, cub_box_status, 
			value_contour_i, value_contour_f, value_scalars_i, value_scalars_f, dispmolrep);
		mydisplay->cube_HBscalefactor(bscalefactor, hbscalefactor);
	}
	else
	{
		myfltkgui->setting_activate_groups(999);
		Fl::error("File type doesn't match!");
		return;
	}
}
/*****************************************************************************
Callback: Show Energy
******************************************************************************/
void molecule_setting_log_opten_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	int num = (int) tmpwidget->value();
	if (dispmolscfen.size() >= 3)
	{
		if (num == 0)
		{
			delete dispmol2Dchart;
			dispmol2Dview->Delete();
		}
		else
		{
			dispmol2Dview = vtkContextView::New();
			dispmol2Dchart = new chartplot(dispmol2Dview);
			dispmol2Dchart->plotoptenergy(dispmolscfen);
		}
	}
	else
	{
		if (dispmolscfen.size() == 1)
		{
			cout << "SCF energy = " << dispmolscfen.at(0) << " a.u" << endl;
		}
	}
}
/*****************************************************************************
Callback: geometry to xyz format
******************************************************************************/
void molecule_log_geo2xyz_cb(Fl_Widget*, void*)
{
	vector<string> new_file_name;
	string tmp_outfile_name;
	char* tmp_outfile_input;
	splitsentence(my_mol_log_filename.c_str(), new_file_name, ".");
	tmp_outfile_name = new_file_name.at(0);
	tmp_outfile_name.append("-");
	tmp_outfile_name.append(inttostring(rand()%1000000));
	tmp_outfile_name.append(".xyz");
	new_file_name.clear();

	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save Geo as XYZ");
	mychooser->directory(".");
	mychooser->preset_file(tmp_outfile_name.c_str());
	mychooser->filter("*.xyz");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0) return;
	tmp_outfile_input = (char*)mychooser->filename();
	if (!fl_filename_match(tmp_outfile_input, "*.xyz"))
	{
		string tmpstr = (string)tmp_outfile_input;
		tmpstr.append(".xyz");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		tmp_outfile_input = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(tmp_outfile_input);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?")) tmplb = 1;
	}
	in_data.close();
	if (tmplb == 1)
	{
		readmdxyzfile mymdxyz1;
		cout << natoms << endl;
		cout << nmolecules << endl;
		mymdxyz1.CurrentCoordinates2xyz(tmp_outfile_input, natoms, nmolecules, atn, xx, yy, zz);
	}
}
/*****************************************************************************
Callback: Reset the method to display a molecule.
******************************************************************************/
void molecule_setting_display_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Choice* tmpwidget = (Fl_Choice*) mywidget;
	mydisplay->gjflogxyz_setting(tmpwidget->value() + 1);
}
/*****************************************************************************
Callback: Reset the method to display a molecule. (PDB)
******************************************************************************/
void molecule_setting_display_pdb_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Choice* tmpwidget = (Fl_Choice*)mywidget;
	mydisplay->pdb_setting(tmpwidget->value() + 1);
}
/*****************************************************************************
Callback: Change the lines for contours in orbital display (cube file)
******************************************************************************/
void orbital_cube_setting_contourlines_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Slider* myslider = (Fl_Value_Slider*)mywidget;
	contourlines = myslider->value();
	mydisplay->cube_contourlines(contourlines, value_contour_i, value_contour_f);
}
/*****************************************************************************
Callback: Change the scalar value for contours (cube)
Or the value for the isosurface.
******************************************************************************/
void orbital_cube_setting_contourlines_start_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Slider* myslider = (Fl_Value_Slider*)mywidget;
	value_contour_i = myslider->value();
	mydisplay->cube_contourlines(contourlines, value_contour_i, value_contour_f);
}
void orbital_cube_setting_contourlines_end_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Slider* myslider = (Fl_Value_Slider*)mywidget;
	value_contour_f = myslider->value();
	mydisplay->cube_contourlines(contourlines, value_contour_i, value_contour_f);
}
/*****************************************************************************
Callback: Change the start scalar range for contour mapper
******************************************************************************/
void orbital_cube_setting_contourscalar_start_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Slider* myslider = (Fl_Value_Slider*)mywidget;
	value_scalars_i = myslider->value();
	if (value_scalars_f < value_scalars_i)
	{
		value_scalars_i = value_scalars_f;
	}
	myslider->value(value_scalars_i);
	mydisplay->cube_scalarrange(value_scalars_i, value_scalars_f);
}
void orbital_cube_setting_contourscalar_end_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Slider* myslider = (Fl_Value_Slider*)mywidget;
	value_scalars_f = myslider->value();
	if (value_scalars_f < value_scalars_i)
	{
		value_scalars_f = value_scalars_i;
	}
	myslider->value(value_scalars_f);
	mydisplay->cube_scalarrange(value_scalars_i, value_scalars_f);
}
/*****************************************************************************
Callback: Change the lines for contours in orbital display (cube file)
******************************************************************************/
void orbital_cube_setting_opacity_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Slider* myslider = (Fl_Value_Slider*)mywidget;
	cube_opacity = myslider->value();
	mydisplay->cube_opacity(cube_opacity);
}
/*****************************************************************************
Callback: Show/hide the bounding box.
******************************************************************************/
void orbital_cube_setting_bounds_switch_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	cub_box_status = tmpwidget->value();
	mydisplay->switch_boxbound(cub_box_status);
}
/*****************************************************************************
Callback: change representation
******************************************************************************/
void orbital_cube_setting_change_rep_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Choice* tmpwidget = (Fl_Choice*)mywidget;
	dispmolrep = tmpwidget->value();
	mydisplay->change_representation(dispmolrep);
}
/*****************************************************************************
Callback: Show/hide the cutter plane.
******************************************************************************/
void orbital_cube_setting_cutplane_switch_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	cut_plane_status = (int)tmpwidget->value();
	mydisplay->switch_cutplane(cut_plane_status);
}
/*****************************************************************************
Callback: Change the cutter plane (Origin Point and Normal Vector)
******************************************************************************/
void orbital_cube_setting_cutplane_ox_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Counter* tmpwidget = (Fl_Counter*)mywidget;
	cutox = (double)tmpwidget->value();
	mydisplay->cube_cutplane_ov(cutox, cutoy, cutoz, cutvx, cutvy, cutvz);
}
void orbital_cube_setting_cutplane_oy_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Counter* tmpwidget = (Fl_Counter*)mywidget;
	cutoy = (double)tmpwidget->value();
	mydisplay->cube_cutplane_ov(cutox, cutoy, cutoz, cutvx, cutvy, cutvz);
}
void orbital_cube_setting_cutplane_oz_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Counter* tmpwidget = (Fl_Counter*)mywidget;
	cutoz = (double)tmpwidget->value();
	mydisplay->cube_cutplane_ov(cutox, cutoy, cutoz, cutvx, cutvy, cutvz);
}
void orbital_cube_setting_cutplane_vx_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Counter* tmpwidget = (Fl_Counter*)mywidget;
	cutvx = (double)tmpwidget->value();
	mydisplay->cube_cutplane_ov(cutox, cutoy, cutoz, cutvx, cutvy, cutvz);
}
void orbital_cube_setting_cutplane_vy_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Counter* tmpwidget = (Fl_Counter*)mywidget;
	cutvy = (double)tmpwidget->value();
	mydisplay->cube_cutplane_ov(cutox, cutoy, cutoz, cutvx, cutvy, cutvz);
}
void orbital_cube_setting_cutplane_vz_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Counter* tmpwidget = (Fl_Counter*)mywidget;
	cutvz = (double)tmpwidget->value();
	mydisplay->cube_cutplane_ov(cutox, cutoy, cutoz, cutvx, cutvy, cutvz);
}
/*****************************************************************************
Callback: Save the parameters for molecular orbitals (cube)
******************************************************************************/
void orbital_cube_save_parameter_cb(Fl_Widget*, void*)
{
	Fl_Native_File_Chooser* mychooser = new Fl_Native_File_Chooser();
	mychooser->type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
	mychooser->title("Save");
	mychooser->directory(".");
	mychooser->preset_file("cube.par");
	mychooser->filter("*.par");
	mychooser->show();
	// check if select cancel
	if (mychooser->count() == 0)
	{
		return;
	}
	myfilename = (char*)mychooser->filename();
	if (!fl_filename_match(myfilename, "*.par"))
	{
		string tmpstr = (string)myfilename;
		tmpstr.append(".par");
		char * tmpchar = new char[tmpstr.size() + 1];
		strcpy(tmpchar, tmpstr.c_str());
		myfilename = tmpchar;
	}
	// create a new file or replace a current one.
	int tmplb = 1;
	ifstream in_data;
	in_data.open(myfilename);
	if (in_data.is_open())
	{
		tmplb = 0;
		if (fl_ask("Do you want to replace it?"))
		{
			tmplb = 1;
		}
	}
	in_data.close();
	if (tmplb == 1)
	{
		ofstream out_data;
		out_data.open(myfilename);
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << setw(5) << contourlines << setw(16) << cube_opacity << endl;
		out_data << setw(16) << value_contour_i << setw(16) << value_scalars_i << endl;
		out_data << setw(16) << value_contour_f << setw(16) << value_scalars_f << endl;
		out_data << setw(5) << cub_box_status << setw(5) << dispmolrep << endl;		
		out_data << setw(5) << cut_plane_status << endl;
		out_data << setw(16) << cutox << setw(16) << cutoy << setw(16) << cutoz << endl;
		out_data << setw(16) << cutvx << setw(16) << cutvy << setw(16) << cutvz << endl;
		out_data << setw(16) << bscalefactor << endl;
		out_data << setw(16) << hbscalefactor << endl;
		out_data.close();
	}
}
/*****************************************************************************
Callback: Load the parameters for molecular orbitals. (cube)
******************************************************************************/
void orbital_cube_load_parameter_cb(Fl_Widget*, void*)
{
	myfilename = NULL;
	// fltk
	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->filter("*.par");
	myfilechooser->show();
	if (myfilechooser->count() == 0)
	{
		return;
	}
	myfilename = (char*)myfilechooser->filename();
	{
		ifstream in_data;
		in_data.open(myfilename);
		in_data >> contourlines >> cube_opacity;
		in_data >> value_contour_i >> value_scalars_i;
		in_data >> value_contour_f >> value_scalars_f;
		in_data >> cub_box_status >> dispmolrep;
		in_data >> cut_plane_status;
		in_data >> cutox >> cutoy >> cutoz;
		in_data >> cutvx >> cutvy >> cutvz;
		in_data >> bscalefactor;
		in_data >> hbscalefactor;
		in_data.close();
	}
	// fltk reset
	myfltkgui->setting_molslider_cub(contourlines, cube_opacity, cub_box_status, 
		value_contour_i, value_contour_f, value_scalars_i, value_scalars_f, dispmolrep);
	Fl::remove_timeout(animation_timeout_xyz_cb);
	// vtk
	mydisplay->cube_HBscalefactor(bscalefactor, hbscalefactor);
	mydisplay->cube_contourlines(contourlines, value_contour_i, value_contour_f);
	mydisplay->cube_scalarrange(value_scalars_i, value_scalars_f);
	mydisplay->cube_opacity(cube_opacity);
	mydisplay->switch_boxbound(cub_box_status);
	mydisplay->change_representation(dispmolrep);
	mydisplay->switch_cutplane(cut_plane_status);
	mydisplay->cube_cutplane_ov(cutox, cutoy, cutoz, cutvx, cutvy, cutvz);
}
/*****************************************************************************
Callback: Load the detailed setting for cube
******************************************************************************/
void orbital_cube_detail_setting_load_cb(Fl_Widget*, void*)
{
	mycubedetail->cube_datail_widgets_reset(cut_plane_status, cutox, cutoy, cutoz, 
		cutvx, cutvy, cutvz, hbscalefactor, bscalefactor);
}
/*****************************************************************************
Callback: close cube seting window
******************************************************************************/
void orbital_cube_detail_setting_close_cb(Fl_Widget*, void*)
{
	mycubedetail->cube_datail_widgets_reset(cut_plane_status, cutox, cutoy, 
		cutoz, cutvx, cutvy, cutvz, hbscalefactor, bscalefactor);
	mycubedetail->~cubedetailsetting();
}
/*****************************************************************************
Callback: bond scale factor
******************************************************************************/
void orbital_cube_detail_setting_bscale_cb(Fl_Widget* widget, void* data)
{
	Fl_Value_Slider* mywid = (Fl_Value_Slider*)widget;
	bscalefactor = (double)mywid->value();
	mydisplay->cube_HBscalefactor(bscalefactor, hbscalefactor);
}
/*****************************************************************************
Callback: H bond scale factor
******************************************************************************/
void orbital_cube_detail_setting_hbscale_cb(Fl_Widget* widget, void* data)
{
	Fl_Value_Slider* mywid = (Fl_Value_Slider*)widget;
	hbscalefactor = (double)mywid->value();
	mydisplay->cube_HBscalefactor(bscalefactor, hbscalefactor);
}
/*****************************************************************************
Callback: Show/hide the VDW surface.
******************************************************************************/
void vdw_surface_switch_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	mydisplay->sh_vdw((int)tmpwidget->value());
}
/*****************************************************************************
Callback: Show/hide the labels for atoms.
******************************************************************************/
void atom_label_switch_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	mydisplay->sh_atlabels((int)tmpwidget->value());
}
/*****************************************************************************
Callback: Show/hide the labels for atoms.
******************************************************************************/
void mulliken_charge_label_switch_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Check_Button* tmpwidget = (Fl_Check_Button*)mywidget;
	mydisplay->sh_MClabels((int)tmpwidget->value());
}
/*****************************************************************************
Callback: Change the molecular structure to display. Useful for .log and .xyz
******************************************************************************/
void slider_xyz_mol_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Slider* myslider = (Fl_Value_Slider*)mywidget;
	mydisplay->gjf_log_xyz(myslider->value() - 1, natoms, atn, xx, yy, zz, 0, dispmolbond);

	select_mol = myslider->value() - 1;
}
/*****************************************************************************
Callback: Change the molecular structure to display. Useful for .log and .xyz
******************************************************************************/
void slider_log_mol_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Value_Slider* myslider = (Fl_Value_Slider*)mywidget;
	mydisplay->gjf_log_xyz(myslider->value() - 1, natoms, atn, xx, yy, zz, 1, 1);

	select_mol = myslider->value() - 1;
}
/*****************************************************************************
Callback: Change the speed of the animation.
******************************************************************************/
void speed_xyz_mol_cb(Fl_Widget* mywidget, void* data)
{
	Fl_Slider* myslider = (Fl_Slider*)mywidget;
	animation_speed = (float)myslider->value();
}
/*****************************************************************************
Callback: Begin/Stop the animation. (Use the timeout in FLTK)
add_timeout
******************************************************************************/
void animation_switch_xyz_mol_cb(Fl_Widget* mywid, void* data)
{
	int num1;
	Fl_Check_Button* mycheck = (Fl_Check_Button*)mywid;
	num1 = (int)mycheck->value();
	if (num1)
	{
		Fl::add_timeout(0.01, animation_timeout_xyz_cb);
	}
	else
	{
		myfltkgui->setting_molslider_xyz_animation(0, select_mol + 1);
		Fl::remove_timeout(animation_timeout_xyz_cb);
	}
}
/*****************************************************************************
Callback: Repeat the timeout.
******************************************************************************/
void animation_timeout_xyz_cb(void* data)
{
	if (select_mol >= nmolecules)
	{
		select_mol = 0;
	}
	myfltkgui->setting_molslider_xyz_animation(1, select_mol+1);
	mydisplay->gjf_log_xyz(select_mol, natoms, atn, xx, yy, zz, 0, dispmolbond);
	select_mol = select_mol + 1 + (int)(animation_speed/0.01);
	if (animation_speed <= 0.01)
	{
		Fl::repeat_timeout(0.01*0.01/animation_speed, animation_timeout_xyz_cb, data);
	}
	else
	{
		Fl::repeat_timeout(0.01, animation_timeout_xyz_cb, data);
	}
}
/*****************************************************************************
Callback: write the avi video (Not complete and disabled)
******************************************************************************/
void video_write_frame_rate(Fl_Widget*mywid, void*data)
{
	Fl_Value_Input* tmpwid = (Fl_Value_Input*)mywid;
	dispmolframerate = (int)tmpwid->value();

	if (dispmolframerate < 1)	dispmolframerate = 1;
	myfltkgui->setting_xyz_video_widget(dispmolframerate, dispmolquality, dispmolbond);
}
/*****************************************************************************
Callback: write the avi video (Not complete and disabled)
******************************************************************************/
void video_write_quality(Fl_Widget*mywid, void*data)
{
	Fl_Choice* tmpwid = (Fl_Choice*)mywid;
	dispmolquality = (int)tmpwid->value();
}
/*****************************************************************************
Callback: write the avi video (Not complete and disabled)
******************************************************************************/
void video_write_bond_order(Fl_Widget*mywid, void*data)
{
	Fl_Choice* tmpwid = (Fl_Choice*)mywid;
	dispmolbond = (int)tmpwid->value();

	mydisplay->gjf_log_xyz(select_mol, natoms, atn, xx, yy, zz, 0, dispmolbond);
}
/*****************************************************************************
Callback: write the avi video (Not complete and disabled)
******************************************************************************/
void video_write_xyz_cb(Fl_Widget*, void*)
{
    Fl::remove_timeout(animation_timeout_xyz_cb);
    Fl::remove_timeout(animation_timeout_screenshot_save_cb);
    Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);

    Fl_Native_File_Chooser chooser;
    chooser.type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
    chooser.title("Save Ogg Theora movie");
    chooser.preset_file("GPView.ogv");
    chooser.filter("Ogg Theora movie\t*.ogv");
    chooser.options(Fl_Native_File_Chooser::SAVEAS_CONFIRM);
    if (chooser.show() != 0 || chooser.count() == 0)
        return;
    string filename = chooser.filename();
    if (filename.size() < 4 || filename.substr(filename.size() - 4) != ".ogv")
        filename += ".ogv";
    myfltkgui->setting_xyz_video_widget(dispmolframerate, dispmolquality, dispmolbond);
    mydisplay->video_win2avi(natoms, atn, xx, yy, zz, filename,
        dispmolframerate, dispmolquality, dispmolbond);
}
/*****************************************************************************
Callback: write the avi video (Not complete and disabled)
******************************************************************************/
void video_write_xyz_more_cb(Fl_Widget*mywid, void*data)
{
	Fl::remove_timeout(animation_timeout_xyz_cb);
	Fl::remove_timeout(animation_timeout_screenshot_save_cb);
	Fl::remove_timeout(display_contourplot_timeout_screenshot_save_cb);

	Fl_Native_File_Chooser*  myfilechooser = new Fl_Native_File_Chooser(0);
	myfilechooser->type(Fl_Native_File_Chooser::BROWSE_MULTI_FILE);
	myfilechooser->title("Open a file");
	myfilechooser->directory(".");
	myfilechooser->show();
	if (myfilechooser->count() == 0) return;

	vector<string> words;
	vector<int> moln;
	string tmpfilexyz, tmpfilevideo;
	readmdxyzfile tmpreadxyz;

	for (int i = 0; i <= myfilechooser->count() - 1; i++)
	{
		words.clear();
		cout << "read " << myfilechooser->filename(i) << endl;
		splitsentence((string)myfilechooser->filename(i), words, ".");
		tmpfilexyz = words.at(0);
		tmpfilexyz.append(".xyz");
		tmpfilevideo = words.at(0);
		tmpfilevideo.append(".ogv");
		// read data
		tmpreadxyz.mdxyzpathfile = tmpfilexyz;
		if (tmpreadxyz.mdxyz_set())
		{
			moln.clear();
			atn.clear();
			xx.clear();
			yy.clear();
			zz.clear();
			tmpreadxyz.mdxyz_0001(moln, atn, xx, yy, zz);
			natoms = moln.at(0);
			if (natoms == 0)
			{
				Fl::error("No molecule found!");
				continue;
			}
		}
		nmolecules = atn.size() / natoms;
		if (atn.size() != 0)
		{
			cout << "Total number of molecules = " << atn.size() / natoms << endl;
			cout << "Total number of atoms in each molecule = " << natoms << endl;

			myfltkgui->setting_xyz_video_widget(dispmolframerate, dispmolquality, dispmolbond);
			mydisplay->video_win2avi(natoms, atn, xx, yy, zz, tmpfilevideo, dispmolframerate, dispmolquality, dispmolbond);
		}
	}
}
/*****************************************************************************
Callback: To save all screenshots. (Timeout in FLTK)
******************************************************************************/
void animation_screenshot_save_cb(Fl_Widget* mywid, void* data)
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
	myfilename = (char*)mychooser->filename();
	// reset parameters.
	md_mol_num = 0;
	Fl::remove_timeout(animation_timeout_xyz_cb);
	select_mol = 0;

	Fl::add_timeout(0.01, animation_timeout_screenshot_save_cb);
}
/*****************************************************************************
Callback: Save all ScreenShots (Repeat timeout)
******************************************************************************/
void animation_timeout_screenshot_save_cb(void* data)
{
	if (md_mol_num == nmolecules)
	{
		myfltkgui->setting_molslider_xyz_animation(3, 1);
		Fl::remove_timeout(animation_timeout_screenshot_save_cb);
		return;
	}
	// The filename
	string tmpstr = (string)myfilename;
	tmpstr.append("/p");
	tmpstr.append(inttostring(md_mol_num + 1));
	tmpstr.append(".png");
	char * tmpchar = new char[tmpstr.size() + 1];
	strcpy(tmpchar, tmpstr.c_str());
	cout << "write " << tmpstr << endl;

	myfltkgui->setting_molslider_xyz_animation(2, md_mol_num + 1);
	mydisplay->gjf_log_xyz(md_mol_num, natoms, atn, xx, yy, zz, 0, dispmolbond);
	mydisplay->window2image(tmpchar); // write .png

	md_mol_num++;
	Fl::repeat_timeout(0.01, animation_timeout_screenshot_save_cb, data);

	delete[] tmpchar;
}
/******************************************************************************
Callback: Set the background color for vtk window
******************************************************************************/
void vtk_win_background_cb(Fl_Widget*, void*)
{
	mydisplay->background_color();
}

#endif
