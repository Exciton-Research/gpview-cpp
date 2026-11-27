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
