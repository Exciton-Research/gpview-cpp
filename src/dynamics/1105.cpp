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
#include "gpvrang.h"
#include "ReadG09log.h"
#include "createg09gjf.h"
#include "1000.h"

using namespace std;
/******************************************************************************
Accept and Reject initial conditions.
created by Tian
******************************************************************************/
void gpv_1105(string basischo, string thry, string node, 
	string loginfile, string gjfoutfile, string rwfchkfile, int maxtraj, int nstates,
	int root, int charge, int multiplicity, double maxen, double minen)
{
	ifstream in_data;
	ofstream out_data;

	vector<double> uninum;
	vector<double> fow;
	vector<double> enw;
	double fowmax, pkmin, pkmax;
	int natoms;
	// generate uniform random number
	gpvrang myrang;

	srand(time(0));
	myrang.rangenv = 0;
	myrang.seed = rand();
	myrang.gpvrang_set();
	myrang.gpvrang_0002(uninum, maxtraj);
	myrang.gpvrang_free();
	// get the excitation energy and oscillator strength.
	for (int i = 0; i <= maxtraj - 1; i++)
	{
		vector<int> label;
		vector<double> enen;
		vector<double> ftotal;
		string tmppath;
		string tmpfile;
		double tmpen, tmpf;

		readg09log tmpg09log;

		tmppath = "icond";
		tmpfile = loginfile;
		tmpfile.append("-");
		tmpfile.append(inttostring(i + 1));
		tmpg09log.g09logpathfile = tmpfile;
		tmpg09log.g09_set();

		natoms = tmpg09log.getNumberofAtoms();
		tmpg09log.getExcitationEnergy(label, enen, ftotal);
		tmpen = enen.at(root - 1);
		tmpf = ftotal.at(root - 1);
		enw.push_back(tmpen);
		fow.push_back(tmpf / tmpen);

		label.clear();
		enen.clear();
		ftotal.clear();
	}
	// find max of f/w
	// calculate (f/w)/max(f/w)
	fowmax = fow.at(0);
	for (int i = 1; i <= maxtraj - 1; i++)
	{
		if (fowmax <= fow.at(i))
		{
			fowmax = fow.at(i);
		}
	}
	for (int i = 0; i <= maxtraj - 1; i++)
	{
		fow.at(i) = fow.at(i) / fowmax;
	}
	pkmin = fow.at(0);
	pkmax = fow.at(0);
	for (int i = 1; i <= maxtraj - 1; i++)
	{
		if (pkmin >= fow.at(i))
		{
			pkmin = fow.at(i);
		}
		if (pkmax <= fow.at(i))
		{
			pkmax = fow.at(i);
		}
	}
	out_data.open("pk0.txt");
	out_data << fixed << showpoint;
	out_data << setprecision(8);
	for (int i = 0; i <= maxtraj - 1; i++)
	{
		out_data << setw(16) << fow.at(i);
		if ((i + 1) % 5 == 0)
		{
			out_data << endl;
		}
	}
	out_data.close();
	// accept and reject
	int count = 1;
	for (int i = 0; i <= maxtraj - 1; i++)
	{
		if (fow.at(i) >= uninum.at(i) && enw.at(i) <= maxen && enw.at(i) >= minen)
		{
			vector<int> atn;
			vector<double> xx, yy, zz;
			gsl_matrix* tmprr = gsl_matrix_alloc(natoms, 3);
			gsl_matrix* tmpvv = gsl_matrix_alloc(natoms, 3);
			string tmpinpath, tmpoutpath;
			string tmpinfile;
			string tmpvin, tmpvout;
			string seedfile;
			int numatn;
			double numx, numy, numz;
			// read geometry
			readg09log tmpg09log;
			tmpinpath = "icond";
			tmpinfile = loginfile;
			tmpinfile.append("-");
			tmpinfile.append(inttostring(i + 1));
			tmpg09log.g09logpathfile = tmpinfile;
			tmpg09log.g09_set();
			tmpg09log.getCoordinates(0, atn, xx, yy, zz);
			for (int ii = 0; ii <= natoms - 1; ii++)
			{
				gsl_matrix_set(tmprr, ii, 0, xx.at(ii));
				gsl_matrix_set(tmprr, ii, 1, yy.at(ii));
				gsl_matrix_set(tmprr, ii, 2, zz.at(ii));
			}
			xx.clear();
			yy.clear();
			zz.clear();
			// write gjf file
			create_g09_gjf tmpg09in;
			tmpoutpath = "path";
			tmpoutpath.append(inttostring(count));
			tmpg09in.path = tmpoutpath;
			tmpg09in.file = gjfoutfile;
			tmpg09in.rwfchkfile = rwfchkfile;
			tmpg09in.node = node;
			tmpg09in.thry = thry;
			tmpg09in.basischo = convertbasisgg(basischo);
			tmpg09in.charge = charge;
			tmpg09in.multiplicity = multiplicity;
			tmpg09in.atn = atn;
			tmpg09in.rr = tmprr;
			tmpg09in.setup();
			tmpg09in.gjftddft(nstates, root);
			// write seed.in
			seedfile = tmpoutpath;
			seedfile.append("/seed.in");

			out_data.open(seedfile.c_str());
			out_data << rand() << "\n";
			out_data << rand() << "\n";
			out_data.close();
			// read velocity
			tmpvin = tmpinpath;
			tmpvin.append("/velocity-");
			tmpvin.append(inttostring(i + 1));
			tmpvin.append(".in");
			cout << "read " << tmpvin << endl;
			in_data.open(tmpvin.c_str());
			if (!in_data.is_open())
			{
				cout << tmpvin << " doesn't exist!" << endl;
			}
			for (int j = 0; j <= natoms - 1; j++)
			{
				in_data >> numatn >> numx >> numy >> numz;
				gsl_matrix_set(tmpvv, j, 0, numx);
				gsl_matrix_set(tmpvv, j, 1, numy);
				gsl_matrix_set(tmpvv, j, 2, numz);
			}
			in_data.close();
			// write velocity
			tmpvout = tmpoutpath;
			tmpvout.append("/velocity.in");
			cout << "write " << tmpvout << endl;
			out_data.open(tmpvout.c_str());
			out_data << showpoint << fixed;
			out_data << setprecision(8);
			for (int j = 0; j <= natoms - 1; j++)
			{
				out_data << setw(3) << atn.at(j);
				out_data << setw(16) << gsl_matrix_get(tmpvv, j, 0);
				out_data << setw(16) << gsl_matrix_get(tmpvv, j, 1);
				out_data << setw(16) << gsl_matrix_get(tmpvv, j, 2);
				out_data << endl;
			}
			out_data.close();

			atn.clear();
			gsl_matrix_free(tmprr);
			gsl_matrix_free(tmpvv);
			count++;
		}
	}

	uninum.clear();
	fow.clear();
	enw.clear();
}

#endif
