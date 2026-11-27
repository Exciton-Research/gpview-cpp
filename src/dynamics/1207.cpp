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
compute the coefficients for solving ODE.
At time t+delta/2.0.
by Tian
******************************************************************************/
void gpv_1207(string logoldfile, string lognewfile, double dt, int option)
{
	ifstream in_data;
	ofstream out_data;
	// read data of CI overlap.
	int nstates, natoms;
	double dtau;
	double gsenold; // ground state energy
	double gsennew; // ground state energy
	vector<int> stold;
	vector<int> atn;
	vector<double> enold;
	vector<double> ffold;
	vector<int> stnew;
	vector<double> ennew;
	vector<double> ffnew;
	// read data from the logfiles.
	dtau = dt / CON_AU2FS;
	readg09log tpoldlog;
	readg09log tpnewlog;

	tpoldlog.g09logpathfile = logoldfile;
	tpoldlog.g09_set();
	natoms = tpoldlog.getNumberofAtoms();
	nstates = tpoldlog.getNumberofExcitedStates();
	gsenold = tpoldlog.getGroundStateEnergy();
	enold.push_back(gsenold);
	tpoldlog.getExcitationEnergy(stold, enold, ffold);
	for (int i = 0; i <= nstates - 1; i++)
	{
		enold.at(i) /= CON_AU2EV;
		enold.at(i) += gsenold;
	}
	// during the running of MD, the number of states always keeps the same.
	tpnewlog.g09logpathfile = lognewfile;
	tpnewlog.g09_set();
	gsennew = tpnewlog.getGroundStateEnergy();
	ennew.push_back(gsennew);
	tpnewlog.getExcitationEnergy(stnew, ennew, ffnew);
	for (int i = 0; i <= nstates - 1; i++)
	{
		ennew.at(i) /= CON_AU2EV;
		ennew.at(i) += gsennew;
	}

	stold.clear();
	stnew.clear();
	ffold.clear();
	ffnew.clear();
	// read the CI overlap.
	gsl_matrix * tmpmt = gsl_matrix_alloc(nstates + 1, nstates + 1);
	gsl_matrix_set_zero(tmpmt);
	{
		int i, j;
		double num1;
		string cipath;

		cipath = "cioverlap.tmp";
		cout << "read " << cipath << "\n";
		in_data.open(cipath.c_str());
		if (!in_data.is_open())
		{
			cout << cipath << " doesn't exist!" << endl;
		}
		for (i = 0; i <= nstates; i++)
		{
			for (j = 0; j <= nstates; j++)
			{
				in_data >> num1;
				gsl_matrix_set(tmpmt, i, j, num1);
			}
		}
		in_data.close();
	}
	// calculate and output the coefficients.	
	{
		double num1, num2, num3, num4, num5;
		string outpath;
		string tmppath;
		int istep;
		gsl_matrix * outmt = gsl_matrix_alloc(nstates + 1, nstates + 1);
		gsl_matrix_set_zero(outmt);
		/*
		for(int i = 0; i <= nstates; i++ )
		{
			for(int j = 0; j <= nstates; j++ )
			{
				if( i == j )
				{
					if( i == 0 && j == 0 )
					{
					//	num1 = 0.5*(gsenold + gsennew);
						num1 = gsennew;
						gsl_matrix_set(outmt, i, i, num1);
					}
					else
					{
					//	num1 = 0.5*(enold.at(i-1)+ennew.at(i-1));
						num1 = ennew.at(i-1);
						gsl_matrix_set(outmt, i, i, num1);
					}
				}
				else
				{
					num1 = gsl_matrix_get(tmpmt, i, j);
					num2 = gsl_matrix_get(tmpmt, j, i);
					num3 = 0.5*(num1-num2)/dtau;
					gsl_matrix_set(outmt, i, j, num3);
				}
			}
		}
		*/
		for (int i = 0; i <= nstates; i++)
		{
			for (int j = 0; j <= i; j++)
			{
				if (i == j)
				{
					if (i == 0 && j == 0)
					{
						num1 = gsennew;
						gsl_matrix_set(outmt, i, i, num1);
					}
					else
					{
						num1 = ennew.at(i - 1);
						gsl_matrix_set(outmt, i, i, num1);
					}
				}
				else
				{
					num1 = gsl_matrix_get(tmpmt, i, j);
					num2 = gsl_matrix_get(tmpmt, j, i);
					num3 = 0.0;
					switch (option) 
					{
						case 1:
						{
							// track sign of nact
							num4 = gsl_matrix_get(tmpmt, i, i);
							num5 = gsl_matrix_get(tmpmt, j, j);
							if (num4*num5 < 0)
							{
								num3 = 0.5*abs(num1 + num2) / dtau;
							}
							else
							{
								num3 = 0.5*abs(num1 - num2) / dtau;
							}
							break;
						}
						case 2:
						{
							// track sign of nact
							// use absolute values
							num3 = 0.5*(abs(num1) + abs(num2)) / dtau;
							break;
						}
						default:
						{
							// following equation in paper.
							// finite difference method.
							num3 = -0.5*(num1 - num2) / dtau;
							break;
						}

					}
					gsl_matrix_set(outmt, i, j, -num3);
					gsl_matrix_set(outmt, j, i, num3);
				}
			}
		}
		// output tmp file
		outpath = "eqncoe.tmp";
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << scientific;
		for (int i = 0; i <= nstates; i++)
		{
			for (int j = 0; j <= nstates; j++)
			{
				out_data << setw(20) << gsl_matrix_get(outmt, i, j);
			}
			out_data << "\n";
		}
		out_data.close();
		// read step 
		tmppath = "step.in";
		in_data.open(tmppath.c_str());
		in_data >> istep;
		in_data.close();
		// output file
		outpath = "gpv_nact.txt";
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str(), ios::app);
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << scientific;
		out_data << setw(5) << istep << endl;
		for (int i = 0; i <= nstates; i++)
		{
			for (int j = 0; j <= nstates; j++)
			{
				out_data << setw(20) << gsl_matrix_get(outmt, i, j);
			}
			out_data << endl;
		}
		out_data.close();
		// output file
		outpath = "gpv_nact_plot.txt";
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str(), ios::app);
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << scientific;
		out_data << setw(5) << istep;
		for (int i = 0; i <= nstates; i++)
		{
			for (int j = 0; j <= nstates; j++)
			{
				out_data << setw(20) << gsl_matrix_get(outmt, i, j);
			}
		}
		out_data << endl;
		out_data.close();

		gsl_matrix_free(outmt);
	}

	gsl_matrix_free(tmpmt);
	ennew.clear();
	enold.clear();
}

#endif
