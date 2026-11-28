/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "GenFunc.h"
#include "ContourPlot.h"

using namespace std;
/*****************************************************************************
Constructor
******************************************************************************/
gpv_contour_plot::gpv_contour_plot(vtkContextView* myconview)
{
	myview = myconview;
	myview->GetRenderWindow()->SetWindowName("GPView Contour Plots");
	myview->GetRenderWindow()->SetSize(800, 600);
	//myview->GetRenderWindow()->SetPosition(650, 120);
	myrender->SetBackground(1, 1, 1);
	myview->SetRenderer(myrender);

	myview->Render();
	myview->GetInteractor()->Initialize();	
}
/*****************************************************************************
Destructor
Release All Memory
******************************************************************************/
gpv_contour_plot::~gpv_contour_plot()
{
	myrender->Delete();
	// actors
	myaxes->Delete();
	outline->Delete();
	surfactor->Delete();
	mycontours->Delete();
	colorbar->Delete();
	// mappers
	mycontourMapper->Delete();
	outlineMapper->Delete();
	surfMapper->Delete();
	// others
	mycontlines->Delete();
	outlinefilter->Delete();
	mygeometry->Delete();
	gridfunc->Delete();
}
/*****************************************************************************
Setup the grid function
******************************************************************************/
void gpv_contour_plot::gpv_cp_geometry(vector<double> &zz)
{
	int dim = sqrt(zz.size());

	vtkFloatArray* xcoord = vtkFloatArray::New();
	xcoord->SetNumberOfComponents(1);
	xcoord->SetNumberOfTuples(dim);
	for (int i = 0; i <= dim - 1; i++)
	{
		xcoord->InsertComponent(i, 0, i + 1);
	}
	vtkFloatArray* ycoord = vtkFloatArray::New();
	ycoord->SetNumberOfComponents(1);
	ycoord->SetNumberOfTuples(dim);
	for (int i = 0; i <= dim - 1; i++)
	{
		ycoord->InsertComponent(i, 0, i + 1);
	}

	gridfunc->SetDimensions(dim, dim, 1);
	gridfunc->SetXCoordinates(xcoord);
	gridfunc->SetYCoordinates(ycoord);

	int k = 0;
	vtkFloatArray* colors = vtkFloatArray::New();
	colors->SetNumberOfComponents(1);
	colors->SetNumberOfTuples(dim*dim);
	for (int i = 0; i <= dim - 1; i++)
	{
		for (int j = 0; j <= dim - 1; j++)
		{
			colors->InsertComponent(k, 0, zz.at(k));
			k++;
		}
	}
	gridfunc->GetPointData()->SetScalars(colors);
	// release memory
	colors->Delete();
	xcoord->Delete();
	ycoord->Delete();
}
/*****************************************************************************
Setup the grid function
******************************************************************************/
void gpv_contour_plot::gpv_cp_geometry2(mat zz)
{
	int dimx = zz.n_rows;
	int dimy = zz.n_cols;
	num_rows = dimx;
	num_cols = dimy;

	vtkFloatArray* xcoord = vtkFloatArray::New();
	xcoord->SetNumberOfComponents(1);
	xcoord->SetNumberOfTuples(dimx);
	for (int i = 0; i <= dimx - 1; i++)
	{
		xcoord->InsertComponent(i, 0, i + 1);
	}
	vtkFloatArray* ycoord = vtkFloatArray::New();
	ycoord->SetNumberOfComponents(1);
	ycoord->SetNumberOfTuples(dimy);
	for (int i = 0; i <= dimy - 1; i++)
	{
		ycoord->InsertComponent(i, 0, i + 1);
	}

	gridfunc->SetDimensions(dimx, dimy, 1);
	gridfunc->SetXCoordinates(xcoord);
	gridfunc->SetYCoordinates(ycoord);

	vtkFloatArray* colors = vtkFloatArray::New();
	colors->SetNumberOfComponents(1);
	colors->SetNumberOfTuples(dimx*dimy);
	for (int i = 0; i <= dimx - 1; i++)
	{
		for (int j = 0; j <= dimy - 1; j++)
		{
			colors->InsertComponent(i*dimx + j, 0, zz(i, j));
		}
	}
	gridfunc->GetPointData()->SetScalars(colors);
	// release memory
	colors->Delete();
	xcoord->Delete();
	ycoord->Delete();
}
/*****************************************************************************
Plot the contour lines
Plot the outline of the area
Plot the color map of the matrix
Plot the axes
******************************************************************************/
void gpv_contour_plot::gpv_cp_render(int lines, double label_factor, double font_factor, int cbar_font)
{
	double tmp[2];
	double tempdiff;

	gridfunc->GetScalarRange(tmp);
	mygeometry->SetInputData(gridfunc);
	mygeometry->Modified();
	// contours
	tempdiff = (tmp[1] - tmp[0]) / (10 * lines);
	mycontlines->GenerateValues(lines, tmp[0] + tempdiff, tmp[1] - tempdiff);
	mycontlines->SetInputConnection(mygeometry->GetOutputPort());

	mycontourMapper->SetScalarRange(tmp[0], tmp[1]);
	mycontourMapper->SetInputConnection(mycontlines->GetOutputPort());
	mycontours->SetMapper(mycontourMapper);
	myrender->AddViewProp(mycontours);
	// outline
	outlinefilter->SetInputConnection(mygeometry->GetOutputPort());
	outlineMapper->SetInputConnection(outlinefilter->GetOutputPort());
	outlineMapper->SetScalarRange(tmp[0], tmp[1]);
	outline->SetMapper(outlineMapper);
	outline->GetProperty()->SetColor(0, 0, 0);
	//myrender->AddActor(outline);
	// surface map
	surfMapper->SetInputConnection(mygeometry->GetOutputPort());
	surfMapper->SetScalarRange(tmp[0], tmp[1]);
	surfactor->SetMapper(surfMapper);

	myrender->AddActor(surfactor);
	myrender->RemoveActor(surfactor);
	// color bar
	colorbar->SetLookupTable(mycontourMapper->GetLookupTable());
	//colorbar->SetTitle("Color Bar");
	//colorbar->GetTitleTextProperty()->SetFontSize(12);
	colorbar->GetTitleTextProperty()->SetColor(0, 0, 0);
	colorbar->GetTitleTextProperty()->SetLineOffset(-20);
	colorbar->SetHeight(0.75);
	colorbar->SetPosition(0.82, 0.12);
	colorbar->SetNumberOfLabels(5);
	//colorbar->GetLabelTextProperty()->SetFontFamilyToTimes();
	colorbar->GetLabelTextProperty()->SetColor(0, 0, 0);
	colorbar->GetLabelTextProperty()->SetShadow(0);
	//colorbar->GetLabelTextProperty()->BoldOff();
	colorbar->GetLabelTextProperty()->SetFontSize(cbar_font);
	colorbar->SetBarRatio(0.15);
	colorbar->DrawTickLabelsOn();
	colorbar->Modified();

	myrender->AddActor(colorbar);
	// axes
	myaxes->SetInputConnection(mygeometry->GetOutputPort());
	myaxes->SetCamera(myrender->GetActiveCamera());
	myaxes->SetCornerOffset(0);
	myaxes->SetFlyModeToClosestTriad();
	myaxes->GetAxisLabelTextProperty()->SetColor(0, 0, 0);
	myaxes->GetAxisTitleTextProperty()->SetColor(0, 0, 0);
	myaxes->SetFontFactor(font_factor);
	myaxes->GetXAxisActor2D()->SetLabelFactor(label_factor);
	myaxes->GetXAxisActor2D()->SetAdjustLabels(1);
	myaxes->GetXAxisActor2D()->SetNumberOfMinorTicks(5);
	myaxes->GetYAxisActor2D()->SetLabelFactor(label_factor);
	myaxes->GetYAxisActor2D()->SetAdjustLabels(1);
	myaxes->GetYAxisActor2D()->SetNumberOfMinorTicks(5);
	myaxes->GetProperty()->SetColor(0, 0, 0);
	myaxes->SetXLabel("Electron");
	myaxes->SetYLabel("Hole");
	myaxes->SetXOrigin(1.0);
	myaxes->SetYOrigin(1.0);
	myaxes->ZAxisVisibilityOff();
	
	myrender->AddViewProp(myaxes);

	myrender->ResetCamera();
	myview->Render();
}
/*****************************************************************************
Change the number of lines for contours
******************************************************************************/
void gpv_contour_plot::gpv_cp_change_lines(int lines)
{
	double tmp[2];
	double tempdiff;

	gridfunc->GetScalarRange(tmp);

	tempdiff = (tmp[1] - tmp[0]) / (10.0 * lines);
	mycontlines->GenerateValues(lines, tmp[0] + tempdiff, tmp[1] - tempdiff);
	mycontlines->Update();

	myview->Render();
}
/*****************************************************************************
show/hide colorbar
******************************************************************************/
void gpv_contour_plot::gpv_cp_color_bar(int option)
{
	switch (option)
	{
	case 1:
		myrender->AddActor(colorbar);
		break;
	default:
		myrender->AddActor(colorbar);
		myrender->RemoveActor(colorbar);
		break;
	}
	myview->Render();
}
/*****************************************************************************
show/hide outline
******************************************************************************/
void gpv_contour_plot::gpv_cp_outline(int option)
{
	switch (option)
	{
	case 1:
		myrender->AddActor(outline);
		break;
	default:
		myrender->AddActor(outline);
		myrender->RemoveActor(outline);
		break;
	}
	myview->Render();
}
/*****************************************************************************
show/hide axes
******************************************************************************/
void gpv_contour_plot::gpv_cp_axes(int option)
{
	switch (option)
	{
	case 1:
		myrender->AddActor(myaxes);
		break;
	default:
		myrender->AddActor(myaxes);
		myrender->RemoveActor(myaxes);
		break;
	}
	myview->Render();
}
/*****************************************************************************
Switch: surface map/contours
******************************************************************************/
void gpv_contour_plot::gpv_cp_display_methods(int option)
{
	switch (option)
	{
	case 2:
		myrender->AddActor(surfactor);
		myrender->RemoveActor(outline);
		break;
	default:
		myrender->AddActor(surfactor);
		myrender->RemoveActor(surfactor);
		break;
	}
	myview->Render();
}
/*****************************************************************************
Change background colors
******************************************************************************/
void gpv_contour_plot::gpv_cp_background()
{
	double r = 1.0;
	double g = 1.0;
	double b = 1.0;
	if (fl_color_chooser("Color", r, g, b, -1))
	{
		myrender->SetBackground(r, g, b);
		myview->Render();
		return;
	}
}
/******************************************************************************
Write the vtkview to .png
******************************************************************************/
void gpv_contour_plot::gpv_cp_save_png(string filename)
{
	vtkWindowToImageFilter* mywintoimg = vtkWindowToImageFilter::New();
	vtkPNGWriter* mypngwrite = vtkPNGWriter::New();

	mywintoimg->SetInput(myview->GetRenderWindow());
	mywintoimg->SetScale(1);
	mywintoimg->SetInputBufferTypeToRGBA();
	mywintoimg->ReadFrontBufferOff();
	mywintoimg->Update();

	mypngwrite->SetFileName(filename.c_str());
	mypngwrite->SetInputConnection(mywintoimg->GetOutputPort());
	mypngwrite->Write();

	mywintoimg->Delete();
	mypngwrite->Delete();

	myview->Render();
}
/******************************************************************************
switch xy labels
******************************************************************************/
void gpv_contour_plot::gpv_cp_sitch_xy(int option)
{
	string xlb = myaxes->GetXLabel();
	string ylb = myaxes->GetYLabel();

	myaxes->SetXLabel(ylb.c_str());
	myaxes->SetYLabel(xlb.c_str());
	
	myaxes->Modified();
	myview->Render();
}
/******************************************************************************
change x and y label
******************************************************************************/
void gpv_contour_plot::gpv_cp_label_xy(char* xlabel, char* ylabel, 
	double label_factor, double font_factor)
{
	myaxes->SetXLabel(xlabel);
	myaxes->SetYLabel(ylabel);

	myaxes->SetFontFactor(font_factor);
	myaxes->GetXAxisActor2D()->SetLabelFactor(label_factor);
	myaxes->GetYAxisActor2D()->SetLabelFactor(label_factor);
	
	myaxes->Modified();
	myview->Render();
}
/******************************************************************************
change x and y label
******************************************************************************/
void gpv_contour_plot::gpv_cp_color_bar_format(int cbar_font)
{
	colorbar->GetLabelTextProperty()->SetFontSize(cbar_font);

	colorbar->Modified();
	myview->Render();
}

#endif