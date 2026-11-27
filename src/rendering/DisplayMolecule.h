/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _displaymolecule_h_
#define _displaymolecule_h_

#include "header.h"
#include "GenFunc.h"
#include "ReadG09Cube.h"

using namespace std;
/*****************************************************************************
Relate with molecules displayed in vtkrenderwindow.
******************************************************************************/
class DisplayMolecule {
public:
	DisplayMolecule(vtkRenderWindow* gpvrenwin);
	DisplayMolecule(vtkRenderWindow * gpvrenwin, int);
	~DisplayMolecule();
	void reset_win_size(int, int);
	void reset_win_position(int x, int y);
	void reset();
	void enable_off_axes_widget();
	void background_color();
	void window2image(char*);
	void window2image2(char*);
	void video_win2avi(int, vector<int>&, vector<double>&, vector<double>&, vector<double>&, string filename, int, int, int);
	// xyz gjf log
	void gjf_log_xyz(int, int, vector<int>&, vector<double>&, vector<double>&, vector<double>&, int, int);
	void gjflogxyz_setting(int);
	void sh_vdw(int);
	void sh_atlabels(int);
	void sh_MClabels(int);
	void MullikenAtomicCharge(int select_mol, int natoms,
		vector<int> &atn, vector<double> &xx, vector<double> &yy, 
		vector<double> &zz, int resetorigin, vector<double>& mcharge);
	// pdb
	void pdb(char*);
	void pdb_setting(int);
	// cube
	void cube(char*);
	void cube_HBscalefactor(double, double);
	void cube_contourlines(int, double, double);
	void cube_opacity(double);
	void cube_scalarrange(double, double);
	void switch_boxbound(int);
	void change_representation(int);
	void switch_cutplane(int);
	void cube_cutplane_ov(double, double, double, double, double, double);
private:
	double sscale = 0.005;
	vtkRenderWindow * myvtkwin;
	vtkRenderer* myrenderer = vtkRenderer::New();
	vtkTextActor* gpvwelcome = vtkTextActor::New();
	vtkOrientationMarkerWidget* axeswidget = vtkOrientationMarkerWidget::New();
	// gjf log xyz
	vtkMolecule* mymolecule = vtkMolecule::New();
	vtkMoleculeMapper* mymolmapper = vtkMoleculeMapper::New();
	vtkMoleculeMapper* mymolmappervdw = vtkMoleculeMapper::New();
	vtkActor* mymoleculeatcor = vtkActor::New(); // actor
	vtkActor* mymolvdwactor = vtkActor::New(); // actor
	vtkXYZMolReader* myxyzreader = vtkXYZMolReader::New();
	vtkPolyData* mydatapt = vtkPolyData::New();
	vtkPolyData* myMCdatapt = vtkPolyData::New();
	vtkLabelPlacementMapper* mylabelplaeceMapper = vtkLabelPlacementMapper::New();
	vtkLabelPlacementMapper* myMCplaeceMapper = vtkLabelPlacementMapper::New();
	vtkPointSetToLabelHierarchy* myhier = vtkPointSetToLabelHierarchy::New();
	vtkPointSetToLabelHierarchy* myMChier = vtkPointSetToLabelHierarchy::New();
	vtkActor2D* mylbatActor2D = vtkActor2D::New();
	vtkActor2D* myMCActor2D = vtkActor2D::New();
	double mol_origin[3];
	// pdb
	vtkPDBReader* mypdbreader = vtkPDBReader::New();
	vtkProteinRibbonFilter*ribbonFilter = vtkProteinRibbonFilter::New();
	vtkPolyDataMapper* polyDataMapper = vtkPolyDataMapper::New();
	vtkActor* mypdbribbonactor = vtkActor::New(); // actor
	vtkMoleculeMapper* mypdbmapper = vtkMoleculeMapper::New();
	vtkLODActor* mypdbmolactor = vtkLODActor::New(); // actor
	vtkSphereSource* mypdbSphere = vtkSphereSource::New();
	vtkGlyph3D* mypdbGlyph = vtkGlyph3D::New();
	vtkPolyDataMapper* mypdbAtomsMapper = vtkPolyDataMapper::New();
	vtkLODActor* mypdbAtoms = vtkLODActor::New();
	vtkTubeFilter* mypdbTube = vtkTubeFilter::New();
	vtkPolyDataMapper* mypdbBondsMapper = vtkPolyDataMapper::New();
	vtkLODActor* mypdbBonds = vtkLODActor::New();
	vtkPointSource* mypdbpoint = vtkPointSource::New();
	vtkSplineFilter* mysplinefilter = vtkSplineFilter::New();
	vtkGlyph3D* mypdbGlyph2 = vtkGlyph3D::New();
	vtkPolyDataMapper* mypdbAtomsMapper2 = vtkPolyDataMapper::New();
	vtkLODActor* mypdbAtoms2 = vtkLODActor::New();
	vtkPolyDataMapper* mypdbBondsMapper2 = vtkPolyDataMapper::New();
	vtkLODActor* mypdbBonds2 = vtkLODActor::New();
	// cube
	vtkGaussianCubeReader* mygausscuberead = vtkGaussianCubeReader::New();
	vtkSphereSource* mySphere = vtkSphereSource::New();
	vtkGlyph3D* myGlyph = vtkGlyph3D::New();
	vtkPolyDataMapper* myAtomsMapper = vtkPolyDataMapper::New();
	vtkActor* mycubeatomsActor = vtkActor::New();
	vtkTubeFilter* myTube = vtkTubeFilter::New();
	vtkPolyDataMapper* myBondsMapper = vtkPolyDataMapper::New();
	vtkActor* mycubebondsActor = vtkActor::New();
	vtkContourFilter* mycontour = vtkContourFilter::New();
	vtkPolyDataMapper* mycontourMapper = vtkPolyDataMapper::New();
	vtkActor* mycontourActor = vtkActor::New(); // actor
	vtkOutlineFilter * mybounds = vtkOutlineFilter::New();
	vtkPolyDataMapper* myboundsMapper = vtkPolyDataMapper::New();
	vtkActor* mycubeboundsActor = vtkActor::New(); // actor
	vtkPlane* mycutplane = vtkPlane::New();
	vtkPolyDataMapper* mycutplanemapper = vtkPolyDataMapper::New();
	vtkCutter* mycut1 = vtkCutter::New();
	vtkPolyDataMapper* mycutterMapper = vtkPolyDataMapper::New();
	vtkActor* mycutplaneActor = vtkActor::New();
	// others
};

#endif
#endif

