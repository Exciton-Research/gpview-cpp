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
#ifndef _anaCIcoe_h_
#define _anaCIcoe_h_
#include "header.h"

using namespace std;
/******************************************************************************
This class is to analyze the CI coefficient from the 635R Gaussian 09.
Based on the analysis, we will build the slater determinant that used for the
CI overlap.
by Tian
******************************************************************************/
class anaCIcoe
{
private:
	string pxpypathfile; // X+Y
	string pxnypathfile; // X-Y
	string Xnewpathfile; // write the new coefficients for X
	string Xoldpathfile; // read the old coefficients for X
	string Xactnewpathfile; // write the new coefficients for X in active space.
	string Xactoldpathfile; // write the old coefficients for X in active space.
public:
	// must assign value
	string path; // the path of the file.
	string abcho; // alpha or beta spin.
	int state; // the state interested.
	int nfc, nfv; // the number of forzen core and virtual orbitals.
	int noa, nob, nva, nvb;
	// the number of occ and virt orbitals with alpha and beta spin.
	double negstd; // the threshhold to neglect the CI coefficients.
	void anacicoe_set();
	// functions
	void anacicoe_0001(vector<double> &orben, double enen, string casidacho, string xpycho);
	// get the coefficients eigenvector X.
	void anacicoe_0002(vector<int> &orbocc, vector<int> &orbvirt);
	// determine the active orbitals.
	void anacicoe_0003(int orbmax, int orbmin);
	// output the coefficients in active space.
};
#endif

#endif
