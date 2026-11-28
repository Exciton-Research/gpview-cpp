/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "GenFunc.h"
#include "DisplayMolecule.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
Constructor
******************************************************************************/
DisplayMolecule::DisplayMolecule(vtkRenderWindow * gpvrenwin)
{
	myvtkwin = gpvrenwin;
	myvtkwin->SetSize(800, 600);
	//myvtkwin->SetPosition(650, 120);
	myvtkwin->AddRenderer(myrenderer);
	myrenderer->SetBackground(0.9, 0.95, 1.0);
	myvtkwin->SetWindowName("GPView Molecule");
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
	axeswidget->SetOutlineColor(0, 0, 0);
	axeswidget->SetOrientationMarker(myaxesactor);
	axeswidget->SetInteractor(myvtkwin->GetInteractor());
	axeswidget->SetCurrentRenderer(myrenderer);
	axeswidget->SetViewport(0.0, 0.0, 0.15, 0.2);
	axeswidget->EnabledOn();
	axeswidget->InteractiveOff();

	myaxesactor->Delete();
	myvtkwin->Render();
}
/*****************************************************************************
Constructor
******************************************************************************/
DisplayMolecule::DisplayMolecule(vtkRenderWindow * gpvrenwin, int)
{
	myvtkwin = gpvrenwin;
	myvtkwin->SetSize(800, 600);
	//myvtkwin->SetPosition(650, 120);
	myvtkwin->AddRenderer(myrenderer);
	myrenderer->SetBackground(0.9, 0.95, 1.0);
	myvtkwin->SetWindowName("GPView Molecule");
	/*Welcome Text Actor*/
	gpvwelcome->SetInput("Welcome to GPView !");
	gpvwelcome->SetDisplayPosition(400, 300);
	gpvwelcome->GetTextProperty()->SetJustificationToCentered();
	gpvwelcome->GetTextProperty()->SetFontSize(50);
	gpvwelcome->GetTextProperty()->SetBold(1);
	gpvwelcome->GetTextProperty()->SetItalic(1);
	gpvwelcome->GetTextProperty()->SetColor(0.2, 0.2, 0.5);
	myrenderer->AddActor(gpvwelcome);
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
	axeswidget->SetOutlineColor(0, 0, 0);
	axeswidget->SetOrientationMarker(myaxesactor);
	axeswidget->SetInteractor(myvtkwin->GetInteractor());
	axeswidget->SetCurrentRenderer(myrenderer);
	axeswidget->SetViewport(0.0, 0.0, 0.15, 0.2);
	axeswidget->EnabledOn();
	axeswidget->InteractiveOff();
	myaxesactor->Delete();

	myvtkwin->Render();
}
/*****************************************************************************
Destructor
******************************************************************************/
DisplayMolecule::~DisplayMolecule()
{
	myvtkwin->RemoveRenderer(myrenderer);
	myrenderer->Delete();
	gpvwelcome->Delete();
	axeswidget->Delete();
	// Actors
	mymoleculeatcor->Delete();
	mymolvdwactor->Delete();
	mylbatActor2D->Delete();
	myMCActor2D->Delete();
	mypdbribbonactor->Delete();
	mypdbmolactor->Delete();
	mypdbAtoms->Delete();
	mypdbBonds->Delete();
	mypdbAtoms2->Delete();
	mypdbBonds2->Delete();
	mycubeatomsActor->Delete();
	mycubebondsActor->Delete();
	mycontourActor->Delete();
	mycubeboundsActor->Delete();
	mycutplaneActor->Delete(); 
	// Mappers
	mymolmapper->Delete();
	mymolmappervdw->Delete();
	mylabelplaeceMapper->Delete();
	polyDataMapper->Delete();
	mypdbmapper->Delete();
	mypdbAtomsMapper->Delete();
	mypdbAtomsMapper2->Delete();
	mypdbBondsMapper->Delete();
	mypdbBondsMapper2->Delete();
	myAtomsMapper->Delete();
	myBondsMapper->Delete();
	mycontourMapper->Delete();
	myboundsMapper->Delete();
	mycutterMapper->Delete();
	// Filters and Others
	mycontour->Delete();
	ribbonFilter->Delete();
	mypdbGlyph->Delete();
	mypdbGlyph2->Delete();
	// Source and Read
	mypdbTube->Delete();
	mypdbSphere->Delete();
	mypdbpoint->Delete();
	mypdbreader->Delete();
}
/******************************************************************************
Reset the vtk window and related pointer.
******************************************************************************/
void DisplayMolecule::reset_win_size(int setwidth, int setheight)
{
	myvtkwin->SetSize(setwidth, setheight);
	myvtkwin->Render();
}
/******************************************************************************
Reset the vtk window and related pointer.
******************************************************************************/
void DisplayMolecule::reset_win_position(int x, int y)
{
	//myvtkwin->SetPosition(x, y);
	myvtkwin->Render();
}
/******************************************************************************
Reset the vtk window and related pointer.
******************************************************************************/
void DisplayMolecule::reset()
{
	// Axes Widget Enable
	axeswidget->EnabledOn();
	axeswidget->InteractiveOff();
	// Welcome Actor
	myrenderer->AddActor(gpvwelcome);
	myrenderer->RemoveActor(gpvwelcome);
	// gjf log xyz
	myrenderer->AddActor(mymoleculeatcor);
	myrenderer->RemoveActor(mymoleculeatcor);
	myrenderer->AddActor(mymolvdwactor);
	myrenderer->RemoveActor(mymolvdwactor);
	myrenderer->AddActor(mylbatActor2D);
	myrenderer->RemoveActor(mylbatActor2D);
	myrenderer->AddViewProp(myMCActor2D);
	myrenderer->RemoveViewProp(myMCActor2D);
	mymolmapper->UseBallAndStickSettings();
	// pdb
	myrenderer->AddActor(mypdbribbonactor);
	myrenderer->RemoveActor(mypdbribbonactor);
	myrenderer->AddActor(mypdbmolactor);
	myrenderer->RemoveActor(mypdbmolactor);
	myrenderer->AddActor(mypdbAtoms);
	myrenderer->RemoveActor(mypdbAtoms);
	myrenderer->AddActor(mypdbBonds);
	myrenderer->RemoveActor(mypdbBonds);
	myrenderer->AddActor(mypdbAtoms2);
	myrenderer->RemoveActor(mypdbAtoms2);
	myrenderer->AddActor(mypdbBonds2);
	myrenderer->RemoveActor(mypdbBonds2);
	mypdbribbonactor->SetPosition(0, 0, 0); // actor position
	mypdbmolactor->SetPosition(0, 0, 0); // actor position
	mypdbAtoms->SetPosition(0, 0, 0); // actor position
	mypdbBonds->SetPosition(0, 0, 0); // actor position
	mypdbAtoms2->SetPosition(0, 0, 0); // actor position
	mypdbBonds2->SetPosition(0, 0, 0); // actor position
	// cube
	myrenderer->AddActor(mycontourActor);
	myrenderer->RemoveActor(mycontourActor);
	myrenderer->AddActor(mycubeboundsActor);
	myrenderer->RemoveActor(mycubeboundsActor);
	myrenderer->AddActor(mycubeatomsActor);
	myrenderer->RemoveActor(mycubeatomsActor);
	myrenderer->AddActor(mycubebondsActor);
	myrenderer->RemoveActor(mycubebondsActor);
	myrenderer->AddActor(mycutplaneActor);
	myrenderer->RemoveActor(mycutplaneActor);
	mycontourActor->SetPosition(0, 0, 0); // actor position
	mycubeboundsActor->SetPosition(0, 0, 0); // actor position
	mycubeatomsActor->SetPosition(0, 0, 0); // actor position
	mycubebondsActor->SetPosition(0, 0, 0); // actor position

	myvtkwin->Render();
}
/******************************************************************************
Disable the axes widget
******************************************************************************/
void DisplayMolecule::enable_off_axes_widget()
{
	axeswidget->EnabledOff();
}
/******************************************************************************
Set the background color for vtk window.
******************************************************************************/
void DisplayMolecule::background_color()
{
	double r = 1.0;
	double g = 1.0;
	double b = 1.0;
	if (fl_color_chooser("Color", r, g, b, -1))
	{
		myrenderer->SetBackground(r, g, b);
		myvtkwin->Render();
		return;
	}
}
/******************************************************************************
Write the vtk window port to .png
******************************************************************************/
void DisplayMolecule::window2image(char* filename)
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
For GPV-NAMD save window screen-shot.
******************************************************************************/
void DisplayMolecule::window2image2(char* filename)
{
	vtkWindowToImageFilter* mywintoimg = vtkWindowToImageFilter::New();
	vtkPNGWriter* mypngwrite = vtkPNGWriter::New();

	myvtkwin->SetSize(800, 600);
	myvtkwin->Render();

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

	myvtkwin->SetSize(400, 300);
	myvtkwin->Render();
}
/******************************************************************************
Write the .avi video for the animation.
******************************************************************************/
void DisplayMolecule::video_win2avi(int natoms, vector<int> &atn, 
	vector<double> &xx, vector<double> &yy, vector<double> &zz, string filename,
	int rate, int qual, int bondorder)
{
	int select_mol;
	int nmolecules = atn.size() / natoms;
	vtkWindowToImageFilter* mywintoimg1 = vtkWindowToImageFilter::New();
	//vtkAVIWriter* myaviw = vtkAVIWriter::New();
	vtkOggTheoraWriter* myaviw = vtkOggTheoraWriter::New();
	mywintoimg1->SetInput(myvtkwin);

	myaviw->SetFileName(filename.c_str());
	myaviw->SetInputConnection(mywintoimg1->GetOutputPort());
	
	myaviw->SetRate(rate);
	myaviw->SetQuality(qual);
	myaviw->Start();

	cout << showpoint << fixed;
	cout << "Frame: " << endl;
	for (select_mol = 0; select_mol <= nmolecules - 1; select_mol++)
	{
		cout << setw(18) << select_mol << "\r";
		gjf_log_xyz(select_mol, natoms, atn, xx, yy, zz, 0, bondorder);
		mywintoimg1->Modified();
		myaviw->Write();
	}
	cout << endl;
	myaviw->End();
	mywintoimg1->Delete();
	myaviw->Delete();
}
/*****************************************************************************
Render the molecule and display.
******************************************************************************/
void DisplayMolecule::gjf_log_xyz(int select_mol, int natoms,
	vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz, 
	int resetorigin, int multibond)
{
	double sscale1 = 0.05;
	if (resetorigin)
	{
		mymoleculeatcor->SetPosition(0, 0, 0);
		mymolvdwactor->SetPosition(0, 0, 0);
	}
	vector<vtkAtom> atom;
	vector<vtkBond> bond;
	float atpos1[3], atpos2[3];
	float atlen;
	int nmolecules = atn.size() / natoms;
	int bondorder;

	mymolecule->ReleaseData();
	/*begin to display the molecule in vtk.*/
	for (int i = 0; i <= natoms - 1; i++) // Atoms
	{
		atom.push_back(mymolecule->AppendAtom(
			atn.at(i + natoms*select_mol),
			xx.at(i + natoms*select_mol),
			yy.at(i + natoms*select_mol),
			zz.at(i + natoms*select_mol)));
	}
	for (int i = 0; i <= natoms - 1; i++) // bonds
	{
		for (int j = 0; j <= natoms - 1; j++)
		{
			if (i != j)
			{
				atom.at(i).GetPosition(atpos1);
				atom.at(j).GetPosition(atpos2);
				atlen = (atpos1[0] - atpos2[0])*(atpos1[0] - atpos2[0]);
				atlen += (atpos1[1] - atpos2[1])*(atpos1[1] - atpos2[1]);
				atlen += (atpos1[2] - atpos2[2])*(atpos1[2] - atpos2[2]);
				atlen = sqrt(atlen);
				bondorder = bondlegnth2connect(atom.at(i).GetAtomicNumber(), atom.at(j).GetAtomicNumber(), atlen);
				if (bondorder != 0)
				{
					if (multibond == 1)
					{
						mymolecule->AppendBond(atom.at(i), atom.at(j), bondorder);
					}
					if (multibond == 0)
					{
						mymolecule->AppendBond(atom.at(i), atom.at(j));
					}
				}
			}				
		}
	}
	// molecule mapper
	mymolmapper->RemoveAllInputs();
	mymolmapper->AddInputDataObject(mymolecule);
	mymolmapper->RenderAtomsOn();
	mymolmapper->RenderBondsOn();
	mymolmapper->SetBondColorModeToDiscreteByAtom();
	mymolmapper->UseLookupTableScalarRangeOff();
	mymolmapper->UseMultiCylindersForBondsOn();
	// molecule actor
	//mymoleculeatcor->GetProperty()->ShadingOn();
	mymoleculeatcor->GetProperty()->LightingOn();
	mymoleculeatcor->GetProperty()->SetRepresentationToSurface();
	mymoleculeatcor->GetProperty()->SetAmbient(0.1);
	mymoleculeatcor->GetProperty()->SetDiffuse(0.6);
	mymoleculeatcor->GetProperty()->SetSpecular(0.8);
	mymoleculeatcor->GetProperty()->SetSpecularPower(200);
	mymoleculeatcor->SetScale(sscale1);
	mymoleculeatcor->SetMapper(mymolmapper);
	// molecule mapper 2 for VDW spheres
	mymolmappervdw->RemoveAllInputs();
	mymolmappervdw->AddInputDataObject(mymolecule);
	mymolmappervdw->RenderAtomsOn();
	mymolmappervdw->RenderBondsOn();
	mymolmappervdw->UseVDWSpheresSettings();
	mymolmappervdw->SetBondColorModeToDiscreteByAtom();
	mymolmappervdw->UseLookupTableScalarRangeOff();
	// actor VDW
	mymolvdwactor->SetMapper(mymolmappervdw);
	mymolvdwactor->GetProperty()->LightingOn();
	mymolvdwactor->GetProperty()->SetRepresentationToSurface();
	mymolvdwactor->GetProperty()->SetAmbient(0.1);
	mymolvdwactor->GetProperty()->SetDiffuse(0.6);
	mymolvdwactor->GetProperty()->SetSpecular(0.8);
	mymolvdwactor->GetProperty()->SetSpecularPower(200);
	mymolvdwactor->SetScale(sscale1);
	mymolvdwactor->GetProperty()->SetOpacity(1.0);
	myrenderer->AddActor(mymoleculeatcor);
	// reset origin or center
	if (resetorigin)
	{
		double *num;
		num = mymoleculeatcor->GetCenter();
		mol_origin[0] = *num;
		mol_origin[1] = *++num;
		mol_origin[2] = *++num;
		
		mymoleculeatcor->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
		mymolvdwactor->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	}
	/*Label Atoms*/
	vtkPoints* mymolpt = vtkPoints::New();
	vtkStringArray* mystrpt = vtkStringArray::New();
	vtkIntArray* myintpt = vtkIntArray::New();
	myintpt->SetName("AtomicNumber");
	mystrpt->SetName("AtomicLabel");
	for (unsigned int i = 0; i <= natoms - 1; i++)
	{
		string getsome;
		vector<string> getsome2;
		atn2atsymbol(atn.at(i), getsome2);
		getsome = getsome2.at(0);
		getsome.append(inttostring(i + 1));

		mystrpt->InsertNextValue(getsome.c_str());
		myintpt->InsertNextValue(atn.at(i));
		if (resetorigin)
		{
			mymolpt->InsertNextPoint(
				xx.at(i + natoms*select_mol)*sscale1 - mol_origin[0], 
				yy.at(i + natoms*select_mol)*sscale1 - mol_origin[1], 
				zz.at(i + natoms*select_mol)*sscale1 - mol_origin[2]);
		}
		else
		{
			mymolpt->InsertNextPoint(
				xx.at(i + natoms*select_mol)*sscale1, 
				yy.at(i + natoms*select_mol)*sscale1, 
				zz.at(i + natoms*select_mol)*sscale1);
		}
	}
	mydatapt->SetPoints(mymolpt);
	mydatapt->GetPointData()->AddArray(mystrpt);
	mydatapt->GetPointData()->AddArray(myintpt);

	myhier->SetInputData(mydatapt);
	myhier->SetLabelArrayName("AtomicLabel");
	myhier->SetPriorityArrayName("AtomicNumber");
	myhier->GetTextProperty()->SetColor(0, 0, 0);
	myhier->GetTextProperty()->SetFontSize(14);
	myhier->Update();
	mylabelplaeceMapper->SetInputConnection(myhier->GetOutputPort());
	mylbatActor2D->SetMapper(mylabelplaeceMapper);
	mylbatActor2D->SetVisibility(1);

	myvtkwin->Render();
	mymolpt->Delete();
	mystrpt->Delete();
	myintpt->Delete();
}
/*****************************************************************************
Settings for molecules
******************************************************************************/
void DisplayMolecule::gjflogxyz_setting(int options)
{
	switch (options)
	{
	case 1:
		mymolmapper->UseBallAndStickSettings();
		break;
	case 2:
		mymolmapper->UseLiquoriceStickSettings();
		break;
	case 3:
		mymolmapper->UseVDWSpheresSettings();
		break;
	case 4:
		mymolmapper->UseFastSettings();
		break;
	default:
		mymolmapper->UseBallAndStickSettings();
		break;
	}
	mymolmapper->SetBondColorModeToDiscreteByAtom();
	myvtkwin->Render();
}
/*****************************************************************************
Show/hide VDW spheres for molecules.
******************************************************************************/
void DisplayMolecule::sh_vdw(int options)
{
	switch (options)
	{
	case 1:
		myrenderer->AddActor(mymolvdwactor);
		break;
	default:
		myrenderer->AddActor(mymolvdwactor);
		myrenderer->RemoveActor(mymolvdwactor);
		break;
	}
	
	myvtkwin->Render();
}
/*****************************************************************************
Show/hide Labels of atoms.
******************************************************************************/
void DisplayMolecule::sh_atlabels(int options)
{
	switch (options)
	{
	case 1:
		myrenderer->AddViewProp(mylbatActor2D);
		break;
	default:
		myrenderer->AddViewProp(mylbatActor2D);
		myrenderer->RemoveViewProp(mylbatActor2D);
		break;
	}

	myvtkwin->Render();
}
/*****************************************************************************
Mulliken Atomic Charge
******************************************************************************/
void DisplayMolecule::MullikenAtomicCharge(int select_mol, int natoms,
	vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz,
	int resetorigin, vector<double> &mcharge)
{
	double sscale1 = 0.05;

	float atpos1[3], atpos2[3];
	float atlen;
	vtkPoints* mymolpt = vtkPoints::New();
	vtkStringArray* mystrpt = vtkStringArray::New();
	vtkIntArray* myintpt = vtkIntArray::New();
	myintpt->SetName("AtomicNumber");
	mystrpt->SetName("AtomicCharge");
	for (unsigned int i = 0; i <= natoms - 1; i++)
	{
		string getsome;
		getsome = doubletostring(mcharge.at(i));

		mystrpt->InsertNextValue(getsome.c_str());
		myintpt->InsertNextValue(atn.at(i));
		if (resetorigin)
		{
			mymolpt->InsertNextPoint(
				xx.at(i + natoms*select_mol)*sscale1 - mol_origin[0],
				yy.at(i + natoms*select_mol)*sscale1 - mol_origin[1],
				zz.at(i + natoms*select_mol)*sscale1 - mol_origin[2]);
		}
		else
		{
			mymolpt->InsertNextPoint(
				xx.at(i + natoms*select_mol)*sscale1,
				yy.at(i + natoms*select_mol)*sscale1,
				zz.at(i + natoms*select_mol)*sscale1);
		}
	}
	myMCdatapt->SetPoints(mymolpt);
	myMCdatapt->GetPointData()->AddArray(mystrpt);
	myMCdatapt->GetPointData()->AddArray(myintpt);

	myMChier->SetInputData(myMCdatapt);
	myMChier->SetLabelArrayName("AtomicCharge");
	myMChier->SetPriorityArrayName("AtomicNumber");
	myMChier->GetTextProperty()->SetColor(0, 0, 0);
	myMChier->GetTextProperty()->SetFontSize(16);
	myMChier->Update();
	myMCplaeceMapper->SetInputConnection(myMChier->GetOutputPort());
	myMCActor2D->SetMapper(myMCplaeceMapper);
	myMCActor2D->SetVisibility(1);
}
/*****************************************************************************
Show/hide Mullikin Charge.
******************************************************************************/
void DisplayMolecule::sh_MClabels(int options)
{
	switch (options)
	{
	case 1:
		myrenderer->AddViewProp(myMCActor2D);
		break;
	default:
		myrenderer->AddViewProp(myMCActor2D);
		myrenderer->RemoveViewProp(myMCActor2D);
		break;
	}
	myvtkwin->Render();
}
/*****************************************************************************
Load a molecule from a pdb file.
******************************************************************************/
void DisplayMolecule::pdb(char* pdbfile)
{
	double* num;
	// file name
	mypdbreader->SetFileName(pdbfile);
	//mypdbreader->SetHBScale(1.1);
	//mypdbreader->SetBScale(1.1);
	mypdbreader->Update();
	cout << "Total number of atoms = " << mypdbreader->GetNumberOfAtoms() << endl;

	/*begin to load the molecule mapper slow*/
	// molecule mapper
	mypdbmapper->RemoveAllInputs();
	mypdbmapper->AddInputConnection(mypdbreader->GetOutputPort(1));
	mypdbmapper->RenderAtomsOn();
	mypdbmapper->RenderBondsOn();
	mypdbmapper->MapScalars(0.3);
	mypdbmapper->SetColorModeToMapScalars();
	mypdbmapper->Update();

	mypdbmolactor->SetMapper(mypdbmapper);
	mypdbmolactor->GetProperty()->SetRepresentationToSurface();
	mypdbmolactor->GetProperty()->SetAmbient(0.1);
	mypdbmolactor->GetProperty()->SetDiffuse(0.6);
	mypdbmolactor->GetProperty()->SetSpecular(0.8);
	mypdbmolactor->GetProperty()->SetSpecularPower(200);
	mypdbmolactor->GetProperty()->LightingOn();
	mypdbmolactor->SetScale(sscale);

	num = mypdbmolactor->GetCenter();
	mol_origin[0] = *num;
	mol_origin[1] = *++num;
	mol_origin[2] = *++num;
	mypdbmolactor->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);

	/*begin to load the molecule ribbon fast*/
	// ribbon filter
	ribbonFilter->SetInputConnection(mypdbreader->GetOutputPort(0));
	cout << ribbonFilter->GetPolyDataInput(0)->GetPoints()->GetNumberOfPoints();
	ribbonFilter->Update();
	// setup polydata mapper
	polyDataMapper->SetInputData(ribbonFilter->GetOutput());
	polyDataMapper->SetColorModeToDefault();
	polyDataMapper->UseLookupTableScalarRangeOff();
	polyDataMapper->Update();
	// actor
	mypdbribbonactor->SetScale(0.005);
	mypdbribbonactor->SetMapper(polyDataMapper);
	mypdbribbonactor->GetProperty()->SetRepresentationToSurface();
	mypdbribbonactor->GetProperty()->SetAmbient(0.1);
	mypdbribbonactor->GetProperty()->SetDiffuse(0.6);
	mypdbribbonactor->GetProperty()->SetSpecular(0.8);
	mypdbribbonactor->GetProperty()->SetSpecularPower(200);
	mypdbribbonactor->GetProperty()->LightingOn();
	myrenderer->AddActor(mypdbribbonactor);

	/*begin to load the Sphere and Tube*/
	// load the atoms
	mypdbSphere->SetCenter(0, 0, 0);
	mypdbSphere->SetRadius(0.13);
	mypdbSphere->SetThetaResolution(6);
	mypdbSphere->SetStartTheta(0);
	mypdbSphere->SetEndTheta(360);
	mypdbSphere->SetPhiResolution(6);
	mypdbSphere->SetStartPhi(0);
	mypdbSphere->SetEndPhi(180);

	mypdbGlyph->SetInputConnection(mypdbreader->GetOutputPort());
	mypdbGlyph->SetSourceConnection(mypdbSphere->GetOutputPort());
	mypdbGlyph->SetColorMode(1);
	mypdbGlyph->ScalingOn();
	mypdbGlyph->SetScaleMode(2);
	mypdbGlyph->SetScaleFactor(1.0);

	mypdbAtomsMapper->SetInputConnection(mypdbGlyph->GetOutputPort());
	mypdbAtomsMapper->SetColorModeToDefault();
	mypdbAtomsMapper->UseLookupTableScalarRangeOff();
	mypdbAtomsMapper->ScalarVisibilityOn();
	mypdbAtomsMapper->SetScalarModeToDefault();

	mypdbAtoms->SetMapper(mypdbAtomsMapper);
	mypdbAtoms->GetProperty()->SetRepresentationToSurface();
	mypdbAtoms->GetProperty()->SetAmbient(0.1);
	mypdbAtoms->GetProperty()->SetDiffuse(0.6);
	mypdbAtoms->GetProperty()->SetSpecular(0.8);
	mypdbAtoms->GetProperty()->SetSpecularPower(200);
	mypdbAtoms->GetProperty()->LightingOn();
	mypdbAtoms->SetScale(sscale);
	mypdbAtoms->SetNumberOfCloudPoints(mypdbreader->GetNumberOfAtoms());
	mypdbAtoms->SetUseBounds(1);
	// load bonds
	mypdbTube->SetInputConnection(mypdbreader->GetOutputPort());
	mypdbTube->SetNumberOfSides(8);
	mypdbTube->SetCapping(1);
	mypdbTube->SetRadius(0.09);
	mypdbTube->SetVaryRadius(0);
	mypdbTube->SetRadiusFactor(10);

	mypdbBondsMapper->SetInputConnection(mypdbTube->GetOutputPort());
	mypdbBondsMapper->SetColorModeToDirectScalars();
	mypdbBondsMapper->UseLookupTableScalarRangeOff();
	mypdbBondsMapper->ScalarVisibilityOn();
	mypdbBondsMapper->SetScalarModeToDefault();

	mypdbBonds->SetMapper(mypdbBondsMapper);
	mypdbBonds->GetProperty()->SetRepresentationToSurface();
	mypdbBonds->GetProperty()->SetRepresentationToSurface();
	mypdbBonds->GetProperty()->SetAmbient(0.1);
	mypdbBonds->GetProperty()->SetDiffuse(0.6);
	mypdbBonds->GetProperty()->SetSpecular(0.8);
	mypdbBonds->GetProperty()->SetSpecularPower(200);
	mypdbBonds->GetProperty()->LightingOn();
	mypdbBonds->SetScale(sscale);
	mypdbBonds->SetNumberOfCloudPoints(mypdbreader->GetNumberOfAtoms());
	mypdbBonds->SetUseBounds(1);

	/*Load molecule line and points*/
	// load atoms
	mypdbpoint->SetCenter(0, 0, 0);
	mypdbpoint->SetRadius(0.008);
	mypdbpoint->SetDistributionToShell();
	mypdbpoint->SetNumberOfPoints(20);

	mypdbGlyph2->SetInputConnection(mypdbreader->GetOutputPort());
	mypdbGlyph2->SetSourceConnection(mypdbpoint->GetOutputPort());
	mypdbGlyph2->SetColorMode(1);
	mypdbGlyph2->ScalingOn();
	mypdbGlyph2->SetScaleMode(2);
	mypdbGlyph2->SetScaleFactor(1.0);

	mypdbAtomsMapper2->SetInputConnection(mypdbGlyph2->GetOutputPort());
	mypdbAtomsMapper2->SetColorModeToDefault();
	mypdbAtomsMapper2->UseLookupTableScalarRangeOff();
	mypdbAtomsMapper2->ScalarVisibilityOn();
	mypdbAtomsMapper2->SetScalarModeToDefault();

	mypdbAtoms2->SetMapper(mypdbAtomsMapper2);
	mypdbAtoms2->GetProperty()->SetRepresentationToSurface();
	mypdbAtoms2->GetProperty()->SetRepresentationToSurface();
	mypdbAtoms2->GetProperty()->SetAmbient(0.1);
	mypdbAtoms2->GetProperty()->SetDiffuse(0.6);
	mypdbAtoms2->GetProperty()->SetSpecular(0.8);
	mypdbAtoms2->GetProperty()->SetSpecularPower(200);
	mypdbAtoms2->GetProperty()->LightingOn();
	mypdbAtoms2->SetScale(sscale);
	mypdbAtoms2->SetNumberOfCloudPoints(mypdbreader->GetNumberOfAtoms());
	mypdbAtoms2->SetUseBounds(1);
	// load bonds
	mysplinefilter->SetInputConnection(mypdbreader->GetOutputPort());
	
	mypdbBondsMapper2->SetInputConnection(mysplinefilter->GetOutputPort());
	mypdbBondsMapper2->SetColorModeToDirectScalars();
	mypdbBondsMapper2->UseLookupTableScalarRangeOff();
	mypdbBondsMapper2->ScalarVisibilityOn();
	mypdbBondsMapper2->SetScalarModeToDefault();

	mypdbBonds2->SetMapper(mypdbBondsMapper2);
	mypdbBonds2->GetProperty()->SetRepresentationToSurface();
	mypdbBonds2->GetProperty()->SetAmbient(0.1);
	mypdbBonds2->GetProperty()->SetDiffuse(0.6);
	mypdbBonds2->GetProperty()->SetSpecular(0.8);
	mypdbBonds2->GetProperty()->SetSpecularPower(200);
	mypdbBonds2->GetProperty()->LightingOn();
	mypdbBonds2->SetScale(sscale);
	mypdbBonds2->SetEstimatedRenderTime(100);
	mypdbBonds2->SetNumberOfCloudPoints(mypdbreader->GetNumberOfAtoms());
	mypdbBonds2->SetUseBounds(1);

	num = mypdbribbonactor->GetCenter();
	mol_origin[0] = *num;
	mol_origin[1] = *++num;
	mol_origin[2] = *++num;
	mypdbribbonactor->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	mypdbAtoms->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	mypdbBonds->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	mypdbAtoms2->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	mypdbBonds2->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);

	myvtkwin->Render();
}
/*****************************************************************************
Settings for pdb molecules
******************************************************************************/
void DisplayMolecule::pdb_setting(int options)
{
	myrenderer->AddActor(mypdbribbonactor);
	myrenderer->RemoveActor(mypdbribbonactor);
	myrenderer->AddActor(mypdbAtoms);
	myrenderer->RemoveActor(mypdbAtoms);
	myrenderer->AddActor(mypdbBonds);
	myrenderer->RemoveActor(mypdbBonds);
	myrenderer->AddActor(mypdbAtoms2);
	myrenderer->RemoveActor(mypdbAtoms2);
	myrenderer->AddActor(mypdbBonds2);
	myrenderer->RemoveActor(mypdbBonds2);
	myrenderer->AddActor(mypdbmolactor);
	myrenderer->RemoveActor(mypdbmolactor);
	switch (options)
	{
	case 1:
		myrenderer->AddActor(mypdbmolactor);
		mypdbmapper->UseBallAndStickSettings();
		break;
	case 2:
		myrenderer->AddActor(mypdbmolactor);
		mypdbmapper->UseLiquoriceStickSettings();
		break;
	case 3:
		myrenderer->AddActor(mypdbmolactor);
		mypdbmapper->UseVDWSpheresSettings();
		break;
	case 4:
		myrenderer->AddActor(mypdbmolactor);
		mypdbmapper->UseFastSettings();
		break;
	case 5:
		myrenderer->AddActor(mypdbribbonactor);
		break;
	case 6:
		myrenderer->AddActor(mypdbAtoms);
		myrenderer->AddActor(mypdbBonds);
		break;
	case 7:
		myrenderer->AddActor(mypdbAtoms2);
		myrenderer->AddActor(mypdbBonds2);
		break;
	default:
		myrenderer->AddActor(mypdbribbonactor);
		break;
	}
	mymolmapper->SetBondColorModeToDiscreteByAtom();
	myvtkwin->Render();
}
/*****************************************************************************
Load a molecule from a cube file.
Related with MOs.
******************************************************************************/
void DisplayMolecule::cube(char* cubefile)
{
	// read the file
	mygausscuberead->SetFileName(cubefile);
	mygausscuberead->Update();

	/*begin to load the molecule*/
	// load the atoms
	mySphere->SetCenter(0, 0, 0);
	mySphere->SetRadius(1.2);
	mySphere->SetThetaResolution(32);
	mySphere->SetStartTheta(0);
	mySphere->SetEndTheta(360);
	mySphere->SetPhiResolution(32);
	mySphere->SetStartPhi(0);
	mySphere->SetEndPhi(180);

	myGlyph->SetInputConnection(mygausscuberead->GetOutputPort());
	myGlyph->SetSourceConnection(mySphere->GetOutputPort());
	myGlyph->SetColorMode(1);
	myGlyph->SetColorModeToColorByScalar();
	myGlyph->ScalingOn();
	myGlyph->SetScaleMode(2);
	myGlyph->SetScaleFactor(1.0);
	
	myAtomsMapper->SetInputConnection(myGlyph->GetOutputPort());
	myAtomsMapper->UseLookupTableScalarRangeOff();
	myAtomsMapper->SetScalarVisibility(1);
	myAtomsMapper->SetScalarModeToDefault();

	mycubeatomsActor->SetMapper(myAtomsMapper);
	mycubeatomsActor->GetProperty()->SetRepresentationToSurface();
	mycubeatomsActor->GetProperty()->SetInterpolationToGouraud();
	mycubeatomsActor->GetProperty()->SetAmbient(0.1);
	mycubeatomsActor->GetProperty()->SetDiffuse(0.3);
	mycubeatomsActor->GetProperty()->SetSpecular(0.9);
	mycubeatomsActor->GetProperty()->SetSpecularPower(100);
	mycubeatomsActor->GetProperty()->LightingOn();
	mycubeatomsActor->SetScale(sscale);
	myrenderer->AddActor(mycubeatomsActor);

	// load bonds
	myTube->SetInputConnection(mygausscuberead->GetOutputPort());
	myTube->SetNumberOfSides(32);
	myTube->SetCapping(1);
	myTube->SetRadius(0.4);
	myTube->SetVaryRadius(0);
	myTube->SetRadiusFactor(10);

	myBondsMapper->SetInputConnection(myTube->GetOutputPort());
	myBondsMapper->UseLookupTableScalarRangeOff();
	myBondsMapper->ScalarVisibilityOn();
	myBondsMapper->SetScalarModeToDefault();

	mycubebondsActor->SetMapper(myBondsMapper);
	mycubebondsActor->GetProperty()->SetRepresentationToSurface();
	mycubebondsActor->GetProperty()->SetInterpolationToGouraud();
	mycubebondsActor->GetProperty()->SetAmbient(0.1);
	mycubebondsActor->GetProperty()->SetDiffuse(0.3);
	mycubebondsActor->GetProperty()->SetSpecular(0.9);
	mycubebondsActor->GetProperty()->SetSpecularPower(100);
	mycubebondsActor->GetProperty()->LightingOn();
	mycubebondsActor->SetScale(sscale);
	myrenderer->AddActor(mycubebondsActor);
	
	/*begin to load the orbitals*/
	// contours
	mycontour->SetInputData(mygausscuberead->GetGridOutput());
	mycontour->GenerateValues(3, -0.05, 0.05);

	mycontourMapper->SetInputConnection(mycontour->GetOutputPort());
	mycontourMapper->SetScalarRange(-.05, .05);
	mycontourMapper->UseLookupTableScalarRangeOff();
	mycontourMapper->SetColorModeToDefault();

	mycontourActor->SetMapper(mycontourMapper);
	mycontourActor->SetScale(sscale);
	mycontourActor->GetProperty()->SetRepresentationToSurface();
	mycontourActor->GetProperty()->SetAmbient(0.1);
	mycontourActor->GetProperty()->SetDiffuse(0.3);
	mycontourActor->GetProperty()->SetSpecular(0.9);
	mycontourActor->GetProperty()->SetSpecularPower(200);
	mycontourActor->GetProperty()->LightingOn();
	mycontourActor->GetProperty()->SetOpacity(.3);
	myrenderer->AddActor(mycontourActor);
	// set the bounds
	mybounds->SetInputData(mygausscuberead->GetGridOutput());
	myboundsMapper->SetInputConnection(mybounds->GetOutputPort());
	mycubeboundsActor->SetMapper(myboundsMapper);
	mycubeboundsActor->SetScale(sscale);
	mycubeboundsActor->GetProperty()->SetColor(0, 0, 0);
	mycubeboundsActor->GetBounds();
	myrenderer->AddActor(mycubeboundsActor);
	
	/*Cutter Plane*/
	mycutplane->SetOrigin(0, 0, 0);
	mycutplane->SetNormal(1.0, 0.0, 0.0);
	
	mycut1->SetInputConnection(mycontour->GetOutputPort());
	mycut1->SetCutFunction(mycutplane);
	mycut1->GenerateValues(10, -0.05, 0.05);

	mycutterMapper->SetInputConnection(mycut1->GetOutputPort());
	mycutterMapper->SetColorModeToDefault();
	mycutterMapper->SetScalarModeToUsePointData();
	mycutterMapper->ScalarVisibilityOn();

	// Create plane actor
	mycutplaneActor->SetMapper(mycutterMapper);
	mycutplaneActor->GetProperty()->SetLineWidth(2);
	mycutplaneActor->GetProperty()->SetColor(0, 0, 0);
	mycutplaneActor->VisibilityOn();
	mycutplaneActor->SetScale(sscale);
	myrenderer->AddActor(mycutplaneActor);

	/*reset origin*/
	double *num;
	num = mycubeatomsActor->GetCenter();
	mol_origin[0] = *num;
	mol_origin[1] = *++num;
	mol_origin[2] = *++num;
	mycubeatomsActor->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	mycubebondsActor->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	mycontourActor->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	mycubeboundsActor->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	mycutplane->SetOrigin(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	mycutplane->Modified();
	mycutplaneActor->SetPosition(-mol_origin[0], -mol_origin[1], -mol_origin[2]);
	
	myvtkwin->Render();
}
/*****************************************************************************
Set the number of contour lines, start value, end value.
******************************************************************************/
void DisplayMolecule::cube_HBscalefactor(double bfactor, double hbfactor)
{
	mygausscuberead->SetHBScale(hbfactor);
	mygausscuberead->SetBScale(bfactor);
	mygausscuberead->Update();

	myvtkwin->Render();
}
/*****************************************************************************
Set the number of contour lines, start value, end value.
******************************************************************************/
void DisplayMolecule::cube_contourlines(int lines, double value1, double value2)
{
	mycontour->GenerateValues(lines, value1, value2);
	mycontour->Update();
	myvtkwin->Render();
}
/*****************************************************************************
Set the opacity of surfaces
******************************************************************************/
void DisplayMolecule::cube_opacity(double opop)
{
	mycontourActor->GetProperty()->SetOpacity(opop);
	mycontourActor->Modified();
	myvtkwin->Render();
}
/*****************************************************************************
Set the scalar range
******************************************************************************/
void DisplayMolecule::cube_scalarrange(double value1, double value2)
{
	mycontourMapper->SetScalarRange(value1, value2);
	mycontourMapper->Modified();
	myvtkwin->Render();
}
/*****************************************************************************
Show/hide cube bounds box
******************************************************************************/
void DisplayMolecule::switch_boxbound(int options)
{
	switch (options)
	{
	case 1:
		myrenderer->AddActor(mycubeboundsActor);
		break;
	default:
		myrenderer->AddActor(mycubeboundsActor);
		myrenderer->RemoveActor(mycubeboundsActor);
		break;
	}
	myvtkwin->Render();
}
/*****************************************************************************
change the representation
******************************************************************************/
void DisplayMolecule::change_representation(int options)
{
	switch (options)
	{
	case 1:
		mycontourActor->GetProperty()->SetRepresentationToWireframe();
		break;
	default:
		mycontourActor->GetProperty()->SetRepresentationToSurface();
		break;
	}
	myvtkwin->Render();
}
/*****************************************************************************
Show/hide cube cut plane.
******************************************************************************/
void DisplayMolecule::switch_cutplane(int options)
{
	switch (options)
	{
	case 1:
		myrenderer->AddActor(mycutplaneActor);
		break;
	default:
		myrenderer->AddActor(mycutplaneActor);
		myrenderer->RemoveActor(mycutplaneActor);
		break;
	}
	myvtkwin->Render();
}
/*****************************************************************************
Set the cutter plane
******************************************************************************/
void DisplayMolecule::cube_cutplane_ov(double ox, double oy, 
	double oz, double vx, double vy, double vz)
{
	mycutplane->SetOrigin(ox, oy, oz);
	mycutplane->SetNormal(vx, vy, vz);
	mycutplane->Modified();
	mycut1->SetCutFunction(mycutplane);
	mycut1->Update();

	myvtkwin->Render();
}

#endif