/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "gpvrang.h"
#include "1000.h"

using namespace std;
/******************************************************************************
generate random numbers for evaluate the hopping.
by Tian
******************************************************************************/
void gpv_1212(int maxstep)
{
	ifstream in_data;
	ofstream out_data;

	int myseed;
	vector<double> randnum;
	// read seed.
	{
		string spathfile;

		spathfile = "seed.in";
		cout << "read " << spathfile << endl;
		in_data.open(spathfile.c_str());
		in_data >> myseed;
		in_data.close();
	}
	// generate random numbers.
	{
		gpvrang tmprang;

		tmprang.rangenv = 0;
		tmprang.seed = myseed;
		tmprang.gpvrang_set();
		tmprang.gpvrang_0002(randnum, maxstep);
		tmprang.gpvrang_free();
	}
	// output the stuff
	{
		int i;
		string tmppath;

		tmppath = "randprob.in";
		cout << "write " << tmppath << "\n";
		out_data.open(tmppath.c_str());
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << scientific;
		for (i = 0; i <= maxstep - 1; i++)
		{
			out_data << setw(20) << randnum.at(i);
		}
		out_data << "\n";
		out_data.close();
	}

	randnum.clear();
}

#endif
