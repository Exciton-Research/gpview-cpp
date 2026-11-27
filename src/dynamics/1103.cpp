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
635R
by Tian
******************************************************************************/
void gpv_1103(string loginfile, string dumpfile)
{
	ifstream in_data;
	ofstream out_data;
	// read para from log file
	vector<int> tppara;
	readg09log tplog;

	tplog.g09logpathfile = loginfile;
	tplog.g09_set();
	tplog.get635Parameters(tppara);
	// read the matrix
	int nbasis, mseek, noa, nob, nva, nvb;
	readg09rwf* tprwf = new readg09rwf();

	nbasis = tppara.at(0);
	noa = tppara.at(6);
	nob = tppara.at(7);
	nva = tppara.at(8);
	nvb = tppara.at(9);
	mseek = tppara.at(10);
	tprwf->setup(".", dumpfile, nbasis);
	tprwf->get005(mseek, noa, nob, nva, nvb);

	delete tprwf;
}

#endif
