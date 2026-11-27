/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _contourplot_h_
#define _contourplot_h_

#include "header.h"

using namespace std;
using namespace arma;
/*****************************************************************************
Relate with the contour plot of charge transfer matrix.
See also matplot by Dag Lindbo.
******************************************************************************/
class gpv_contour_plot {
public:
	gpv_contour_plot(vtkContextView*);
	~gpv_contour_plot();
	void gpv_cp_geometry(vector<double> &zz);
	void gpv_cp_geometry2(mat zz);
	void gpv_cp_render(int lines, double label_factor, double font_factor, int cbar_font);
	void gpv_cp_change_lines(int lines);
	void gpv_cp_color_bar(int option);
	void gpv_cp_outline(int option);
	void gpv_cp_axes(int option);
	void gpv_cp_display_methods(int option);
	void gpv_cp_background();
	void gpv_cp_save_png(string filename);
	void gpv_cp_sitch_xy(int option);
	void gpv_cp_label_xy(char* xlabel, char* ylabel, double label_factor, double font_factor);
	void gpv_cp_color_bar_format(int cbar_font);
private:
	vtkContextView* myview;
	vtkRenderer* myrender = vtkRenderer::New();
	// read data
	vtkRectilinearGrid* gridfunc = vtkRectilinearGrid::New();
	vtkRectilinearGridGeometryFilter* mygeometry = vtkRectilinearGridGeometryFilter::New();
	// contour lines
	vtkContourFilter* mycontlines = vtkContourFilter::New();
	vtkPolyDataMapper* mycontourMapper = vtkPolyDataMapper::New();
	vtkActor* mycontours = vtkActor::New();
	// surface map
	vtkPolyDataMapper* surfMapper = vtkPolyDataMapper::New();
	vtkActor* surfactor = vtkActor::New();
	// outline
	vtkOutlineFilter* outlinefilter = vtkOutlineFilter::New();
	vtkPolyDataMapper* outlineMapper = vtkPolyDataMapper::New();
	vtkActor* outline = vtkActor::New();
	// colorbar
	vtkScalarBarActor* colorbar = vtkScalarBarActor::New();
	// axes
	vtkCubeAxesActor2D* myaxes = vtkCubeAxesActor2D::New();
	int num_rows, num_cols;
};

#endif
#endif