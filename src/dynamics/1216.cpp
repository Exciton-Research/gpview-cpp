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
#include "1000.h"
#include "GenFunc.h"

using namespace std;
/******************************************************************************
Calculate the average of populations.
by Tian
******************************************************************************/
void gpv_1216(int nstates, int nsteps, int minpath, int maxpath)
{
	ifstream in_data;
	ofstream out_data;

	int i, j, m, getint;
	int getnum;
	double getsome, num1, num2;
	string tmppath;
	gsl_matrix * mtyy = gsl_matrix_alloc(nsteps, nstates + 2);

	gsl_matrix_set_zero(mtyy);
	for (i = minpath; i <= maxpath; i++)
	{
		tmppath = "path";
		tmppath.append(inttostring(i));
		tmppath.append("/gpv_popu.txt");
		cout << "read " << tmppath << "\n";
		in_data.open(tmppath.c_str());
		if (!in_data.is_open())
		{
			cout << "File is not found\n";
			continue;
		}
		for (j = 0; j <= nsteps - 1; j++)
		{
			in_data >> getnum;
			if (getnum == j + 1)
			{
				for (m = 0; m <= nstates; m++)
				{
					in_data >> getsome;
					num1 = gsl_matrix_get(mtyy, j, m);
					num1 += getsome;
					gsl_matrix_set(mtyy, j, m, num1);
				}
				num2 = gsl_matrix_get(mtyy, j, nstates + 1);
				num2 = num2 + 1.0;
				gsl_matrix_set(mtyy, j, nstates + 1, num2);
			}
		}
		in_data.close();
	}
	for (j = 0; j <= nsteps - 1; j++)
	{
		for (m = 0; m <= nstates; m++)
		{
			num1 = gsl_matrix_get(mtyy, j, m);
			num2 = gsl_matrix_get(mtyy, j, nstates + 1);
			if (num2 == 0.0)
			{
				gsl_matrix_set(mtyy, j, m, 0.0);
			}
			else
			{
				num1 = num1 / num2;
				gsl_matrix_set(mtyy, j, m, num1);
			}
		}
	}
	tmppath = "gpv_popu_avg.txt";
	cout << "write " << tmppath << "\n";
	out_data.open(tmppath.c_str());
	out_data << fixed << showpoint;
	out_data << setprecision(8);
	out_data << scientific;
	for (j = 0; j <= nsteps - 1; j++)
	{
		out_data << setw(5) << j + 1;
		for (m = 0; m <= nstates + 1; m++)
		{
			out_data << setw(20) << gsl_matrix_get(mtyy, j, m);
		}
		out_data << "\n";
	}
	out_data.close();

	gsl_matrix_free(mtyy);
}

#endif
