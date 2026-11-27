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
#include "set_para.h"
#include "GenFunc.h"
#include "ReadG09log.h"
#include "anatrdn.h"
#include "1000.h"

using namespace std;
/******************************************************************************
output the charge transfer matrix in atomic space.
Each atom is treated as one part.
by Tian
******************************************************************************/
void gpv_1203(string loginfile)
{
	ifstream in_data;
	ofstream out_data;

	// read para from log file.
	readg09log tmplog;
	int natoms, nbasis, nstates;

	tmplog.g09logpathfile = loginfile;
	tmplog.g09_set();

	natoms = tmplog.getNumberofAtoms();
	nbasis = tmplog.getNumofBasisFunctions();
	nstates = tmplog.getNumberofExcitedStates();

	gsl_matrix * rr = gsl_matrix_alloc(natoms, natoms);
	vector<int> atn;
	vector<double> xx, yy, zz;

	gsl_matrix_set_zero(rr);
	tmplog.getCoordinates(0, atn, xx, yy, zz);
	for (int i = 0; i <= natoms - 1; i++)
	{
		gsl_matrix_set(rr, i, 0, xx.at(i));
		gsl_matrix_set(rr, i, 1, yy.at(i));
		gsl_matrix_set(rr, i, 2, zz.at(i));
	}
	xx.clear();
	yy.clear();
	zz.clear();
	// read para from parameter file.
	vector<int> atbasis;
	{
		int calsome;

		for (int i = 0; i <= natoms - 1; i++)
		{
			calsome = getAtomNumBF("user", inttostring(atn.at(i)));
			atbasis.push_back(calsome);
		}

	}
	// get charge transfer matrix in the atomic space.
	{
		anatrdn tmpcal;

		tmpcal.nbasis = nbasis;
		tmpcal.natoms = natoms;

		for (int i = 1; i <= nstates; i++)
		{
			tmpcal.state = i;
			tmpcal.setup();
			tmpcal.chargetransfermatrix(atbasis);
		}
	}

	gsl_matrix_free(rr);
	atbasis.clear();
	atn.clear();
}

#endif
