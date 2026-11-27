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
******************************************************************************/
void gpv_1010(int natoms, int nstates, string loginfile)
{
	ifstream in_data;
	ofstream out_data;

	int istep, iroot;
	double gsen, kien;
	vector<int> atn, sl;
	vector<double> enen, ff;
	vector<double> xxx, yyy, zzz;
	vector<double> atmass;
	string outpathfile;
	// read Gaussian 09.
	readg09log geord;
	geord.g09logpathfile = loginfile;
	geord.g09_set();

	gsen = geord.getGroundStateEnergy(); // ground state energy.
	geord.getExcitationEnergy(sl, enen, ff); // excited state energy.
	// read step
	in_data.open("step.in");
	in_data >> istep;
	in_data.close();
	// read root
	in_data.open("root.in");
	in_data >> iroot;
	in_data.close();
	// read velocity and mass.
	{
		int num1;
		double num2, num3, num4;
		string vvpathfile;

		vvpathfile = "velocity.in";
		cout << "read " << vvpathfile << "\n";
		in_data.open(vvpathfile.c_str());
		for (int i = 0; i <= natoms - 1; i++)
		{
			in_data >> num1 >> num2 >> num3 >> num4;
			atn.push_back(num1);
			xxx.push_back(num2);
			yyy.push_back(num3);
			zzz.push_back(num4);
		}
		in_data.close();

		for (int i = 0; i <= natoms - 1; i++)
		{
			atmass.push_back(getatmass(inttostring(atn.at(i)))*CON_AU2MASS);
		}
	}
	// calculate the kinetic energy
	kien = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		kien += 0.5*atmass.at(i)*xxx.at(i)*xxx.at(i);
		kien += 0.5*atmass.at(i)*yyy.at(i)*yyy.at(i);
		kien += 0.5*atmass.at(i)*zzz.at(i)*zzz.at(i);
	}
	// output data
	outpathfile = "gpv_en.txt";

	cout << "write " << outpathfile << "\n";
	out_data.open(outpathfile.c_str(), ios::app);
	out_data << showpoint << fixed;
	out_data << setprecision(8);
	out_data << scientific;
	out_data << "step" << istep;
	out_data << setw(20) << gsen;
	for (int i = 0; i <= nstates - 1; i++)
	{
		out_data << setw(20) << gsen + enen.at(i) / CON_AU2EV;
	}
	if (iroot != 0)
	{
		out_data << setw(20) << gsen + enen.at(iroot - 1) / CON_AU2EV;
		out_data << setw(20) << kien;
		out_data << setw(20) << gsen + enen.at(iroot - 1) / CON_AU2EV + kien;
	}
	else
	{
		out_data << setw(20) << gsen;
		out_data << setw(20) << kien;
		out_data << setw(20) << gsen + kien;
	}

	out_data << endl;
	out_data.close();
	// output the total energy for the 0th step
	if (istep == 0)
	{
		outpathfile = "etot.in";

		cout << "write " << outpathfile << endl;
		out_data.open(outpathfile.c_str());
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << scientific;
		out_data << setw(20) << gsen + enen.at(iroot - 1) / CON_AU2EV + kien << endl;
		out_data.close();
	}
	if (kien == 0)
	{
		outpathfile = "ERROR.MSG";

		cout << "write " << outpathfile << endl;
		out_data.open(outpathfile.c_str());
		out_data << "ERROR" << endl;
		out_data << "Kinetic Energy is Zero" << endl;
		out_data.close();
	}

	atn.clear();
	sl.clear();
	enen.clear();
	ff.clear();
	xxx.clear();
	yyy.clear();
	zzz.clear();
	atmass.clear();
}

#endif
