/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "set_para.h"
#include "GenFunc.h"
#include "ReadG09log.h"
#include "anatrdn.h"
#include "1000.h"

using namespace std;
/******************************************************************************
output the transition density matrix in atomic space.
by Tian
******************************************************************************/
void gpv_1201(string loginfile, int methodcho)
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
	// get transition density matrix for the atomic space.
	{
		anatrdn tmpcal;

		tmpcal.nbasis = nbasis;
		tmpcal.natoms = natoms;

		for (int i = 1; i <= nstates; i++)
		{
			tmpcal.state = i;
			tmpcal.setup();
			tmpcal.matrix2contourplot(atbasis, methodcho);
		}
	}

	gsl_matrix_free(rr);
	atn.clear();
	atbasis.clear();
}


#endif
