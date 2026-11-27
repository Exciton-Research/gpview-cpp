/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "GenFunc.h"
#include "Display2Cube.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Constructor
******************************************************************************/
Display2Cube::Display2Cube(vtkRenderWindow * gpvrenwin)
{
	myvtkwin = gpvrenwin;
	myvtkwin->SetSize(1200, 600);
	myvtkwin->SetWindowName("GPView Molecule");
	myvtkwin->AddRenderer(myrenL);
	myrenL->SetBackground(0.9, 0.95, 1.0);
	myrenL->SetViewport(0, 0, 0.5, 1);
	myrenL->ResetCamera();
	myvtkwin->AddRenderer(myrenR);
	myrenR->SetBackground(0.9, 0.95, 1.0);
	myrenR->SetViewport(0.5, 0, 1, 1);
	myrenR->SetActiveCamera(myrenL->GetActiveCamera());
	myrenR->ResetCamera();
	/*axes and axes widget*/
	vtkAxesActor* myaxesactor = vtkAxesActor::New();
	myaxesactor->AxisLabelsOn();
	myaxesactor->SetNormalizedShaftLength(0.6, 0.6, 0.6);
	myaxesactor->SetNormalizedTipLength(0.4, 0.4, 0.4);
	myaxesactor->SetCylinderResolution(16);
	myaxesactor->SetShaftTypeToCylinder();
	myaxesactor->SetCylinderRadius(0.2);
	myaxesactor->SetConeRadius(0.6);
	myaxesactor->SetTotalLength(1, 1, 1);
	myaxesactor->SetTipTypeToCone();
	axeswidgetL->SetOutlineColor(0, 0, 0);
	axeswidgetL->SetOrientationMarker(myaxesactor);
	axeswidgetL->SetInteractor(myvtkwin->GetInteractor());
	axeswidgetL->SetCurrentRenderer(myrenL);
	axeswidgetL->SetViewport(0.0, 0.0, 0.15, 0.2);
	axeswidgetL->EnabledOn();
	axeswidgetL->InteractiveOff();
	axeswidgetR->SetOutlineColor(0, 0, 0);
	axeswidgetR->SetOrientationMarker(myaxesactor);
	axeswidgetR->SetInteractor(myvtkwin->GetInteractor());
	axeswidgetR->SetCurrentRenderer(myrenR);
	axeswidgetR->SetViewport(0.5, 0.0, 0.65, 0.2);
	axeswidgetR->EnabledOn();
	axeswidgetR->InteractiveOff();
	myaxesactor->Delete();

	myvtkwin->Render();
}
/*****************************************************************************
Destructor
******************************************************************************/
Display2Cube::~Display2Cube()
{
	myrenL->Delete();
	axeswidgetL->Delete();
	myrenR->Delete();
	axeswidgetR->Delete();
	// Actor
	mycubeatomsActorL->Delete();
	mycubebondsActorL->Delete();
	mycontourActorL->Delete();
	mycubeboundsActorL->Delete();
	mycubeatomsActorR->Delete();
	mycubebondsActorR->Delete();
	mycontourActorR->Delete();
	mycubeboundsActorR->Delete();
	// mapper
	myAtomsMapperL->Delete();
	myBondsMapperL->Delete();
	mycontourMapperL->Delete();
	myboundsMapperL->Delete();
	myAtomsMapperR->Delete();
	myBondsMapperR->Delete();
	mycontourMapperR->Delete();
	myboundsMapperR->Delete();
	// source filter
	myboundsL->Delete();
	mycontourL->Delete();
	myTubeL->Delete();
	myGlyphL->Delete();
	mySphereL->Delete();
	mygausscubereadL->Delete();
	myboundsR->Delete();
	mycontourR->Delete();
	myTubeR->Delete();
	myGlyphR->Delete();
	mySphereR->Delete();
	mygausscubereadR->Delete();
	
}
/******************************************************************************
Reset the vtk window and related pointer.
******************************************************************************/
void Display2Cube::resetL()
{
	myrenL->AddActor(mycontourActorL);
	myrenL->RemoveActor(mycontourActorL);
	myrenL->AddActor(mycubeboundsActorL);
	myrenL->RemoveActor(mycubeboundsActorL);
	myrenL->AddActor(mycubeatomsActorL);
	myrenL->RemoveActor(mycubeatomsActorL);
	myrenL->AddActor(mycubebondsActorL);
	myrenL->RemoveActor(mycubebondsActorL);
	mycontourActorL->SetPosition(0, 0, 0); // actor position
	mycubeboundsActorL->SetPosition(0, 0, 0); // actor position
	mycubeatomsActorL->SetPosition(0, 0, 0); // actor position
	mycubebondsActorL->SetPosition(0, 0, 0); // actor position

	myvtkwin->Render();
}
/******************************************************************************
Reset the vtk window and related pointer.
******************************************************************************/
void Display2Cube::resetR()
{
	myrenR->AddActor(mycontourActorR);
	myrenR->RemoveActor(mycontourActorR);
	myrenR->AddActor(mycubeboundsActorR);
	myrenR->RemoveActor(mycubeboundsActorR);
	myrenR->AddActor(mycubeatomsActorR);
	myrenR->RemoveActor(mycubeatomsActorR);
	myrenR->AddActor(mycubebondsActorR);
	myrenR->RemoveActor(mycubebondsActorR);
	mycontourActorR->SetPosition(0, 0, 0); // actor position
	mycubeboundsActorR->SetPosition(0, 0, 0); // actor position
	mycubeatomsActorR->SetPosition(0, 0, 0); // actor position
	mycubebondsActorR->SetPosition(0, 0, 0); // actor position

	myvtkwin->Render();
}
/******************************************************************************
Disable the axes widget
******************************************************************************/
void Display2Cube::enable_off_axes_widget()
{
	axeswidgetL->EnabledOff();
	axeswidgetR->EnabledOff();
}
/*****************************************************************************
Load a molecule from a cube file.
Related with MOs.
******************************************************************************/
void Display2Cube::cubeA(char* cubefile)
{
	// read the file
	mygausscubereadL->SetFileName(cubefile);
	mygausscubereadL->Update();

	/*begin to load the molecule*/
	// load the atoms
	mySphereL->SetCenter(0, 0, 0);
	mySphereL->SetRadius(1.2);
	mySphereL->SetThetaResolution(32);
	mySphereL->SetStartTheta(0);
	mySphereL->SetEndTheta(360);
	mySphereL->SetPhiResolution(32);
	mySphereL->SetStartPhi(0);
	mySphereL->SetEndPhi(180);

	myGlyphL->SetInputConnection(mygausscubereadL->GetOutputPort());
	myGlyphL->SetSourceConnection(mySphereL->GetOutputPort());
	myGlyphL->SetColorMode(1);
	myGlyphL->SetColorModeToColorByScalar();
	myGlyphL->ScalingOn();
	myGlyphL->SetScaleMode(2);
	myGlyphL->SetScaleFactor(1.0);
	//myGlyphL->SetScaleModeToDataScalingOff();

	myAtomsMapperL->SetInputConnection(myGlyphL->GetOutputPort());
	myAtomsMapperL->UseLookupTableScalarRangeOff();
	myAtomsMapperL->SetScalarVisibility(1);
	myAtomsMapperL->SetScalarModeToDefault();

	mycubeatomsActorL->SetMapper(myAtomsMapperL);
	mycubeatomsActorL->GetProperty()->SetRepresentationToSurface();
	mycubeatomsActorL->GetProperty()->SetInterpolationToGouraud();
	mycubeatomsActorL->GetProperty()->SetAmbient(0.1);
	mycubeatomsActorL->GetProperty()->SetDiffuse(0.3);
	mycubeatomsActorL->GetProperty()->SetSpecular(0.9);
	mycubeatomsActorL->GetProperty()->SetSpecularPower(200);
	mycubeatomsActorL->GetProperty()->SetSpecularColor(1, 1, 1);
	mycubeatomsActorL->GetProperty()->SetColor(1, 1, 1);
	mycubeatomsActorL->GetProperty()->LightingOn();
	mycubeatomsActorL->SetScale(sscale);
	myrenL->AddActor(mycubeatomsActorL);

	// load bonds
	myTubeL->SetInputConnection(mygausscubereadL->GetOutputPort());
	myTubeL->SetNumberOfSides(32);
	myTubeL->SetCapping(1);
	myTubeL->SetRadius(0.4);
	myTubeL->SetVaryRadius(0);
	myTubeL->SetRadiusFactor(10);

	myBondsMapperL->SetInputConnection(myTubeL->GetOutputPort());
	myBondsMapperL->UseLookupTableScalarRangeOff();
	myBondsMapperL->ScalarVisibilityOn();
	myBondsMapperL->SetScalarModeToDefault();

	mycubebondsActorL->SetMapper(myBondsMapperL);
	mycubebondsActorL->GetProperty()->SetRepresentationToSurface();
	mycubebondsActorL->GetProperty()->SetInterpolationToGouraud();
	mycubebondsActorL->GetProperty()->SetAmbient(0.1);
	mycubebondsActorL->GetProperty()->SetDiffuse(0.3);
	mycubebondsActorL->GetProperty()->SetSpecular(0.9);
	mycubebondsActorL->GetProperty()->SetSpecularPower(200);
	mycubebondsActorL->GetProperty()->SetSpecularColor(1, 1, 1);
	mycubebondsActorL->GetProperty()->SetColor(1, 1, 1);
	mycubebondsActorL->GetProperty()->LightingOn();
	mycubebondsActorL->SetScale(sscale);
	myrenL->AddActor(mycubebondsActorL);

	/*begin to load the orbitals*/
	// contours
	mycontourL->SetInputData(mygausscubereadL->GetGridOutput());
	mycontourL->GenerateValues(3, -0.05, 0.05);

	mycontourMapperL->SetInputConnection(mycontourL->GetOutputPort());
	mycontourMapperL->SetScalarRange(-.05, .05);
	mycontourMapperL->UseLookupTableScalarRangeOff();
	mycontourMapperL->SetColorModeToDefault();

	mycontourActorL->SetMapper(mycontourMapperL);
	mycontourActorL->SetScale(sscale);
	mycontourActorL->GetProperty()->SetAmbient(0.1);
	mycontourActorL->GetProperty()->SetDiffuse(0.3);
	mycontourActorL->GetProperty()->SetSpecular(0.9);
	mycontourActorL->GetProperty()->SetSpecularPower(200);
	mycontourActorL->GetProperty()->LightingOn();
	mycontourActorL->GetProperty()->SetOpacity(.3);
	myrenL->AddActor(mycontourActorL);
	// set the bounds
	myboundsL->SetInputData(mygausscubereadL->GetGridOutput());
	myboundsMapperL->SetInputConnection(myboundsL->GetOutputPort());
	mycubeboundsActorL->SetMapper(myboundsMapperL);
	mycubeboundsActorL->SetScale(sscale);
	mycubeboundsActorL->GetProperty()->SetColor(0, 0, 0);
	mycubeboundsActorL->GetBounds();
	myrenL->AddActor(mycubeboundsActorL);

	/*reset origin*/
	double *num;
	double num1, num2, num3;
	num = mycubeatomsActorL->GetCenter();
	num1 = *num;
	num2 = *++num;
	num3 = *++num;
	mycubeatomsActorL->SetPosition(-num1, -num2, -num3);
	mycubebondsActorL->SetPosition(-num1, -num2, -num3);
	mycontourActorL->SetPosition(-num1, -num2, -num3);
	mycubeboundsActorL->SetPosition(-num1, -num2, -num3);

	myvtkwin->Render();
}
/*****************************************************************************
Load a molecule from a cube file.
Related with MOs.
******************************************************************************/
void Display2Cube::cubeB(char* cubefile)
{
	// read the file
	mygausscubereadR->SetFileName(cubefile);
	mygausscubereadR->Update();

	/*begin to load the molecule*/
	// load the atoms
	mySphereR->SetCenter(0, 0, 0);
	mySphereR->SetRadius(1.2);
	mySphereR->SetThetaResolution(32);
	mySphereR->SetStartTheta(0);
	mySphereR->SetEndTheta(360);
	mySphereR->SetPhiResolution(32);
	mySphereR->SetStartPhi(0);
	mySphereR->SetEndPhi(180);

	myGlyphR->SetInputConnection(mygausscubereadR->GetOutputPort());
	myGlyphR->SetSourceConnection(mySphereR->GetOutputPort());
	myGlyphR->SetColorMode(1);
	myGlyphR->SetColorModeToColorByScalar();
	myGlyphR->ScalingOn();
	myGlyphR->SetScaleMode(2);
	myGlyphR->SetScaleFactor(1.0);
	//myGlyphR->SetScaleModeToDataScalingOff();

	myAtomsMapperR->SetInputConnection(myGlyphR->GetOutputPort());
	myAtomsMapperR->UseLookupTableScalarRangeOff();
	myAtomsMapperR->SetScalarVisibility(1);
	myAtomsMapperR->SetScalarModeToDefault();

	mycubeatomsActorR->SetMapper(myAtomsMapperR);
	mycubeatomsActorR->GetProperty()->SetRepresentationToSurface();
	mycubeatomsActorR->GetProperty()->SetInterpolationToGouraud();
	mycubeatomsActorR->GetProperty()->SetAmbient(0.1);
	mycubeatomsActorR->GetProperty()->SetDiffuse(0.3);
	mycubeatomsActorR->GetProperty()->SetSpecular(0.9);
	mycubeatomsActorR->GetProperty()->SetSpecularPower(200);
	mycubeatomsActorR->GetProperty()->SetSpecularColor(1, 1, 1);
	mycubeatomsActorR->GetProperty()->SetColor(1, 1, 1);
	mycubeatomsActorR->GetProperty()->LightingOn();
	mycubeatomsActorR->SetScale(sscale);
	myrenR->AddActor(mycubeatomsActorR);

	// load bonds
	myTubeR->SetInputConnection(mygausscubereadR->GetOutputPort());
	myTubeR->SetNumberOfSides(32);
	myTubeR->SetCapping(1);
	myTubeR->SetRadius(0.4);
	myTubeR->SetVaryRadius(0);
	myTubeR->SetRadiusFactor(10);

	myBondsMapperR->SetInputConnection(myTubeR->GetOutputPort());
	myBondsMapperR->UseLookupTableScalarRangeOff();
	myBondsMapperR->ScalarVisibilityOn();
	myBondsMapperR->SetScalarModeToDefault();

	mycubebondsActorR->SetMapper(myBondsMapperR);
	mycubebondsActorR->GetProperty()->SetRepresentationToSurface();
	mycubebondsActorR->GetProperty()->SetInterpolationToGouraud();
	mycubebondsActorR->GetProperty()->SetAmbient(0.1);
	mycubebondsActorR->GetProperty()->SetDiffuse(0.3);
	mycubebondsActorR->GetProperty()->SetSpecular(0.9);
	mycubebondsActorR->GetProperty()->SetSpecularPower(200);
	mycubebondsActorR->GetProperty()->SetSpecularColor(1, 1, 1);
	mycubebondsActorR->GetProperty()->SetColor(1, 1, 1);
	mycubebondsActorR->GetProperty()->LightingOn();
	mycubebondsActorR->SetScale(sscale);
	myrenR->AddActor(mycubebondsActorR);

	/*begin to load the orbitals*/
	// contours
	mycontourR->SetInputData(mygausscubereadR->GetGridOutput());
	mycontourR->GenerateValues(3, -0.05, 0.05);

	mycontourMapperR->SetInputConnection(mycontourR->GetOutputPort());
	mycontourMapperR->SetScalarRange(-.05, .05);
	mycontourMapperR->UseLookupTableScalarRangeOff();
	mycontourMapperR->SetColorModeToDefault();

	mycontourActorR->SetMapper(mycontourMapperR);
	mycontourActorR->SetScale(sscale);
	mycontourActorR->GetProperty()->SetAmbient(0.1);
	mycontourActorR->GetProperty()->SetDiffuse(0.3);
	mycontourActorR->GetProperty()->SetSpecular(0.9);
	mycontourActorR->GetProperty()->SetSpecularPower(200);
	mycontourActorR->GetProperty()->LightingOn();
	mycontourActorR->GetProperty()->SetOpacity(.3);
	myrenR->AddActor(mycontourActorR);
	// set the bounds
	myboundsR->SetInputData(mygausscubereadR->GetGridOutput());
	myboundsMapperR->SetInputConnection(myboundsR->GetOutputPort());
	mycubeboundsActorR->SetMapper(myboundsMapperR);
	mycubeboundsActorR->SetScale(sscale);
	mycubeboundsActorR->GetProperty()->SetColor(0, 0, 0);
	mycubeboundsActorR->GetBounds();
	myrenR->AddActor(mycubeboundsActorR);

	/*reset origin*/
	double *num;
	double num1, num2, num3;
	num = mycubeatomsActorR->GetCenter();
	num1 = *num;
	num2 = *++num;
	num3 = *++num;
	mycubeatomsActorR->SetPosition(-num1, -num2, -num3);
	mycubebondsActorR->SetPosition(-num1, -num2, -num3);
	mycontourActorR->SetPosition(-num1, -num2, -num3);
	mycubeboundsActorR->SetPosition(-num1, -num2, -num3);

	myvtkwin->Render();
}
/******************************************************************************
Set the background color for vtk window.
******************************************************************************/
void Display2Cube::background_color()
{
	double r = 1.0;
	double g = 1.0;
	double b = 1.0;
	if (fl_color_chooser("Color", r, g, b, -1))
	{
		myrenL->SetBackground(r, g, b);
		myrenR->SetBackground(r, g, b);
		myvtkwin->Render();
		return;
	}
}
/******************************************************************************
Write the vtk window port to .png
******************************************************************************/
void Display2Cube::window2image(char* filename)
{
	vtkWindowToImageFilter* mywintoimg = vtkWindowToImageFilter::New();
	vtkPNGWriter* mypngwrite = vtkPNGWriter::New();

	mywintoimg->SetInput(myvtkwin);
	mywintoimg->SetScale(1);
	mywintoimg->SetInputBufferTypeToRGBA();
	mywintoimg->ReadFrontBufferOff();
	mywintoimg->Update();

	mypngwrite->SetFileName(filename);
	mypngwrite->SetInputConnection(mywintoimg->GetOutputPort());
	mypngwrite->Write();

	mywintoimg->Delete();
	mypngwrite->Delete();

	myvtkwin->Render();
}
/******************************************************************************
Write the vtk window port to .png
******************************************************************************/
void Display2Cube::cubeA_par_set(int bounding_box, double opacity1, int NO_contour_lines, 
	double iso_low, double iso_high, double sca_low, double sca_high, double hbscale, double bscale, int rep)
{
	// bounding box
	switch (bounding_box)
	{
	case 1:
		myrenL->AddActor(mycubeboundsActorL);
		break;
	default:
		myrenL->AddActor(mycubeboundsActorL);
		myrenL->RemoveActor(mycubeboundsActorL);
		break;
	}
	// opacity
	mycontourActorL->GetProperty()->SetOpacity(opacity1);
	mycontourActorL->Modified();
	// contours
	mycontourL->GenerateValues(NO_contour_lines, iso_low, iso_high);
	mycontourL->Update();
	// scalars
	mycontourMapperL->SetScalarRange(sca_low, sca_high);
	mycontourMapperL->Modified();
	// HBScale
	mygausscubereadL->SetHBScale(hbscale);
	mygausscubereadL->SetBScale(bscale);
	mygausscubereadL->Update();
	// representation
	switch (rep)
	{
	case 1:
		mycontourActorL->GetProperty()->SetRepresentationToWireframe();
		break;
	default:
		mycontourActorL->GetProperty()->SetRepresentationToSurface();
		break;
	}

	myvtkwin->Render();
}
/******************************************************************************
Write the vtk window port to .png
******************************************************************************/
void Display2Cube::cubeB_par_set(int bounding_box, double opacity1, int NO_contour_lines,
	double iso_low, double iso_high, double sca_low, double sca_high, double hbscale, double bscale, int rep)
{
	// bounding box
	switch (bounding_box)
	{
	case 1:
		myrenR->AddActor(mycubeboundsActorR);
		break;
	default:
		myrenR->AddActor(mycubeboundsActorR);
		myrenR->RemoveActor(mycubeboundsActorR);
		break;
	}
	// opacity
	mycontourActorR->GetProperty()->SetOpacity(opacity1);
	mycontourActorR->Modified();
	// contours
	mycontourR->GenerateValues(NO_contour_lines, iso_low, iso_high);
	mycontourR->Update();
	// scalars
	mycontourMapperR->SetScalarRange(sca_low, sca_high);
	mycontourMapperR->Modified();
	// HBScale
	mygausscubereadR->SetHBScale(hbscale);
	mygausscubereadR->SetBScale(bscale);
	mygausscubereadR->Update();
	// representation
	switch (rep)
	{
	case 1:
		mycontourActorR->GetProperty()->SetRepresentationToWireframe();
		break;
	default:
		mycontourActorR->GetProperty()->SetRepresentationToSurface();
		break;
	}

	myvtkwin->Render();
}

#endif