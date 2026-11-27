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
If hopping happens, only update the velocity uniformly by conseving energy.
Notes: We always put the unit of velocity to atomic unit.
******************************************************************************/
void gpv_1009(int natoms, string lognewfile)
{
	ifstream in_data;
	ofstream out_data;

	vector<int> atn;
	vector<double> atmass;
	string vvfile = "velocity.in";
	// read Gaussian 09.
	int rootnew, rootold;
	double diffen;
	readg09log geordnew;

	geordnew.g09logpathfile = lognewfile;
	geordnew.g09_set();

	gsl_matrix* vvt = gsl_matrix_alloc(natoms, 3);
	gsl_matrix_set_zero(vvt);
	// begin to read
	{
		vector<int> tmpsl;
		vector<double> tmpff, eennew;

		in_data.open("root.in");
		in_data >> rootold >> rootnew;
		if (rootold == rootnew)
		{
			cout << "Hopping does not happen!\n";
			cout << "You don't have to rescale velocity.\n";
			return;
		}
		in_data.close();
		// read energy and oscillator strength
		geordnew.getExcitationEnergy(tmpsl, eennew, tmpff);
		diffen = 0.0;
		if (rootnew == 0)
		{
			diffen = -eennew.at(rootold - 1) / CON_AU2EV;
		}
		if (rootold == 0)
		{
			diffen = eennew.at(rootnew - 1) / CON_AU2EV;
		}
		if (rootnew != 0 && rootold != 0)
		{
			diffen = (eennew.at(rootnew - 1) - eennew.at(rootold - 1)) / CON_AU2EV;
		}

		tmpff.clear();
		tmpsl.clear();
		eennew.clear();
	}
	// get step
	int istep;
	{
		in_data.open("step.in");
		in_data >> istep;
		in_data.close();
	}
	// update the rootfile
	{
		// output
		out_data.open("root.in");
		out_data << setw(8) << rootnew << setw(8) << rootnew << "\n";
		out_data.close();
		// output
		out_data.open("gpv_root2.txt", ios::app);
		out_data << setw(8) << istep;
		out_data << setw(8) << rootnew << setw(8) << rootnew << "\n";
		out_data.close();
	}
	// update the esgs.in file
	{
		out_data.open("esgs.in");
		if (rootnew == 0)
		{
			out_data << "GS";
		}
		else
		{
			out_data << "ES";
		}
		out_data.close();
	}
	// read velocity and mass.
	{
		int num1;
		double num2, num3, num4;

		in_data.open(vvfile.c_str());
		for (int i = 0; i <= natoms - 1; i++)
		{
			in_data >> num1;
			in_data >> num2;
			in_data >> num3;
			in_data >> num4;
			atn.push_back(num1);
			gsl_matrix_set(vvt, i, 0, num2);
			gsl_matrix_set(vvt, i, 1, num3);
			gsl_matrix_set(vvt, i, 2, num4);
		}
		in_data.close();
		// read mass.
		for (int i = 0; i <= natoms - 1; i++)
		{
			atmass.push_back(getatmass(inttostring(atn.at(i)))*CON_AU2MASS);
		}
	}
	// rescale the velocity.
	{
		double enen;
		moleculecom tmpcos;
		collectfm tmpfm;

		tmpcos.mass = atmass;
		tmpcos.natoms = natoms;
		tmpcos.mocom_set();
		tmpfm.natoms = natoms;
		tmpfm.collfm_set();

		enen = tmpfm.collfm_0006(vvt, atmass); // calculate the total kinetic energy.
		enen = enen - diffen; // the total energy.
		cout << "Total energy (before scale): " << enen << ".\n";
		tmpfm.collfm_0005(vvt, atmass, enen); // rescale the velocity to conserve energy.
		enen = tmpfm.collfm_0006(vvt, atmass); // calculate total energy.
		cout << "Total energy (after scale): " << enen << ".\n";
		// reject hopping with certain energy.
	}
	// output the velocity.
	{
		cout << "write " << vvfile << "\n";
		out_data.open(vvfile.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << scientific;
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << setw(5) << atn.at(i);
			out_data << setw(20) << gsl_matrix_get(vvt, i, 0);
			out_data << setw(20) << gsl_matrix_get(vvt, i, 1);
			out_data << setw(20) << gsl_matrix_get(vvt, i, 2);
			out_data << endl;
		}
		out_data.close();
	}

	gsl_matrix_free(vvt);
	atn.clear();
	atmass.clear();
}
#endif
