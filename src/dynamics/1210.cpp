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
Determine the active space based on CI coefficients.
Output the CI coefficients in active space and output the information of active space.
Here we use the TDA approximation.
by Tian
******************************************************************************/
void gpv_1210(string loginfile, double negstd)
{
	ifstream in_data;
	ofstream out_data;
	// read para from log file
	int nstates;
	int istep;
	string tmppath;
	vector<int> tppara;
	readg09log tplog;

	tplog.g09logpathfile = loginfile;
	tplog.g09_set();
	tplog.get635Parameters(tppara);
	nstates = tplog.getNumberofExcitedStates();

	// read step 
	tmppath = "step.in";
	in_data.open(tmppath.c_str());
	in_data >> istep;
	in_data.close();
	// read the matrix
	int noa, nob, nva, nvb, nfc, nfv;
	anaCIcoe tpcoe;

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
	// get the orbmax and orbmin.
	int orbmax, orbmin;
	{
		vector<int> orbocc;
		vector<int> orbvirt;
		string outpath;

		for (int i = 0; i <= 1; i++)
		{
			tpcoe.abcho = "a";
			if (i == 1)
			{
				tpcoe.abcho = "b";
			}
			for (int j = 1; j <= nstates; j++)
			{
				tpcoe.state = j;
				tpcoe.anacicoe_set();
				tpcoe.anacicoe_0002(orbocc, orbvirt);
			}
		}

		orbmin = orbocc.at(0);
		for (int i = 0; i <= orbocc.size() - 1; i++)
		{
			if (orbmin >= orbocc.at(i))
			{
				orbmin = orbocc.at(i);
			}
		}

		orbmax = orbvirt.at(0);
		for (int i = 0; i <= orbvirt.size() - 1; i++)
		{
			if (orbmax <= orbvirt.at(i))
			{
				orbmax = orbvirt.at(i);
			}
		}

		outpath = "actspace.tmp";
		cout << "Active space (MOs): " << orbmin << " " << orbmax << "\n";
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str());
		out_data << "begin$$$\n";
		out_data << "LowMO= " << setw(8) << orbmin << "\n";
		out_data << "HighMO= " << setw(8) << orbmax << "\n";
		out_data << "end$$$\n";
		out_data.close();

		outpath = "gpv_activespace.txt";
		out_data.open(outpath.c_str(), ios::app);
		out_data << fixed << showpoint;
		out_data << setw(8) << istep;
		out_data << setw(8) << orbmin;
		out_data << setw(8) << orbmax;
		out_data << endl;
		out_data.close();

		orbocc.clear();
		orbvirt.clear();
	}
	// output the ci coefficient in active space.
	{
		for (int i = 0; i <= 1; i++)
		{
			tpcoe.abcho = "a";
			if (i == 1)
			{
				tpcoe.abcho = "b";
			}
			for (int j = 1; j <= nstates; j++)
			{
				tpcoe.state = j;
				tpcoe.anacicoe_set();
				tpcoe.anacicoe_0003(orbmax, orbmin);
			}
		}
	}
}

#endif
