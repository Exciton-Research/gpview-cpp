/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "GenFunc.h"
#include "ReadG09log.h"
#include "ReadG09rwf.h"
#include "1000.h"

using namespace std;
/******************************************************************************
output some matrices.
522R
by Tian
******************************************************************************/
void gpv_1102(string loginfile, string dumpfile)
{
	ifstream in_data;
	ofstream out_data;
	// read para from log file
	int nbasis;
	readg09log tplog;

	tplog.g09logpathfile = loginfile;
	tplog.g09_set();
	nbasis = tplog.getNumofBasisFunctions();
	// read the matrix
	readg09rwf* tprwf = new readg09rwf();
	tprwf->setup("./", dumpfile, nbasis);
	tprwf->get004();
}

#endif
