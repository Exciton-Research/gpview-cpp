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
#include "1000.h"

using namespace std;
/******************************************************************************
read overlap matrix from log file
by Tian
******************************************************************************/
void gpv_1111(string loginfile)
{
	ifstream in_data;
	ofstream out_data;

	int nbasis, k;
	double getnum;
	string outpathfile;
	vector<string> ss;
	vector<double> ssnum;
	vector<int> xl, yl;
	// read parameters
	readg09log geord;

	geord.g09logpathfile = loginfile;
	geord.g09_set();
	nbasis = geord.getNumofBasisFunctions();
	geord.getOverlapMatrix(xl, yl, ss);

	outpathfile = "/ss.txt";
	cout << "write " << outpathfile << endl;
	out_data.open(outpathfile.c_str());
	k = 0;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			ss.at(k) = replace_word(ss.at(k), "dD", 'e');
			out_data << fixed << showpoint;
			out_data << setw(20) << ss.at(k);
			k++;
		}
		out_data << endl;
	}
	out_data.close();
	// rearrange element
	gsl_matrix* mtss = gsl_matrix_alloc(nbasis, nbasis);
	gsl_matrix_set_zero(mtss);

	cout << "read " << outpathfile << endl;
	in_data.open(outpathfile.c_str());
	ssnum.clear();
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			ssnum.push_back(getnum);
		}
	}
	in_data.close();
	// to matrix
	for (int i = 0; i <= (nbasis + 1)*nbasis / 2 - 1; i++)
	{
		gsl_matrix_set(mtss, xl.at(i) - 1, yl.at(i) - 1, ssnum.at(i));
	}
	out_data.open(outpathfile.c_str());
	out_data << fixed << showpoint;
	out_data << setprecision(8);
	out_data << scientific;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			out_data << setw(20) << gsl_matrix_get(mtss, i, j);
		}
		out_data << endl;
	}
	out_data.close();

	xl.clear();
	yl.clear();
	ssnum.clear();
	ss.clear();
	gsl_matrix_free(mtss);

	return;
}

#endif
