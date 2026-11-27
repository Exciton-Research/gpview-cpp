/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#ifndef _moleculecom_h_
#define _moleculecom_h_
#include "header.h"
#include "GenFunc.h"

using namespace std;
/******************************************************************************
This part includes some functions for molecular structures in MD.
Calculate: the center of mass, center of mass momentum, and center of mass rotation.
by Tian
******************************************************************************/
class moleculecom
{

private:

public:
	// must assign value
	vector<double> mass; // the mass.
	int natoms; // the number of atoms.
	void mocom_set();
	// functions
	void mocom_0001(gsl_matrix * vv, gsl_matrix * rr, gsl_matrix * vvrot); // calcule the linear velocity of rotation.
	void mocom_0002(gsl_matrix * vv, vector<double> &vvcm); // calculate the center-of-mass velocity.
	void mocom_0003(gsl_matrix * rr, vector<double> &rrcm); // calculate the center-of-mass position.
};
#endif
#endif
