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
#include "1000.h"

using namespace std;
/******************************************************************************
Read energy.
Ground state, ES1, ES2, ES3, ...
Units are AU.
by Tian
******************************************************************************/
void gpv_1115(string loginfile, int nsample)
{
	ifstream in_data;
	ofstream out_data;
	// read Gaussian 09.
	int nstates;
	double gsen;
	vector<int> sl;
	vector<double> enen, ff;
	string tmpfile;
	string outpathfile;

	outpathfile = "gpv_spectrum.txt";
	out_data.open(outpathfile.c_str());
	out_data.close();
	for (int i = 1; i <= nsample; i++)
	{
		readg09log geord;
		tmpfile = loginfile;
		tmpfile.append("-");
		tmpfile.append(inttostring(i));
		geord.g09logpathfile = tmpfile;
		geord.g09_set();

		nstates = geord.getNumberofExcitedStates();
		gsen = geord.getGroundStateEnergy(); // ground state energy.
		geord.getExcitationEnergy(sl, enen, ff); // excited state energy.

		cout << "write " << outpathfile << "\n";
		out_data.open(outpathfile.c_str(), ios::app);
		out_data << showpoint << fixed;
		out_data << setprecision(6);
		out_data << setw(8) << i;
		//	out_data << setw(20) << gsen;
		for (int j = 0; j <= enen.size() - 1; j++)
		{
			out_data << setw(12) << enen.at(j);
			out_data << setw(12) << ff.at(j);
		}
		out_data << endl;
		out_data.close();

		sl.clear();
		enen.clear();
		ff.clear();
	}
	return;
}

#endif
