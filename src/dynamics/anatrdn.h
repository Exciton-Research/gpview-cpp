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
#ifndef _anatrdn_h_
#define _anatrdn_h_
#include "header.h"

using namespace std;
/******************************************************************************
Deal with transition density matrix.
For contour plots.
For charge transfer matrix and other properties.
Note: ground to excited state transition density matrix.
by Tian
******************************************************************************/
class anatrdn
{

private:
	string trdnpathfile; // file of transition density matrix in atomic orbital space.
	string sspathfile; // file of overlap matrix 
	string ctrdnpathfile; // file of transition density matrix in atomic space.
	string diagtrdnpathfile; // file of diagonal elements of transition density matrix.
	string ctctpathfile; // file of charge transfer number for each atom.
public:
	// must assign value
	string path; // the path of the file.
	int state; // the state label.
	int nbasis; // the dim of basis set.
	int natoms; // the number of atoms;
	void setup();
	// functions
	void matrix2contourplot(vector<int> &atbasis, int cho); // get the transition density matrix used for
	// contour plots.
	void matrixDiag(vector<double> &diagtrdn); // the diagonal elements of transition density matrix.
	void chargetransfermatrix(vector<int> &atbasis); // get charge transfer number matrix form for each atom.
	void chargetransferproperty(int nparts, vector<int> &atpartlabel); // calculate the charge transfer properties.
};
#endif

#endif
