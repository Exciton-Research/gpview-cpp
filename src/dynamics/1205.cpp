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
#include "anaCIcoe.h"
#include "1000.h"

using namespace std;
/******************************************************************************
get the CI coefficient for X.
by Tian
******************************************************************************/
void gpv_1205(string loginfile, double negstd, string casidacho, string xpycho)
{
	ifstream in_data;
	ofstream out_data;

	int nstates, nbasis;
	vector<int> tppara, sl;
	readg09log tplog;
	vector<double> orbenra, orbenrb;
	vector<double> exen, ff;
	int noa, nob, nva, nvb, nfc, nfv;
	anaCIcoe tpcoe;
	// read para from log file
	tplog.g09logpathfile = loginfile;
	tplog.g09_set();
	tplog.get635Parameters(tppara);
	nstates = tplog.getNumberofExcitedStates();
	tplog.getExcitationEnergy(sl, exen, ff);
	nbasis = tplog.getNumofBasisFunctions();
	// read Orbtial energy.
	{
		double getsome;
		string tmppath;
		// read orbital energy for beta
		tmppath = "MOenra.txt";
		in_data.open(tmppath.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			in_data >> getsome;
			orbenra.push_back(getsome);
		}
		in_data.close();
		// read orbital energy for beta
		tmppath = "MOenrb.txt";
		in_data.open(tmppath.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			in_data >> getsome;
			orbenrb.push_back(getsome);
		}
		in_data.close();
	}
	// read the matrix
	nfc = tppara.at(3);
	nfv = tppara.at(4);
	noa = tppara.at(6);
	nob = tppara.at(7);
	nva = tppara.at(8);
	nvb = tppara.at(9);

	tpcoe.nfc = nfc;
	tpcoe.nfv = nfv;
	tpcoe.noa = noa;
	tpcoe.nob = nob;
	tpcoe.nva = nva;
	tpcoe.nvb = nvb;
	tpcoe.negstd = negstd;
	// get the CI coefficient for X.
	{
		vector<double> orben;
		double enen;

		for (int i = 0; i <= 1; i++)
		{
			tpcoe.abcho = "a";
			orben = orbenra;
			if (i == 1)
			{
				tpcoe.abcho = "b";
				orben = orbenrb;
			}
			for (int j = 1; j <= nstates; j++)
			{
				enen = exen.at(j - 1) / CON_AU2EV;
				tpcoe.state = j;
				tpcoe.anacicoe_set();
				tpcoe.anacicoe_0001(orben, enen, casidacho, xpycho);
			}
		}
		orben.clear();
	}

	orbenra.clear();
	orbenrb.clear();
	exen.clear();
	sl.clear();
	ff.clear();
}

#endif
