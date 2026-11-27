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
