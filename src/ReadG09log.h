/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _ReadG09log_h_
#define _ReadG09log_h_

#include "header.h"
using namespace std;
/*****************************************************************************
Relate with the log file. (G09)
******************************************************************************/
class readg09log {
private:
	int natoms; // number of atoms.
	int nbasis; // number of basis functions.
public:
/*Must assign values*/
	string g09logpathfile; // the full path of g09 log file.
	int g09_set(); // setup
/*functions*/
	int g09_0001(); // return the number of atoms.
	int getNumberofAtoms();
	int g09_0002(); // count the number of excited states.
	int getNumberofExcitedStates();
	void g09_0003(vector<int> &atn, vector<double> &fxx, vector<double> &fyy, vector<double> &fzz); // read the force.
	void getForce(vector<int> &atn, vector<double> &fxx, vector<double> &fyy, vector<double> &fzz);
	void g09_0004(int option, vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz); // read the geometry from log file.
	void getCoordinates(int option, vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz);
	void getExcitationEnergy(vector<int>& statelabel, vector<double> & enen, vector<double> & ftotal); // read the excitation energy (unit ev).
	int getNumofBasisFunctions(); // return the number of basis functions.
	void getMullikenAtomicCharge(vector<double>& mcharge); // MullikenAtomicCharge
	double getGroundStateEnergy(); // read the ground state energy. ( the unit is in a.u. )
	void getSCFEnergy(vector<double>&);
	void get635Parameters(vector<int>& para); // get parameters for reading 635R.
	void getOverlapMatrix(vector<int>&, vector<int>&, vector<string>&); // read the overlap matrix
#ifdef GPVIEW_WITH_DYNAMICS
	void getNormalModes(int linear, vector<double>& freq, vector<double>& red_mass, gsl_matrix* mt_x, gsl_matrix* mt_y, gsl_matrix* mt_z); // read the normal modes.
#endif
};

#endif
