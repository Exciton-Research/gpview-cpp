/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _chartplot_
#define _chartplot_
#include "GenFunc.h"
#include "header.h"
#include "AllGPViewFunc.h"

using namespace std;
/*****************************************************************************
scatter plot
*****************************************************************************/
class chartplot {
public:
	chartplot(vtkContextView* mywin);
	~chartplot();
	void gpv_cp_save_png(string filename);
	void showlegend(int option);
	void plotpes(string, int nmolecules, int nstates, bool, double);
	void plotpesdy(int nmolecules, int nstates, double);
	void plotpopu(string filename, int nmolecules, int nstates, bool, double);
	void plotpopudy(int nmolecules, int nstates, double);
	void plotnact(string filename, int nmolecules, int nstates, bool, double);
	void plotnactdy(int nmolecules, int sel_molecule, int nstates, int sel, double);
	void plotprob(string filename, int nmolecules, int nstates, bool, double);
	void plotprobdy(int nmolecules, int sel_molecule, int nstates, int sel, double);
	void plotlbond(vector<double> &lbond, int nmolecules, int nstates, bool, double);
	void plotlbonddy(vector<double> &lbond, int nmolecules, int sel_molecule, double);
	void plotavgpopu(string filename, double);
	void replotavgpopu(string filename, double);
	void plotdos(string filename);
	void plotspectrum(string filename);
	void replotdos(string filename, double sigma, int lzopt, int normcho);
	void replotspectrum(string filename, double sigma, int lzopt, int normcho);
	void plotoptenergy(vector<double> scfen);
private:
	vtkContextView* myview;
	vtkRenderer* myrender = vtkRenderer::New();
	vtkChartXY* chart;
	// data pes
	vtkTable* tablepes = vtkTable::New();
	vtkTable* pestabledy = vtkTable::New();
	vtkTable* pestable = vtkTable::New();
	// data popu
	vtkTable* tablepopu = vtkTable::New();
	vtkTable* poputabledy = vtkTable::New();
	vtkTable* poputable = vtkTable::New();
	// data nact
	vtkTable* tablenact = vtkTable::New();
	vtkTable* nacttabledy = vtkTable::New();
	vtkTable* nacttable = vtkTable::New();
	// data prob
	vtkTable* tableprob = vtkTable::New();
	vtkTable* probtabledy = vtkTable::New();
	vtkTable* probtable = vtkTable::New();
	// data lbond
	//vtkTable* tablelbond = vtkTable::New();
	vtkTable* lbondtabledy = vtkTable::New();
	vtkTable* lbondtable = vtkTable::New();
	// data avgpopu
	vtkTable* avgpoputable = vtkTable::New();
	// data dos
	//vtkTable* tabledos = vtkTable::New();
	vtkTable* dostable = vtkTable::New();
	// data spect
	vtkTable* tablespect = vtkTable::New();
	vtkTable* specttable = vtkTable::New();
	// data opt energy
	vtkTable* tbscfenline = vtkTable::New();
	vtkTable* tbscfenpoint = vtkTable::New();
};


#endif
#endif