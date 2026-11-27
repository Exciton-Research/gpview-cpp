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
