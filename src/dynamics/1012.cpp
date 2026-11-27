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
#include "moleculecom.h"
#include "collectfm.h"
#include "ReadG09log.h"
#include "1000.h"

using namespace std;
/******************************************************************************
update the velocity.
Velocity Verlet
by Tian
Notes: We always put the unit of velocity to atomic unit.
******************************************************************************/
void gpv_1012(string logoldinfile, string lognewinfile, double dt)
{
	ifstream in_data;
	ofstream out_data;

	vector<int> atn;
	vector<double> atmass;
	string vvpathfile;
	// read Gaussian 09.
	int natoms;
	double gsen, exen;
	readg09log geordold;
	readg09log geordnew;
	double genold, gennew;

	geordold.g09logpathfile = logoldinfile;
	geordold.g09_set();
	natoms = geordold.getNumberofAtoms();

	geordnew.g09logpathfile = lognewinfile;
	geordnew.g09_set();
	// begin to read
	gsl_matrix * vvnt = gsl_matrix_alloc(natoms, 3);
	gsl_matrix * vvt = gsl_matrix_alloc(natoms, 3);
	gsl_matrix * ffnt = gsl_matrix_alloc(natoms, 3);
	gsl_matrix * fft = gsl_matrix_alloc(natoms, 3);
	gsl_matrix_set_zero(vvnt);
	gsl_matrix_set_zero(vvt);
	gsl_matrix_set_zero(ffnt);
	gsl_matrix_set_zero(fft);
	int rootnew, rootold;
	{
		vector<int> tmpatn, slsl;
		vector<double> fxx, fyy, fzz;
		vector<double> fxxn, fyyn, fzzn;
		vector<double> tmpexen, tmpft;
		string tmpfile;

		tmpfile = "root.in";
		in_data.open(tmpfile.c_str());
		in_data >> rootold >> rootnew;
		if (rootold != rootnew)
		{
			cout << "Hopping happens!\n";
			cout << "Please rescale velocity first.\n";
			cout << "1009 is right choice\n";
			return;
		}
		in_data.close();
		// read geometry and force
		geordold.getForce(tmpatn, fxxn, fyyn, fzzn);
		geordnew.getForce(atn, fxx, fyy, fzz);
		for (int i = 0; i <= natoms - 1; i++)
		{
			gsl_matrix_set(ffnt, i, 0, fxxn.at(i));
			gsl_matrix_set(ffnt, i, 1, fyyn.at(i));
			gsl_matrix_set(ffnt, i, 2, fzzn.at(i));
			gsl_matrix_set(fft, i, 0, fxx.at(i));
			gsl_matrix_set(fft, i, 1, fyy.at(i));
			gsl_matrix_set(fft, i, 2, fzz.at(i));
		}
		fxx.clear();
		fyy.clear();
		fzz.clear();
		fxxn.clear();
		fyyn.clear();
		fzzn.clear();
		// read energy
		gsen = geordnew.getGroundStateEnergy();
		geordnew.getExcitationEnergy(slsl, tmpexen, tmpft);
		if (rootnew != 0)
		{
			exen = tmpexen.at(rootnew - 1) / CON_AU2EV;
		}

		tmpatn.clear();
		slsl.clear();
		tmpexen.clear();
		tmpft.clear();
	}
	// read mass.
	{
		for (int i = 0; i <= natoms - 1; i++)
		{
			atmass.push_back(getatmass(inttostring(atn.at(i)))*CON_AU2MASS);
		}
	}
	// read velocity.
	{
		int num1;
		double num2, num3, num4;

		vvpathfile = "velocity.in";
		cout << "read " << vvpathfile << "\n";
		in_data.open(vvpathfile.c_str());
		for (int i = 0; i <= natoms - 1; i++)
		{
			in_data >> num1 >> num2 >> num3 >> num4;
			gsl_matrix_set(vvnt, i, 0, num2);
			gsl_matrix_set(vvnt, i, 1, num3);
			gsl_matrix_set(vvnt, i, 2, num4);
		}
		in_data.close();
	}
	// update the velocity.
	{
		double numvvnt, numvvt, numffnt, numfft, nummass;
		double dtau;

		dtau = dt / CON_AU2FS;
		for (int i = 0; i <= natoms - 1; i++)
		{
			for (int j = 0; j <= 2; j++)
			{
				numvvnt = gsl_matrix_get(vvnt, i, j);
				numffnt = gsl_matrix_get(ffnt, i, j);
				numfft = gsl_matrix_get(fft, i, j);
				nummass = atmass.at(i);
				numvvt = numvvnt + 0.5*(numffnt + numfft)*dtau / nummass;
				//	numvvt = numvvnt + numffnt*dtau/nummass; // JADE
				gsl_matrix_set(vvt, i, j, numvvt);
			}
		}
	}
	// rescale the velocity.
	{
		double diffT, etotal;
		string tmppath;
		moleculecom tmpcos;
		collectfm tmpfm;

		tmppath = "etot.in";
		in_data.open(tmppath.c_str());
		in_data >> etotal;
		in_data.close();

		if (rootnew != 0)
		{
			diffT = etotal - gsen - exen;
		}
		else
		{
			diffT = etotal - gsen;
		}

		tmpcos.mass = atmass;
		tmpcos.natoms = natoms;
		tmpcos.mocom_set();
		tmpfm.natoms = natoms;
		tmpfm.collfm_set();

		cout << "Total energy (before scale): " << diffT << endl;;
		tmpfm.collfm_0005(vvt, atmass, diffT); // rescale the velocity to conserve energy.
		cout << "Total energy (after scale): " << tmpfm.collfm_0006(vvt, atmass) << endl;;
	}
	// output the velocity.
	{
		cout << "write " << vvpathfile << "\n";
		out_data.open(vvpathfile.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << scientific;
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << setw(5) << atn.at(i);
			out_data << setw(20) << gsl_matrix_get(vvt, i, 0);
			out_data << setw(20) << gsl_matrix_get(vvt, i, 1);
			out_data << setw(20) << gsl_matrix_get(vvt, i, 2);
			out_data << "\n";
		}
		out_data.close();
	}

	gsl_matrix_free(vvnt);
	gsl_matrix_free(vvt);
	gsl_matrix_free(ffnt);
	gsl_matrix_free(fft);
	atn.clear();
	atmass.clear();
}

#endif
