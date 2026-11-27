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
#include "createg09gjf.h"
#include "1000.h"
#include "set_para.h"

using namespace std;
/******************************************************************************
update the geometry and generate input file for tddft.
Velocity Verlet algorithm.
Notes: The velocity is stored in atomic unit.
******************************************************************************/
void gpv_1011(string basischo, string thry, string node, string loginfile,
	string gjfoutfile, string rwfchkfile, int nstates, int charge, int multiplicity, double dt)
{
	ifstream in_data;
	ofstream out_data;

	vector<int> atn;
	vector<double> xx, yy, zz;
	vector<double> fxx, fyy, fzz;
	vector<int> tmpatn;
	vector<double> atmass;
	// read parameters
	int natoms;
	readg09log geord;

	geord.g09logpathfile = loginfile;
	geord.g09_set();
	natoms = geord.getNumberofAtoms();
	// read geometry and force
	gsl_matrix * rrt = gsl_matrix_alloc(natoms, 3);
	gsl_matrix * rrtt = gsl_matrix_alloc(natoms, 3);
	gsl_matrix * vvt = gsl_matrix_alloc(natoms, 3);
	gsl_matrix * fft = gsl_matrix_alloc(natoms, 3);

	gsl_matrix_set_zero(rrt);
	gsl_matrix_set_zero(rrtt);
	gsl_matrix_set_zero(vvt);
	gsl_matrix_set_zero(fft);

	geord.getCoordinates(0, atn, xx, yy, zz);
	geord.getForce(tmpatn, fxx, fyy, fzz);
	for (int i = 0; i <= natoms - 1; i++)
	{
		gsl_matrix_set(rrt, i, 0, xx.at(i));
		gsl_matrix_set(rrt, i, 1, yy.at(i));
		gsl_matrix_set(rrt, i, 2, zz.at(i));
		gsl_matrix_set(fft, i, 0, fxx.at(i));
		gsl_matrix_set(fft, i, 1, fyy.at(i));
		gsl_matrix_set(fft, i, 2, fzz.at(i));
	}
	xx.clear();
	yy.clear();
	zz.clear();
	fxx.clear();
	fyy.clear();
	fzz.clear();
	// read mass.
	{
		for (int i = 0; i <= natoms - 1; i++)
		{
			atmass.push_back(getatmass(inttostring(atn.at(i)))*CON_AU2MASS);
		}
	}
	// read velocity.
	string vvpathfile;
	{
		int i;
		int num1;
		double num2, num3, num4;

		tmpatn.clear();
		vvpathfile = "velocity.in";
		cout << "read " << vvpathfile << "\n";
		in_data.open(vvpathfile.c_str());
		for (i = 0; i <= natoms - 1; i++)
		{
			in_data >> num1 >> num2 >> num3 >> num4;
			gsl_matrix_set(vvt, i, 0, num2);
			gsl_matrix_set(vvt, i, 1, num3);
			gsl_matrix_set(vvt, i, 2, num4);
		}
		in_data.close();
	}
	// update the geometry.
	{
		int i, j;
		double num1;
		double numrrt, numvvt, numfft, nummass, numpp;
		double dtau;

		dtau = dt / CON_AU2FS;
		// unit to au
		for (i = 0; i <= natoms - 1; i++)
		{
			num1 = gsl_matrix_get(rrt, i, 0);
			num1 /= CON_AU_LEN;
			gsl_matrix_set(rrt, i, 0, num1);
			num1 = gsl_matrix_get(rrt, i, 1);
			num1 /= CON_AU_LEN;
			gsl_matrix_set(rrt, i, 1, num1);
			num1 = gsl_matrix_get(rrt, i, 2);
			num1 /= CON_AU_LEN;
			gsl_matrix_set(rrt, i, 2, num1);
		}
		// get new geometry
		for (i = 0; i <= natoms - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				numrrt = gsl_matrix_get(rrt, i, j);
				numvvt = gsl_matrix_get(vvt, i, j);
				numfft = gsl_matrix_get(fft, i, j);
				nummass = atmass.at(i);
				numpp = numrrt + numvvt*dtau + 0.5*numfft*dtau*dtau / nummass;
				//	numpp = numrrt+numvvt*dtau; // JADE
				gsl_matrix_set(rrtt, i, j, numpp);
			}
		}
		// unit to angstorm
		for (i = 0; i <= natoms - 1; i++)
		{
			num1 = gsl_matrix_get(rrtt, i, 0);
			num1 *= CON_AU_LEN;
			gsl_matrix_set(rrtt, i, 0, num1);

			num1 = gsl_matrix_get(rrtt, i, 1);
			num1 *= CON_AU_LEN;
			gsl_matrix_set(rrtt, i, 1, num1);

			num1 = gsl_matrix_get(rrtt, i, 2);
			num1 *= CON_AU_LEN;
			gsl_matrix_set(rrtt, i, 2, num1);
		}
	}
	// output gjf file.
	{
		create_g09_gjf tmpg09in;
		int root;
		string rootpathfile;

		rootpathfile = "root.in";
		in_data.open(rootpathfile.c_str());
		in_data >> root;
		in_data.close();

		tmpg09in.path = gjfoutfile;
		tmpg09in.rwfchkfile = rwfchkfile;
		tmpg09in.node = node;
		tmpg09in.thry = thry;
		tmpg09in.basischo = convertbasisgg(basischo);
		tmpg09in.charge = charge;
		tmpg09in.multiplicity = multiplicity;
		tmpg09in.atn = atn;
		tmpg09in.rr = rrtt;
		tmpg09in.setup();

		tmpg09in.gjfdft();
		tmpg09in.gjftddft(nstates, root);
	}

	gsl_matrix_free(rrt);
	gsl_matrix_free(rrtt);
	gsl_matrix_free(vvt);
	gsl_matrix_free(fft);
	atn.clear();
	tmpatn.clear();
	atmass.clear();
}
#endif
