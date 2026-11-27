/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "ReadG09log.h"
#include "ReadG09rwf.h"
#include "1000.h"

using namespace std;
/******************************************************************************
the transition density matrix in atomic orbital space.
633R
by Tian
******************************************************************************/
void gpv_1100(string loginfile, string dumpfile)
{
	ifstream in_data;
	ofstream out_data;
	// read para from log file.
	int nstates;
	int nbasis;
	readg09log tplog;

	tplog.g09logpathfile = loginfile;
	tplog.g09_set();
	nstates = tplog.getNumberofExcitedStates();
	nbasis = tplog.getNumofBasisFunctions();
	// generate the transition density matrix in atomic orbital space.
	readg09rwf* tprwf = new readg09rwf();

	tprwf->setup(".", dumpfile, nbasis);
	tprwf->get001(nstates);

	return;
}

#endif
