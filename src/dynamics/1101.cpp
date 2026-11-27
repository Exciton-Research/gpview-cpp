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
514R 524R 526R 536R 538R 571R
by Tian
******************************************************************************/
void gpv_1101(string loginfile, string dumpfile)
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
	tprwf->setup(".", dumpfile, nbasis);
	switch (stringtoint(dumpfile))
	{
	case 514:
	{
		tprwf->get002(514);
		break;
	}
	case 524:
	{
		tprwf->get003(524);
		break;
	}
	case 526:
	{
		tprwf->get003(526);
		break;
	}
	case 536:
	{
		tprwf->get002(536);
		break;
	}
	case 538:
	{
		tprwf->get002(538);
		break;
	}
	case 571:
	{
		tprwf->get002(571);
		break;
	}
	default:
	{
		cout << "gpv_1101 error\n";
	}
	}

	return;
}

#endif
