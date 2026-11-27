/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "ChartPlot.h"
#include "ReadG09log.h"

using namespace std;
using namespace arma;
/*****************************************************************************
constructor
*****************************************************************************/
chartplot::chartplot(vtkContextView* mywin)
{
	myview = mywin;

	myview->GetRenderWindow()->SetWindowName("GPView Plots");
	myview->GetRenderWindow()->SetSize(400, 300);

	myview->GetScene()->ClearItems();
	chart = vtkChartXY::New();
	myview->GetScene()->AddItem(chart);
	chart->SetShowLegend(true);
}
/*****************************************************************************
destructor
*****************************************************************************/
chartplot::~chartplot()
{
	//myview->Delete();
}
/******************************************************************************
Write the vtkview to .png
******************************************************************************/
void chartplot::gpv_cp_save_png(string filename)
{
	vtkWindowToImageFilter* mywintoimg = vtkWindowToImageFilter::New();
	vtkPNGWriter* mypngwrite = vtkPNGWriter::New();

	//myview->GetRenderWindow()->SetSize(800, 600);
	//myview->Render();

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

	//myview->GetRenderWindow()->SetSize(400, 300);
	myview->Render();
}
/******************************************************************************
Show legend
******************************************************************************/
void chartplot::showlegend(int option)
{
	chart->SetShowLegend(true);
	if (option == 0)
	{
		chart->SetShowLegend(false);
	}
	myview->GetRenderWindow()->Render();
}
/*****************************************************************************
read file and plot pes
*****************************************************************************/
void chartplot::plotpes(string filename, int nmolecules, int nstates, bool winpos, double dt)
{
	myview->GetRenderWindow()->SetWindowName("PES");

	ifstream in_data;
	ofstream out_data;

	string getsome;
	float getnum;
	// Line Plot
	vtkFloatArray* arrX = vtkFloatArray::New();
	arrX->SetName("Time (fs)");
	pestable->AddColumn(arrX);
	for (int i = 0; i <= nstates; i++)
	{
		vtkFloatArray* arrY = vtkFloatArray::New();
		arrY->SetName(inttostring(i).c_str());
		pestable->AddColumn(arrY);
	}
	pestable->SetNumberOfRows(nmolecules);

	vtkFloatArray* arrX1 = vtkFloatArray::New();
	arrX1->SetName("Time (fs)");
	tablepes->AddColumn(arrX1);
	vtkFloatArray* arrY1 = vtkFloatArray::New();
	arrY1->SetName("active");
	tablepes->AddColumn(arrY1);
	tablepes->SetNumberOfRows(nmolecules);

	in_data.open(filename.c_str());
	for (int i = 0; i <= nmolecules - 1; i++)
	{
		pestable->SetValue(i, 0, (double)(i)*dt);
		tablepes->SetValue(i, 0, (double)(i)*dt);
		in_data >> getsome;
		for (int j = 1; j <= nstates + 1; j++)
		{
			in_data >> getnum;
			pestable->SetValue(i, j, getnum);
		}
		in_data >> getnum;
		pestabledy->SetValue(i, 1, getnum);
		tablepes->SetValue(i, 1, getnum);
		in_data >> getsome >> getsome;
	}
	in_data.close();
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *lines;
	for (int i = 1; i <= nstates+1; i++)
	{
		lines = chart->AddPlot(vtkChart::LINE);
		lines->SetInputData(pestable, 0, i);
		lines->SetColor(255 * (i % (nstates + 1)) / 3, 255 * (i % (nstates + 1) - 1) / 3, 255 * (i % (nstates + 1) - 2) / 3, 255);
		lines->SetWidth(0.3);
	}
	// scatter plot
	pestabledy->ReleaseData();
	vtkFloatArray* arrXdy = vtkFloatArray::New();
	arrXdy->SetName("Time (fs)");
	pestabledy->AddColumn(arrXdy);
	vtkFloatArray* arrYdy = vtkFloatArray::New();
	arrYdy->SetName("active");
	pestabledy->AddColumn(arrYdy);
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *points;
	chart->ReleaseGraphicsResources();
	points->ReleaseGraphicsResources();
	points = chart->AddPlot(vtkChart::POINTS);
	points->SetInputData(pestabledy, 0, 1);
	points->SetColor(0, 0, 255, 255);
	points->SetWidth(0.01);
	points->SetOpacity(0.5);
	vtkPlotPoints::SafeDownCast(points)->SetMarkerStyle(vtkPlotPoints::PLUS);
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Time (fs)");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("Energy (a.u)");
	//Finally render the scene
	if (winpos)
	{
		//myview->GetRenderWindow()->SetPosition(1050, 120);
	}
	myview->GetRenderWindow()->SetMultiSamples(0);
	myview->GetInteractor()->Initialize();

	arrX->Delete();
	lines->Delete();
}
/*****************************************************************************
read file and plot pesdy
*****************************************************************************/
void chartplot::plotpesdy(int sel_molecule, int nstates, double dt)
{
	for (int i = 0; i <= pestable->GetNumberOfRows() - 1; i++)
	{
		pestable->SetValue(i, 0, (double)(i)*dt);
	}
	pestable->Modified();

	pestabledy->SetNumberOfRows(sel_molecule + 1);
	for (int i = 0; i <= sel_molecule; i++)
	{
		pestabledy->SetValue(i, 0, (double)(i)*dt);
		pestabledy->SetValue(i, 1, tablepes->GetValue(i, 1));
	}
	pestabledy->Modified();
	//Finally render the scene
	chart->RecalculateBounds();
	myview->GetRenderWindow()->Render();
}
/*****************************************************************************
read file and plot popu
*****************************************************************************/
void chartplot::plotpopu(string filename, int nmolecules, int nstates, bool winpos, double dt)
{
	myview->GetRenderWindow()->SetWindowName("Populations");

	ifstream in_data;
	ofstream out_data;

	string getsome;
	float getnum;
	// Line Plot
	vtkFloatArray* arrX = vtkFloatArray::New();
	arrX->SetName("Time (fs)");
	poputable->AddColumn(arrX);

	for (int i = 0; i <= nstates; i++)
	{
		vtkFloatArray* arrY = vtkFloatArray::New();
		arrY->SetName(inttostring(i).c_str());
		poputable->AddColumn(arrY);
	}

	poputable->SetNumberOfRows(nmolecules - 1);
	in_data.open(filename.c_str());
	for (int i = 0; i <= nmolecules - 2; i++)
	{
		poputable->SetValue(i, 0, (double)(i+1)*dt);
		in_data >> getsome;
		for (int j = 1; j <= nstates + 1; j++)
		{
			in_data >> getnum;
			poputable->SetValue(i, j, getnum);
		}
	}
	in_data.close();
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *lines;
	for (int i = 1; i <= nstates + 1; i++)
	{
		lines = chart->AddPlot(vtkChart::LINE);
		lines->SetInputData(poputable, 0, i);
		lines->SetColor(255 * (i % (nstates + 1)) / 3, 255 * (i % (nstates + 1) - 1) / 3, 255 * (i % (nstates + 1) - 2) / 3, 255);
		lines->SetWidth(0.3);
	}
	// Scatter Plot
	poputabledy->ReleaseData();
	vtkFloatArray* arrXdy = vtkFloatArray::New();
	arrXdy->SetName("time (fs)");
	poputabledy->AddColumn(arrXdy);
	for (int i = 0; i <= nstates; i++)
	{
		vtkFloatArray* arrYdy = vtkFloatArray::New();
		arrYdy->SetName(inttostring(i).c_str());
		poputabledy->AddColumn(arrYdy);
	}
	vtkPlot *popupoints;
	for (int i = 1; i <= nstates + 1; i++)
	{
		popupoints = chart->AddPlot(vtkChart::POINTS);
		popupoints->SetInputData(poputabledy, 0, i);
		popupoints->SetColor(255 * (i % (nstates + 1)) / 3, 255 * (i % (nstates + 1) - 1) / 3, 255 * (i % (nstates + 1) - 2) / 3, 255);
		popupoints->SetWidth(0.01);
		popupoints->SetOpacity(0.5);
		vtkPlotPoints::SafeDownCast(popupoints)->SetMarkerStyle(vtkPlotPoints::PLUS);
	}
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Time (fs)");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("Populations");
	chart->GetAxis(vtkAxis::LEFT)->SetRange(-0.05, 1.05);
	//Finally render the scene
	if (winpos)
	{
		//myview->GetRenderWindow()->SetPosition(1050, 170);
	}
	myview->GetRenderWindow()->SetMultiSamples(0);
	myview->GetInteractor()->Initialize();
}
/*****************************************************************************
read file and plot popu
*****************************************************************************/
void chartplot::plotpopudy(int sel_molecule, int nstates, double dt)
{
	for (int i = 0; i <= poputable->GetNumberOfRows() - 1; i++)
	{
		poputable->SetValue(i, 0, (double)(i)*dt);
	}
	poputable->Modified();

	for (int i = 0; i <= poputabledy->GetNumberOfRows() - 1; i++)
	{
		poputabledy->RemoveRow(i);
	}
	poputabledy->SetNumberOfRows(sel_molecule);
	for (int i = 0; i <= sel_molecule - 1; i++)
	{
		poputabledy->SetValue(i, 0, (double)(i+1)*dt);
		for (int j = 1; j <= nstates + 1; j++)
		{
			poputabledy->SetValue(i, j, poputable->GetValue(i, j));
		}
	}
	poputabledy->Modified();

	chart->RecalculateBounds();
	myview->GetRenderWindow()->Render();
}
/*****************************************************************************
read file and plot nact
*****************************************************************************/
void chartplot::plotnact(string filename, int nmolecules, int nstates, bool winpos, double dt)
{
	myview->GetRenderWindow()->SetWindowName("NACT");

	ifstream in_data;
	ofstream out_data;

	string getsome;
	float getnum;
	// Line Plot
	vtkFloatArray* arrX = vtkFloatArray::New();
	arrX->SetName("Time (fs)");
	nacttable->AddColumn(arrX);

	vtkFloatArray* arrY = vtkFloatArray::New();
	arrY->SetName("NACT");
	nacttable->AddColumn(arrY);

	vtkFloatArray* arrX1 = vtkFloatArray::New();
	arrX1->SetName("Time (fs)");
	tablenact->AddColumn(arrX1);

	for (int i = 1; i <= (nstates + 1)*(nstates + 1); i++)
	{
		vtkFloatArray* arrY1 = vtkFloatArray::New();
		arrY1->SetName(inttostring(i).c_str());
		tablenact->AddColumn(arrY1);
	}
	
	nacttable->SetNumberOfRows(nmolecules - 1);
	tablenact->SetNumberOfRows(nmolecules - 1);
	in_data.open(filename.c_str());
	for (int i = 0; i <= nmolecules - 2; i++)
	{
		vector<double> num1;
		nacttable->SetValue(i, 0, (double)(i+1)*dt);
		tablenact->SetValue(i, 0, (double)(i+1)*dt);
		in_data >> getsome;
		for (int j = 1; j <= (nstates + 1)*(nstates + 1); j++)
		{
			in_data >> getnum;
			tablenact->SetValue(i, j, getnum);
			num1.push_back(getnum);
		}
		nacttable->SetValue(i, 1, num1.at(0));
		num1.clear();
	}
	in_data.close();
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *lines;
	lines = chart->AddPlot(vtkChart::LINE);
	lines->SetInputData(nacttable, 0, 1);
	lines->SetColor(255 * (1 % 3) / 3, 255 * (1 % 3 - 1) / 3, 255 * (1 % 3 - 2) / 3, 255);
	lines->SetWidth(0.3);
	// Scatter Plot
	nacttabledy->ReleaseData();
	vtkFloatArray* arrXdy = vtkFloatArray::New();
	arrXdy->SetName("Time (fs)");
	nacttabledy->AddColumn(arrXdy);
	vtkFloatArray* arrYdy = vtkFloatArray::New();
	arrYdy->SetName("NACT");
	nacttabledy->AddColumn(arrYdy);
	vtkPlot *nactpoints;
	nactpoints = chart->AddPlot(vtkChart::POINTS);
	nactpoints->SetInputData(nacttabledy, 0, 1);
	nactpoints->SetColor(255 * (1 % 3) / 3, 255 * (1 % 3 - 1) / 3, 255 * (1 % 3 - 2) / 3, 255);
	nactpoints->SetWidth(0.01);
	nactpoints->SetOpacity(0.5);
	vtkPlotPoints::SafeDownCast(nactpoints)->SetMarkerStyle(vtkPlotPoints::PLUS);
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Time (fs)");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("NACT");
	//Finally render the scene
	if (winpos)
	{
		//myview->GetRenderWindow()->SetPosition(1050, 220);
	}
	myview->GetRenderWindow()->SetMultiSamples(0);
	myview->GetInteractor()->Initialize();
}
/*****************************************************************************
read file and plot nact
*****************************************************************************/
void chartplot::plotnactdy(int nmolecules, int sel_molecule, int nstates, int sel, double dt)
{
	for (int i = 0; i <= nmolecules - 2; i++)
	{
		nacttable->SetValue(i, 0, (double)(i+1)*dt);
		nacttable->SetValue(i, 1, tablenact->GetValue(i, sel + 1));
	}
	nacttable->Modified();

	for (int i = 0; i <= nacttabledy->GetNumberOfRows() - 1; i++)
	{
		nacttabledy->RemoveRow(i);
	}
	nacttabledy->SetNumberOfRows(sel_molecule);
	for (int i = 0; i <= sel_molecule - 1; i++)
	{
		nacttabledy->SetValue(i, 0, (double)(i+1)*dt);
		nacttabledy->SetValue(i, 1, tablenact->GetValue(i, sel + 1));
	}
	nacttabledy->Modified();

	chart->RecalculateBounds();
	myview->GetRenderWindow()->Render();
}
/*****************************************************************************
read file and plot nact
*****************************************************************************/
void chartplot::plotprob(string filename, int nmolecules, int nstates, bool winpos, double dt)
{
	myview->GetRenderWindow()->SetWindowName("Hopping Probability");

	ifstream in_data;
	ofstream out_data;

	string getsome;
	float getnum;
	// Line Plot
	vtkFloatArray* arrX = vtkFloatArray::New();
	arrX->SetName("Time (fs)");
	probtable->AddColumn(arrX);

	vtkFloatArray* arrY = vtkFloatArray::New();
	arrY->SetName("Probability");
	probtable->AddColumn(arrY);

	vtkFloatArray* arrX1 = vtkFloatArray::New();
	arrX1->SetName("Time (fs)");
	tableprob->AddColumn(arrX1);

	for (int i = 1; i <= nstates + 1; i++)
	{
		vtkFloatArray* arrY1 = vtkFloatArray::New();
		arrY1->SetName(inttostring(i).c_str());
		tableprob->AddColumn(arrY1);
	}
	
	probtable->SetNumberOfRows(nmolecules - 1);
	tableprob->SetNumberOfRows(nmolecules - 1);
	in_data.open(filename.c_str());
	for (int i = 0; i <= nmolecules - 2; i++)
	{
		vector<double> num1;
		probtable->SetValue(i, 0, (double)(i+1)*dt);
		tableprob->SetValue(i, 0, (double)(i+1)*dt);
		in_data >> getsome;
		for (int j = 1; j <= (nstates + 1); j++)
		{
			in_data >> getnum;
			tableprob->SetValue(i, j, getnum);
			num1.push_back(getnum);
		}
		in_data >> getsome >> getsome;
		probtable->SetValue(i, 1, num1.at(0));
		num1.clear();
	}
	in_data.close();
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *lines;
	lines = chart->AddPlot(vtkChart::LINE);
	lines->SetInputData(probtable, 0, 1);
	lines->SetColor(255 * (1 % 3) / 3, 255 * (1 % 3 - 1) / 3, 255 * (1 % 3 - 2) / 3, 255);
	lines->SetWidth(0.3);
	// Scatter Plot
	probtabledy->ReleaseData();
	vtkFloatArray* arrXdy = vtkFloatArray::New();
	arrXdy->SetName("Time (fs)");
	probtabledy->AddColumn(arrXdy);
	vtkFloatArray* arrYdy = vtkFloatArray::New();
	arrYdy->SetName("Probability");
	probtabledy->AddColumn(arrYdy);
	vtkPlot *nactpoints;
	nactpoints = chart->AddPlot(vtkChart::POINTS);
	nactpoints->SetInputData(probtabledy, 0, 1);
	nactpoints->SetColor(255 * (1 % 3) / 3, 255 * (1 % 3 - 1) / 3, 255 * (1 % 3 - 2) / 3, 255);
	nactpoints->SetWidth(0.01);
	nactpoints->SetOpacity(0.5);
	vtkPlotPoints::SafeDownCast(nactpoints)->SetMarkerStyle(vtkPlotPoints::PLUS);
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Time (fs)");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("Hopping Probability");
	//Finally render the scene
	if (winpos)
	{
		//myview->GetRenderWindow()->SetPosition(1050, 270);
	}
	myview->GetRenderWindow()->SetMultiSamples(0);
	myview->GetInteractor()->Initialize();
}
/*****************************************************************************
read file and plot nact
*****************************************************************************/
void chartplot::plotprobdy(int nmolecules, int sel_molecule, int nstates, int sel, double dt)
{
	for (int i = 0; i <= nmolecules - 2; i++)
	{
		probtable->SetValue(i, 0, (double)(i+1)*dt);
		probtable->SetValue(i, 1, tableprob->GetValue(i, sel + 1));
	}
	probtable->Modified();

	for (int i = 0; i <= probtabledy->GetNumberOfRows() - 1; i++)
	{
		probtabledy->RemoveRow(i);
	}
	probtabledy->SetNumberOfRows(sel_molecule);
	for (int i = 0; i <= sel_molecule - 1; i++)
	{
		probtabledy->SetValue(i, 0, (double)(i+1)*dt);
		probtabledy->SetValue(i, 1, tableprob->GetValue(i, sel + 1));
	}
	probtabledy->Modified();

	chart->RecalculateBounds();
	myview->GetRenderWindow()->Render();
}
/*****************************************************************************
read file and plot nact
*****************************************************************************/
void chartplot::plotlbond(vector<double> &lbond, int nmolecules, int nstates, bool winpos, double dt)
{
	myview->GetRenderWindow()->SetWindowName("Bond Length");

	// Line Plot
	vtkFloatArray* arrX = vtkFloatArray::New();
	arrX->SetName("Time (fs)");
	lbondtable->AddColumn(arrX);

	vtkFloatArray* arrY = vtkFloatArray::New();
	arrY->SetName("Bond Length");
	lbondtable->AddColumn(arrY);

	lbondtable->SetNumberOfRows(nmolecules);
	for (int i = 0; i <= nmolecules - 1; i++)
	{
		lbondtable->SetValue(i, 0, (double)(i)*dt);
		lbondtable->SetValue(i, 1, lbond.at(i));
	}
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *lines;
	lines = chart->AddPlot(vtkChart::LINE);
	lines->SetInputData(lbondtable, 0, 1);
	lines->SetColor(255 * (1 % 3) / 3, 255 * (1 % 3 - 1) / 3, 255 * (1 % 3 - 2) / 3, 255);
	lines->SetWidth(0.3);
	// Scatter Plot
	lbondtabledy->ReleaseData();
	vtkFloatArray* arrXdy = vtkFloatArray::New();
	arrXdy->SetName("Time (fs)");
	lbondtabledy->AddColumn(arrXdy);
	vtkFloatArray* arrYdy = vtkFloatArray::New();
	arrYdy->SetName("Bond Length");
	lbondtabledy->AddColumn(arrYdy);
	vtkPlot *nactpoints;
	nactpoints = chart->AddPlot(vtkChart::POINTS);
	nactpoints->SetInputData(lbondtabledy, 0, 1);
	nactpoints->SetColor(255 * (1 % 3) / 3, 255 * (1 % 3 - 1) / 3, 255 * (1 % 3 - 2) / 3, 255);
	nactpoints->SetWidth(0.01);
	nactpoints->SetOpacity(0.5);
	vtkPlotPoints::SafeDownCast(nactpoints)->SetMarkerStyle(vtkPlotPoints::PLUS);
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Time (fs)");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("Bond Length");
	//Finally render the scene
	if (winpos)
	{
		//myview->GetRenderWindow()->SetPosition(1050, 320);
	}
	myview->GetRenderWindow()->SetMultiSamples(0);
	myview->GetInteractor()->Initialize();
}
/*****************************************************************************
read file and plot nact
*****************************************************************************/
void chartplot::plotlbonddy(vector<double> &lbond, int nmolecules, int sel_molecule, double dt)
{
	for (int i = 0; i <= nmolecules - 1; i++)
	{
		lbondtable->SetValue(i, 0, (double)(i)*dt);
		lbondtable->SetValue(i, 1, lbond.at(i));
	}
	lbondtable->Modified();

	for (int i = 0; i <= lbondtabledy->GetNumberOfRows() - 1; i++)
	{
		lbondtabledy->RemoveRow(i);
	}
	lbondtabledy->SetNumberOfRows(sel_molecule+1);
	for (int i = 0; i <= sel_molecule; i++)
	{
		lbondtabledy->SetValue(i, 0, (double)(i)*dt);
		lbondtabledy->SetValue(i, 1, lbond.at(i));
	}
	lbondtabledy->Modified();

	chart->RecalculateBounds();
	myview->GetRenderWindow()->Render();
}
/*****************************************************************************
read file and plot popu
*****************************************************************************/
void chartplot::plotavgpopu(string filename, double dt)
{
	myview->GetRenderWindow()->SetWindowName("Average Populations");
	// Line Plot
	mat data;
	data.load(filename.c_str(), raw_ascii);

	vtkFloatArray* arrX = vtkFloatArray::New();
	arrX->SetName("Time (fs)");
	avgpoputable->AddColumn(arrX);
	for (int i = 0; i <= data.n_cols - 3; i++)
	{
		vtkFloatArray* arrY = vtkFloatArray::New();
		arrY->SetName(inttostring(i).c_str());
		avgpoputable->AddColumn(arrY);
	}
	avgpoputable->SetNumberOfRows(data.n_rows);
	for (int i = 0; i <= data.n_rows - 1; i++)
	{
		avgpoputable->SetValue(i, 0, (double)(i + 1)*dt);
		for (int j = 1; j <= data.n_cols - 2; j++)
		{
			avgpoputable->SetValue(i, j, data(i,j));
		}
	}
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *lines;
	for (int i = 1; i <= data.n_cols - 2; i++)
	{
		lines = chart->AddPlot(vtkChart::LINE);
		lines->SetInputData(avgpoputable, 0, i);
		lines->SetColor(255 * (i % (data.n_cols - 2)) / 3, 255 * (i % (data.n_cols - 2) - 1) / 3, 255 * (i % (data.n_cols - 2) - 2) / 3, 255);
		lines->SetWidth(0.3);
	}
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Time (fs)");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("Populations");
	chart->GetAxis(vtkAxis::LEFT)->SetRange(-0.05, 1.05);
	//Finally render the scene
	//myview->GetRenderWindow()->SetPosition(400, 90);
	myview->GetRenderWindow()->SetMultiSamples(0);
	myview->GetInteractor()->Initialize();
}
/*****************************************************************************
read file and plot popu
*****************************************************************************/
void chartplot::replotavgpopu(string filename, double dt)
{
	for (int i = 0; i <= avgpoputable->GetNumberOfRows() - 1; i++)
	{
		avgpoputable->RemoveRow(i);
	}

	mat data;
	data.load(filename.c_str(), raw_ascii);

	avgpoputable->SetNumberOfRows(data.n_rows);
	for (int i = 0; i <= data.n_rows - 1; i++)
	{
		avgpoputable->SetValue(i, 0, (double)(i + 1)*dt);
		for (int j = 1; j <= data.n_cols - 2; j++)
		{
			avgpoputable->SetValue(i, j, data(i, j));
		}
	}
	avgpoputable->Modified();

	chart->RecalculateBounds();
	myview->GetRenderWindow()->Render();
}
/*****************************************************************************
read file and plot Density of States
*****************************************************************************/
void chartplot::plotdos(string filename)
{
	myview->GetRenderWindow()->SetWindowName("Density of States");

	ifstream in_data;
	ofstream out_data;
	// Line Plot
	vtkFloatArray* arrX = vtkFloatArray::New();
	arrX->SetName("Energy");
	dostable->AddColumn(arrX);

	vtkFloatArray* arrY = vtkFloatArray::New();
	arrY->SetName("DOS");
	dostable->AddColumn(arrY);

	vector<double> enen, osos, tmpnum;
	float getsome1, lownum, highnum, diffnum;
	float sigma, calx, caly, normnum;
	int tnpt;
	int usegassuaian = 1;

	if (fl_filename_match(filename.c_str(), "*.log"))
	{
		readg09log tmpreadlog;
		vector<int> lblb;

		tmpreadlog.g09logpathfile = filename;
		tmpreadlog.getExcitationEnergy(lblb, enen, osos);
		lblb.clear();
	}
	else
	{
		in_data.open(filename.c_str());
		do
		{
			in_data >> getsome1;
			if (!in_data.good()) break;
			enen.push_back(getsome1);
		} while (in_data.good());
		in_data.close();
	}
	cout << "The number of energy = " << enen.size() << endl;
	if (enen.size() == 0)
	{
		Fl::error("No energy found!");
		return;
	}
	lownum = findminelementd(enen);
	highnum = findmaxelementd(enen);
	diffnum = highnum - lownum;
	lownum -= diffnum*0.01 + 0.1;
	highnum += diffnum*0.01 + 0.1;

	tnpt = 1000;
	sigma = 0.01;
	dostable->SetNumberOfRows(tnpt);
	tmpnum.clear();

	normnum = 1.0;
	for (int i = 0; i <= tnpt - 1; i++)
	{
		calx = lownum + (highnum-lownum)*inttodouble(i)/inttodouble(tnpt);
		caly = 0.0;
		for (int j = 0; j <= enen.size() - 1; j++)
		{
			caly += exp(-(calx - enen.at(j))*(calx - enen.at(j)) / 2.0 / sigma / sigma);
		}
		dostable->SetValue(i, 0, calx);
		dostable->SetValue(i, 1, caly / normnum);
	}
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *lines;
	lines = chart->AddPlot(vtkChart::LINE);
	lines->SetInputData(dostable, 0, 1);
	lines->SetColor(255, 0, 0, 255);
	lines->SetWidth(1.0);
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Energy");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("Density of States");
	//Finally render the scene
	//myview->GetRenderWindow()->SetPosition(650, 120);
	myview->GetRenderWindow()->SetMultiSamples(0);
	myview->GetInteractor()->Initialize();
	enen.clear();
	osos.clear();
}
/*****************************************************************************
re-plot the DOS
*****************************************************************************/
void chartplot::replotdos(string filename, double sigma, int lzopt, int normcho)
{
	ifstream in_data;
	ofstream out_data;
	vector<double> enen, osos, tmpnum;
	float getsome1, lownum, highnum, diffnum;
	float calx, caly, normnum;
	int tnpt;
	int usegassuaian = 1;

	if (fl_filename_match(filename.c_str(), "*.log"))
	{
		readg09log tmpreadlog;
		vector<int> lblb;

		tmpreadlog.g09logpathfile = filename;
		tmpreadlog.getExcitationEnergy(lblb, enen, osos);
		lblb.clear();
	}
	else
	{
		in_data.open(filename.c_str());
		do
		{
			in_data >> getsome1;
			if (!in_data.good()) break;
			enen.push_back(getsome1);
		} while (in_data.good());
		//cout << "The number of energy = " << enen.size() << endl;
		in_data.close();
	}
	
	lownum = findminelementd(enen);
	highnum = findmaxelementd(enen);
	diffnum = highnum - lownum;
	lownum -= diffnum*sigma + 0.1;
	highnum += diffnum*sigma + 0.1;

	if (sigma <= 0.0000000001)
	{
		sigma = 0.01;
	}
	if (lzopt == 1)
	{
		cout << "Lorentzian, ";
	}
	else
	{
		cout << "Gaussian, ";
	}
	cout << "Sigma = " << sigma << endl;
	tnpt = 1000;
	tmpnum.clear();
	for (int i = 0; i <= tnpt - 1; i++)
	{
		calx = lownum + (highnum - lownum)*inttodouble(i) / inttodouble(tnpt);
		caly = 0.0;
		for (int j = 0; j <= enen.size() - 1; j++)
		{
			if (lzopt == 1)
			{
				caly += 1.0*sigma*sigma / ((calx - enen.at(j))*(calx - enen.at(j)) + sigma*sigma);
			}
			else
			{
				caly += exp(-(calx - enen.at(j))*(calx - enen.at(j)) / 2.0 / sigma / sigma);
			}
		}
		tmpnum.push_back(caly);
	}
	if (normcho)
	{
		normnum = findmaxelementd(tmpnum);
	}
	else
	{
		normnum = 1.0;
	}
	
	for (int i = 0; i <= tnpt - 1; i++)
	{
		calx = lownum + (highnum - lownum)*inttodouble(i) / inttodouble(tnpt);
		caly = 0.0;
		for (int j = 0; j <= enen.size() - 1; j++)
		{
			if (lzopt == 1)
			{
				caly += 1.0*sigma*sigma / ((calx - enen.at(j))*(calx - enen.at(j)) + sigma*sigma);
			}
			else
			{
				caly += exp(-(calx - enen.at(j))*(calx - enen.at(j)) / 2.0 / sigma / sigma);
			}
		}
		dostable->SetValue(i, 0, calx);
		dostable->SetValue(i, 1, caly / normnum);
	}
	dostable->Modified();

	chart->RecalculateBounds();
	myview->GetRenderWindow()->Render();
	enen.clear();
	osos.clear();
}
/*****************************************************************************
read file and plot Spectrum
*****************************************************************************/
void chartplot::plotspectrum(string filename)
{
	myview->GetRenderWindow()->SetWindowName("Spectrum");

	ifstream in_data;
	ofstream out_data;
	// Line Plot
	vtkFloatArray* arrX = vtkFloatArray::New();
	arrX->SetName("Energy");
	specttable->AddColumn(arrX);

	vtkFloatArray* arrY = vtkFloatArray::New();
	arrY->SetName("Spectrum");
	specttable->AddColumn(arrY);

	vtkFloatArray* arrX1 = vtkFloatArray::New();
	arrX1->SetName("Energy");
	tablespect->AddColumn(arrX1);

	vtkFloatArray* arrY1 = vtkFloatArray::New();
	arrY1->SetName("Spectrum");
	tablespect->AddColumn(arrY1);

	vector<double> enen, osos, tmpnum;
	float getsome1, getsome2, lownum, highnum, diffnum;
	float sigma, calx, caly, normnum;
	int tnpt;
	int usegassuaian = 1;

	if (fl_filename_match(filename.c_str(), "*.log"))
	{
		readg09log tmpreadlog;
		vector<int> lblb;

		tmpreadlog.g09logpathfile = filename;
		tmpreadlog.getExcitationEnergy(lblb, enen, osos);
		lblb.clear();
	}
	else
	{
		in_data.open(filename.c_str());
		do
		{
			in_data >> getsome1 >> getsome2;
			if (!in_data.good()) break;
			enen.push_back(getsome1);
			osos.push_back(getsome2);
		} while (in_data.good());
		in_data.close();
	}
	cout << "The number of energy = " << enen.size() << endl;
	if (enen.size() == 0)
	{
		Fl::error("No energy found!");
		return;
	}
	lownum = findminelementd(enen);
	highnum = findmaxelementd(enen);
	diffnum = highnum - lownum;
	lownum -= diffnum*0.01 + 0.1;
	highnum += diffnum*0.01 + 0.1;

	tnpt = 1000;
	sigma = 0.01;
	specttable->SetNumberOfRows(tnpt);
	normnum = 1.0;
	for (int i = 0; i <= tnpt - 1; i++)
	{
		calx = lownum + (highnum - lownum)*inttodouble(i) / inttodouble(tnpt);
		caly = 0.0;
		for (int j = 0; j <= enen.size() - 1; j++)
		{
			caly += osos.at(j)*exp(-(calx - enen.at(j))*(calx - enen.at(j)) / 2.0 / sigma / sigma);
		}
		specttable->SetValue(i, 0, calx);
		specttable->SetValue(i, 1, caly/normnum);
	}
	tablespect->SetNumberOfRows(enen.size());
	for (int i = 0; i <= enen.size() - 1; i++)
	{
		tablespect->SetValue(i, 0, enen.at(i));
		tablespect->SetValue(i, 1, osos.at(i) / normnum);
	}
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *lines;
	lines = chart->AddPlot(vtkChart::LINE);
	lines->SetInputData(specttable, 0, 1);
	lines->SetColor(255, 0, 0, 255);
	lines->SetWidth(1.0);
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Energy");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("Oscillator Strength");
	//Finally render the scene
	//myview->GetRenderWindow()->SetPosition(1060, 120);
	myview->GetRenderWindow()->SetMultiSamples(0);
	myview->GetInteractor()->Initialize();
	enen.clear();
	osos.clear();
	tmpnum.clear();
}
/*****************************************************************************
replot Spectrum
*****************************************************************************/
void chartplot::replotspectrum(string filename, double sigma, int lzopt, int normcho)
{
	ifstream in_data;
	ofstream out_data;

	vector<double> enen, osos, tmpnum;
	float getsome1, getsome2, lownum, highnum, diffnum;
	float calx, caly, normnum;
	int tnpt;
	int usegassuaian = 1;

	if (fl_filename_match(filename.c_str(), "*.log"))
	{
		readg09log tmpreadlog;
		vector<int> lblb;

		tmpreadlog.g09logpathfile = filename;
		tmpreadlog.getExcitationEnergy(lblb, enen, osos);
		lblb.clear();
	}
	else
	{
		in_data.open(filename.c_str());
		do
		{
			in_data >> getsome1 >> getsome2;
			if (!in_data.good()) break;
			enen.push_back(getsome1);
			osos.push_back(getsome2);
		} while (in_data.good());
		in_data.close();
	}
	
	lownum = findminelementd(enen);
	highnum = findmaxelementd(enen);
	diffnum = highnum - lownum;
	lownum -= diffnum*sigma + 0.1;
	highnum += diffnum*sigma + 0.1;

	if (sigma <= 0.0000000001)
	{
		sigma = 0.01;
	}
	if (lzopt == 1)
	{
		cout << "Lorentzian, ";
	}
	else
	{
		cout << "Gaussian, ";
	}
	cout << "sigma = " << sigma << endl;

	tnpt = 1000;
	specttable->SetNumberOfRows(tnpt);
	// calculate norm
	tmpnum.clear();
	for (int i = 0; i <= tnpt - 1; i++)
	{
		calx = lownum + (highnum - lownum)*inttodouble(i) / inttodouble(tnpt);
		caly = 0.0;
		for (int j = 0; j <= enen.size() - 1; j++)
		{
			if (lzopt == 1)
			{
				caly += osos.at(j)*sigma*sigma / ((calx - enen.at(j))*(calx - enen.at(j)) + sigma*sigma);
			}
			else
			{
				caly += osos.at(j)*exp(-(calx - enen.at(j))*(calx - enen.at(j)) / 2.0 / sigma / sigma);
			}
		}
		tmpnum.push_back(caly);
	}
	if (normcho)
	{
		normnum = findmaxelementd(tmpnum);
	}
	else
	{
		normnum = 1.0;
	}
	for (int i = 0; i <= tnpt - 1; i++)
	{
		calx = lownum + (highnum - lownum)*inttodouble(i) / inttodouble(tnpt);
		caly = 0.0;
		for (int j = 0; j <= enen.size() - 1; j++)
		{
			if (lzopt == 1)
			{
				caly += osos.at(j)*sigma*sigma / ((calx - enen.at(j))*(calx - enen.at(j)) + sigma*sigma);
			}
			else
			{
				caly += osos.at(j)*exp(-(calx - enen.at(j))*(calx - enen.at(j)) / 2.0 / sigma / sigma);
			}
		}
		specttable->SetValue(i, 0, calx);
		specttable->SetValue(i, 1, caly / normnum);
	}
	specttable->Modified();
	if (normcho)
	{
		chart->GetAxis(vtkAxis::LEFT)->SetTitle("Spectrum");
	}
	else
	{
		chart->GetAxis(vtkAxis::LEFT)->SetTitle("Oscillator Strength");
	}
	chart->RecalculateBounds();
	myview->GetRenderWindow()->Render();

	enen.clear();
	osos.clear();
	tmpnum.clear();
}
/*****************************************************************************
plot optimization energy
*****************************************************************************/
void chartplot::plotoptenergy(vector<double> scfen)
{
	myview->GetRenderWindow()->SetWindowName("SCF Energy");

	ifstream in_data;
	ofstream out_data;
	// Line Plot
	vtkFloatArray* arrX = vtkFloatArray::New();
	arrX->SetName("Step");
	tbscfenline->AddColumn(arrX);

	vtkFloatArray* arrY = vtkFloatArray::New();
	arrY->SetName("Energy (a.u)");
	tbscfenline->AddColumn(arrY);

	tbscfenline->SetNumberOfRows(scfen.size());
	for (int i = 0; i <= scfen.size() - 1; i++)
	{
		tbscfenline->SetValue(i, 0, i + 1);
		tbscfenline->SetValue(i, 1, scfen.at(i));
	}
	// Add multiple scatter plots, setting the colors etc
	vtkPlot *lines;
	lines = chart->AddPlot(vtkChart::LINE);
	lines->SetInputData(tbscfenline, 0, 1);
	lines->SetColor(255, 0, 0, 255);
	lines->SetWidth(1.0);
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Step");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("Energy (a.u)");

	vtkPlot *points;
	points = chart->AddPlot(vtkChart::POINTS);
	points->SetInputData(tbscfenline, 0, 1);
	points->SetColor(255, 0, 0, 255);
	points->SetWidth(0.01);
	points->SetOpacity(0.5);
	vtkPlotPoints::SafeDownCast(points)->SetMarkerStyle(vtkPlotPoints::CIRCLE);
	chart->GetAxis(vtkAxis::BOTTOM)->SetTitle("Step");
	chart->GetAxis(vtkAxis::LEFT)->SetTitle("Energy (a.u)");

	myview->GetRenderWindow()->SetMultiSamples(0);
	myview->GetInteractor()->Initialize();
}

#endif