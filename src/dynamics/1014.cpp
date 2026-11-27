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
#include "ReadG09log.h"

using namespace std;
/******************************************************************************
generate the xyz file.
Include geometry, velocity, force
by Tian
******************************************************************************/
void gpv_1014(string loginfile)
{
	ifstream in_data;
	ofstream out_data;

	vector<int> atn, tmpatn;
	vector<double> xx, yy, zz;
	vector<double> fxx, fyy, fzz;
	// read parameters
	int natoms;
	readg09log geord;

	geord.g09logpathfile = loginfile;
	geord.g09_set();
	natoms = geord.getNumberofAtoms();
	gsl_matrix * rr = gsl_matrix_alloc(natoms, 3);
	gsl_matrix * ff = gsl_matrix_alloc(natoms, 3);
	geord.getCoordinates(0, atn, xx, yy, zz);
	geord.getForce(tmpatn, fxx, fyy, fzz);
	for (int i = 0; i <= natoms - 1; i++)
	{
		gsl_matrix_set(rr, i, 0, xx.at(i));
		gsl_matrix_set(rr, i, 1, yy.at(i));
		gsl_matrix_set(rr, i, 2, zz.at(i));
		gsl_matrix_set(ff, i, 0, fxx.at(i));
		gsl_matrix_set(ff, i, 1, fyy.at(i));
		gsl_matrix_set(ff, i, 2, fzz.at(i));
	}
	// read velocity
	string vvpathfile;
	double getnum;
	gsl_matrix * vv = gsl_matrix_alloc(natoms, 3);

	vvpathfile = "velocity.in";
	cout << "read " << vvpathfile << endl;
	in_data.open(vvpathfile.c_str());
	for (int i = 0; i <= natoms - 1; i++)
	{
		in_data >> getnum;
		in_data >> getnum;
		gsl_matrix_set(vv, i, 0, getnum);
		in_data >> getnum;
		gsl_matrix_set(vv, i, 1, getnum);
		in_data >> getnum;
		gsl_matrix_set(vv, i, 2, getnum);
	}
	in_data.close();
	// read step
	string steppathfile;
	int nstep;

	steppathfile = "step.in";
	cout << "read " << steppathfile << "\n";
	in_data.open(steppathfile.c_str());
	in_data >> nstep;
	in_data.close();
	// output xyz file.
	{
		string tmppathfile;

		tmppathfile = "gpv_geom_ang.xyz";
		cout << "write " << tmppathfile << "\n";
		out_data.open(tmppathfile.c_str(), ios::app);
		out_data << setw(3) << natoms << "\n";
		out_data << "ANG";
		out_data << setw(20) << nstep << endl;
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << setw(3) << atn.at(i);
			out_data << setw(20) << gsl_matrix_get(rr, i, 0);
			out_data << setw(20) << gsl_matrix_get(rr, i, 1);
			out_data << setw(20) << gsl_matrix_get(rr, i, 2);
			out_data << "\n";
		}
		out_data.close();

		tmppathfile = "gpv_force_au.xyz";
		cout << "write " << tmppathfile << "\n";
		out_data.open(tmppathfile.c_str(), ios::app);
		out_data << setw(3) << natoms << "\n";
		out_data << "AU";
		out_data << setw(20) << nstep << endl;
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << setw(3) << atn.at(i);
			out_data << setw(20) << gsl_matrix_get(ff, i, 0);
			out_data << setw(20) << gsl_matrix_get(ff, i, 1);
			out_data << setw(20) << gsl_matrix_get(ff, i, 2);
			out_data << "\n";
		}
		out_data.close();

		tmppathfile = "gpv_vel_au.xyz";

		cout << "write " << tmppathfile << "\n";
		out_data.open(tmppathfile.c_str(), ios::app);
		out_data << setw(3) << natoms << "\n";
		out_data << "AU";
		out_data << setw(20) << nstep << endl;
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << setw(3) << atn.at(i);
			out_data << setw(20) << gsl_matrix_get(vv, i, 0);
			out_data << setw(20) << gsl_matrix_get(vv, i, 1);
			out_data << setw(20) << gsl_matrix_get(vv, i, 2);
			out_data << "\n";
		}
		out_data.close();
	}

	gsl_matrix_free(rr);
	gsl_matrix_free(ff);
	gsl_matrix_free(vv);
	atn.clear();
}

#endif
