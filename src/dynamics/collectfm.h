/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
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
