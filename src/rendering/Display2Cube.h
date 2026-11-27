/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _Display2Cube_h_
#define _Display2Cube_h_

#include "header.h"
#include "GenFunc.h"
#include "ReadG09Cube.h"

using namespace std;
/*****************************************************************************
Relate with molecules displayed in vtkrenderwindow.
******************************************************************************/
class Display2Cube {
public:
	Display2Cube(vtkRenderWindow* gpvrenwin);
	~Display2Cube();
	void resetL();
	void resetR();
	void enable_off_axes_widget();
	void background_color();
	void window2image(char*);
	// cube
	void cubeA(char*);
	void cubeB(char*);
	void cubeA_par_set(int, double, int, double, double, double, double, double, double, int);
	void cubeB_par_set(int, double, int, double, double, double, double, double, double, int);
private:
	double sscale = 0.005;
	vtkRenderWindow* myvtkwin;
	vtkRenderer* myrenL = vtkRenderer::New();
	vtkRenderer* myrenR = vtkRenderer::New();
	vtkOrientationMarkerWidget* axeswidgetL = vtkOrientationMarkerWidget::New();
	vtkOrientationMarkerWidget* axeswidgetR = vtkOrientationMarkerWidget::New();

	vtkGaussianCubeReader* mygausscubereadL = vtkGaussianCubeReader::New();
	vtkSphereSource* mySphereL = vtkSphereSource::New();
	vtkGlyph3D* myGlyphL = vtkGlyph3D::New();
	vtkPolyDataMapper* myAtomsMapperL = vtkPolyDataMapper::New();
	vtkActor* mycubeatomsActorL = vtkActor::New();
	vtkTubeFilter* myTubeL = vtkTubeFilter::New();
	vtkPolyDataMapper* myBondsMapperL = vtkPolyDataMapper::New();
	vtkActor* mycubebondsActorL = vtkActor::New();
	vtkContourFilter* mycontourL = vtkContourFilter::New();
	vtkPolyDataMapper* mycontourMapperL = vtkPolyDataMapper::New();
	vtkActor* mycontourActorL = vtkActor::New(); // actor
	vtkOutlineFilter * myboundsL = vtkOutlineFilter::New();
	vtkPolyDataMapper* myboundsMapperL = vtkPolyDataMapper::New();
	vtkActor* mycubeboundsActorL = vtkActor::New(); // actor

	vtkGaussianCubeReader* mygausscubereadR = vtkGaussianCubeReader::New();
	vtkSphereSource* mySphereR = vtkSphereSource::New();
	vtkGlyph3D* myGlyphR = vtkGlyph3D::New();
	vtkPolyDataMapper* myAtomsMapperR = vtkPolyDataMapper::New();
	vtkActor* mycubeatomsActorR = vtkActor::New();
	vtkTubeFilter* myTubeR = vtkTubeFilter::New();
	vtkPolyDataMapper* myBondsMapperR = vtkPolyDataMapper::New();
	vtkActor* mycubebondsActorR = vtkActor::New();
	vtkContourFilter* mycontourR = vtkContourFilter::New();
	vtkPolyDataMapper* mycontourMapperR = vtkPolyDataMapper::New();
	vtkActor* mycontourActorR = vtkActor::New(); // actor
	vtkOutlineFilter * myboundsR = vtkOutlineFilter::New();
	vtkPolyDataMapper* myboundsMapperR = vtkPolyDataMapper::New();
	vtkActor* mycubeboundsActorR = vtkActor::New(); // actor
};

#endif
#endif
