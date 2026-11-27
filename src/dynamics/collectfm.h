/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#ifndef _collectfm_h_
#define _collectfm_h_
#include "header.h"
#include "GenFunc.h"

using namespace std;
/******************************************************************************
This part includes a collection of functions regarding on the molecules in MD.
by Tian
******************************************************************************/
class collectfm // collective functions related with molecules in MD.
{

private:

public:
	// must assign value
	int natoms; // the number of atoms.
	void collfm_set();
	// functions
	double collfm_0001(gsl_matrix* rr); // check the linear molecule.
	void collfm_0002(gsl_matrix* rr, vector<double> &rrcm); // move a molecule to center of mass.
	void collfm_0003(gsl_matrix* vv, vector<double> &vvcm); // get rid of center of mass momentum.
	void collfm_0004(gsl_matrix* vv, gsl_matrix * vvrot); // get rid of center of mass angular momentum.
	void collfm_0005(gsl_matrix* vv, vector<double> &mass, double enen); // rescale the velocity.
	double collfm_0006(gsl_matrix* vv, vector<double> &mass); // calculate the total kinetic energy.
	double collfm_0007(vector<double> &vvcm, vector<double> &mass); // calculate enengy of center of mass translational motion.
	double collfm_0008(gsl_matrix* vvrot, vector<double> &mass); // calculate enengy of center of mass rotational motion.
};
#endif
#endif
