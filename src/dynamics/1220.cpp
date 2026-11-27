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
#include "gpvodeiv2.h"
#include "1000.h"

using namespace std;
/******************************************************************************
Propagate wavepacket.
by Tian
******************************************************************************/
void gpv_1220(string logfile, int stepcho, double eps_abs, double eps_rel,
	double dt, double hh, double t_max, int maxstep, double rejsp, double rejkicoe)
{
	ifstream in_data;
	ofstream out_data;

	int odedim, nstates, istate, natoms;
	int nsubsteps;
	double dtau, t_maxau, hhau;
	// convert to atomic unit.
	dtau = dt / CON_AU2FS;
	t_maxau = t_max / CON_AU2FS;
	hhau = hh / CON_AU2FS;
	nsubsteps = doubletoint(t_max / dt);
	// get step
	int istep;
	{
		string tmppath;
		tmppath = "step.in";
		in_data.open(tmppath.c_str());
		in_data >> istep;
		in_data.close();
	}
	// get root
	{
		string tmppath;
		int istate2;

		tmppath = "root.in";
		in_data.open(tmppath.c_str());
		in_data >> istate >> istate2;
		in_data.close();
		// output
		tmppath = "gpv_root_check.txt";
		out_data.open(tmppath.c_str(), ios::app);
		out_data << setw(8) << istep;
		out_data << setw(8) << istate << setw(8) << istate2 << "\n";
		out_data.close();
	}
	// read number of state from the g09 log files.
	{
		readg09log tmplogpathfile;

		tmplogpathfile.g09logpathfile = logfile;
		tmplogpathfile.g09_set();
		natoms = tmplogpathfile.getNumberofAtoms();
		nstates = tmplogpathfile.getNumberofExcitedStates();
		odedim = 2 * (nstates + 1); // ODE dimesion.
	}
	// read potential energy and kinetic energy.
	vector<double> ennew, enold, eneff;
	double kiold, kinew, kieff;
	{
		double num1;
		string tmppath;
		string lbsome, getsome;

		tmppath = "gpv_en.txt";
		cout << "read " << tmppath << endl;
		// read energy of current step.
		lbsome = "step";
		lbsome.append(inttostring(istep));
		in_data.open(tmppath.c_str());
		num1 = 0;
		do
		{
			in_data >> getsome;
			if (!in_data.good()) break;
		} while (getsome != lbsome);
		for (int i = 0; i <= nstates; i++)
		{
			in_data >> num1;
			ennew.push_back(num1);
		}
		in_data >> num1; // the current state energy.
		in_data >> num1;
		kinew = num1;
		if (kinew == 0)
		{
			cout << "error: kinetic enegy zero" << endl;
		}
		in_data.close();
		// read energy of previous step.
		lbsome = "step";
		lbsome.append(inttostring(istep - 1));
		in_data.open(tmppath.c_str());
		num1 = 0;
		do
		{
			in_data >> getsome;
			if (!in_data.good()) break;
		} while (getsome != lbsome);
		for (int i = 0; i <= nstates; i++)
		{
			in_data >> num1;
			enold.push_back(num1);
		}
		in_data >> num1; // the current state energy.
		in_data >> num1;
		kiold = num1;
		if (kiold == 0)
		{
			cout << "error: kinetic enegy zero" << endl;
		}
		in_data.close();
	}
	// get the non-adiabatic coupling terms.
	// get the coefficient for solve TDSE.
	gsl_matrix* parmtnew = gsl_matrix_alloc(odedim / 2, odedim / 2);
	gsl_matrix* parmtold = gsl_matrix_alloc(odedim / 2, odedim / 2);
	gsl_matrix* parmteff = gsl_matrix_alloc(odedim / 2, odedim / 2);
	gsl_matrix_set_zero(parmtnew);
	gsl_matrix_set_zero(parmtold);
	gsl_matrix_set_zero(parmteff);

	vector<double> ini_y;
	{
		double getsome, num1, num2, num3;
		string parpath;

		parpath = "eqncoe-new.tmp";
		cout << "read " << parpath << "\n";
		in_data.open(parpath.c_str());
		for (int i = 0; i <= odedim / 2 - 1; i++)
		{
			for (int j = 0; j <= odedim / 2 - 1; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(parmtnew, i, j, getsome);
				gsl_matrix_set(parmtold, i, j, getsome);
			}
		}
		in_data.close();

		if (istep >= 2)
		{
			parpath = "eqncoe-old.tmp";
			cout << "read " << parpath << "\n";
			in_data.open(parpath.c_str());
			for (int i = 0; i <= odedim / 2 - 1; i++)
			{
				for (int j = 0; j <= odedim / 2 - 1; j++)
				{
					in_data >> getsome;
					gsl_matrix_set(parmtold, i, j, getsome);
				}
			}
			in_data.close();
		}
	}
	// get the initial condition.
	{
		double getsome;
		string yypath;

		yypath = "yy.in";
		cout << "read " << yypath << "\n";
		in_data.open(yypath.c_str());
		for (int i = 0; i <= odedim - 1; i++)
		{
			in_data >> getsome;
			ini_y.push_back(getsome);
		}
		in_data.close();
	}
	// set up and run solver for the ode.
	vector<double> calprob;

	for (int j = 0; j <= nstates; j++)
	{
		calprob.push_back(0.0);
	}
	for (int i = 0; i <= nsubsteps - 1; i++)
	{
		double num1, num2, num3, num4, num5;
		// effective NACT.
		for (int j = 0; j <= nstates; j++)
		{
			for (int k = 0; k <= nstates; k++)
			{
				num1 = gsl_matrix_get(parmtold, j, k);
				num2 = gsl_matrix_get(parmtnew, j, k);
				num3 = (num1 + num2) / 2.0 + inttodouble(i + 1)*(num2 - num1) / inttodouble(nsubsteps);
				//	if (num3 >= 1.0/t_maxau)
				//	{
				//		num3 = 1.0/t_maxau;
				//	}
				//	if ( j == k)
				//	{
				//		num3 = 0.0;
				//	}
				gsl_matrix_set(parmteff, j, k, num3);
			}
		}
		// effective kinetic energy.
		kieff = kiold + inttodouble(i + 1)*(kinew - kiold) / inttodouble(nsubsteps);
		// effective potential energy.
		eneff.clear();
		for (int j = 0; j <= nstates; j++)
		{
			num1 = enold.at(j);
			num2 = ennew.at(j);
			num3 = num1 + inttodouble(i + 1)*(num2 - num1) / inttodouble(nsubsteps);
			eneff.push_back(num3);
			gsl_matrix_set(parmteff, j, j, num3); // this setting of diagonal elements is more accurate.
		}
		// solving ODE
		gpvodeiv2 tmpode;
		tmpode.odedim = odedim;
		tmpode.stepcho = stepcho;
		tmpode.eps_abs = eps_abs;
		tmpode.eps_rel = eps_rel;
		tmpode.t_min = 0.0;
		tmpode.t_max = dtau;
		tmpode.delta_t = dtau;
		tmpode.hh = hhau;
		tmpode.odeparams = parmteff;
		tmpode.setup();
		tmpode.SolveODE01(ini_y);
		// Check Total Populations.
		out_data.open("gpv_check_1220.txt", ios::app);
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << setw(5) << istep;
		for (int j = 0; j <= nstates; j++)
		{
			for (int k = 0; k <= nstates; k++)
			{
				out_data << setw(20) << gsl_matrix_get(parmteff, j, k);
			}
		}
		out_data << setw(20) << kieff;
		for (int j = 0; j <= nstates; j++)
		{
			out_data << setw(20) << eneff.at(j);
		}
		// Total population before decoherence correction.
		for (int j = 0; j <= nstates; j++)
		{
			num1 = ini_y.at(j)*ini_y.at(j) + ini_y.at(j + odedim / 2)*ini_y.at(j + odedim / 2);
			out_data << setw(20) << num1;
		}
		num1 = 0.0;
		for (int j = 0; j <= nstates; j++)
		{
			num1 += ini_y.at(j)*ini_y.at(j) + ini_y.at(j + odedim / 2)*ini_y.at(j + odedim / 2);
		}
		out_data << setw(20) << num1;
		// decoherence correction.
		num1 = 0.0;
		num2 = 0.0;
		num3 = 0.0;
		for (int j = 0; j <= nstates; j++)
		{
			if (j != istate)
			{
				num1 = (1.0 + 0.1 / kieff) / abs(eneff.at(j) - eneff.at(istate));
				out_data << setw(20) << 1.0 + 0.1 / kieff;
				out_data << setw(20) << num1;
				out_data << setw(20) << exp(-dtau / num1);
				ini_y.at(j) = ini_y.at(j)*exp(-dtau / num1);
				ini_y.at(j + odedim / 2) = ini_y.at(j + odedim / 2)*exp(-dtau / num1);
				num3 = ini_y.at(j)*ini_y.at(j) + ini_y.at(j + odedim / 2)*ini_y.at(j + odedim / 2);
				num2 += num3;
			}
		}
		num1 = ini_y.at(istate)*ini_y.at(istate) + ini_y.at(istate + odedim / 2)*ini_y.at(istate + odedim / 2);
		out_data << setw(20) << num1 << setw(20) << num2;
		ini_y.at(istate) = ini_y.at(istate)*sqrt((1.0 - num2) / num1);
		ini_y.at(istate + odedim / 2) = ini_y.at(istate + odedim / 2)*sqrt((1.0 - num2) / num1);
		// Total population after correction.
		for (int j = 0; j <= nstates; j++)
		{
			num1 = ini_y.at(j)*ini_y.at(j) + ini_y.at(j + odedim / 2)*ini_y.at(j + odedim / 2);
			out_data << setw(20) << num1;
		}
		num1 = 0.0;
		for (int j = 0; j <= nstates; j++)
		{
			num1 += ini_y.at(j)*ini_y.at(j) + ini_y.at(j + odedim / 2)*ini_y.at(j + odedim / 2);
		}
		out_data << setw(20) << num1;
		// calculate the hopping probability.
		for (int j = 0; j <= nstates; j++)
		{
			if (j == istate)
			{
				num5 = 0.0;
			}
			else
			{
				// this one is determined by sigma_ij and sigma_ji
				// since sigma_ij = -sigma_ji
				num1 = gsl_matrix_get(parmteff, istate, j);
				num2 = ini_y.at(istate)*ini_y.at(j) + ini_y.at(istate + odedim / 2)*ini_y.at(j + odedim / 2);
				num3 = ini_y.at(istate)*ini_y.at(istate) + ini_y.at(istate + odedim / 2)*ini_y.at(istate + odedim / 2);
				num4 = 2.0*num2 / num3;
				num5 = num4*num1*dtau;
			}
			calprob.at(j) += num5;
			out_data << setw(20) << calprob.at(j);
		}
		out_data << endl;
		out_data.close();
	}
	// output the population.
	{
		string yypath;
		// output the coefficients for next step.
		yypath = "yy.in";
		cout << "write " << yypath << "\n";
		out_data.open(yypath.c_str());
		out_data << showpoint << fixed;
		out_data << setprecision(10);
		for (int i = 0; i <= odedim - 1; i++)
		{
			out_data << scientific;
			out_data << setw(20) << ini_y.at(i);
		}
		out_data << endl;
		out_data.close();
		// output the coefficients for analysis.
		yypath = "gpv_popu.txt";
		cout << "write " << yypath << "\n";
		out_data.open(yypath.c_str(), ios::app);
		out_data << showpoint << fixed;
		out_data << setprecision(10);
		out_data << scientific;
		out_data << setw(8) << istep;
		for (int i = 0; i <= nstates; i++)
		{
			out_data << setw(20) << ini_y.at(i)*ini_y.at(i) + ini_y.at(i + nstates + 1)*ini_y.at(i + nstates + 1);
		}
		out_data << endl;
		out_data.close();
	}
	// determinant whether hopping occurs.
	vector<double> randprob;
	{
		int n;
		double num1, num2, getsome;
		string outpath;
		string tmppathfile;
		vector<double> tmpprob, tmpprob2;
		// read random probabilities.
		string tmppath;
		tmppath = "randprob.in";
		in_data.open(tmppath.c_str());
		for (int i = 0; i <= maxstep; i++)
		{
			in_data >> getsome;
			randprob.push_back(getsome);
		}
		in_data.close();
		// calculate the sum of probability.
		for (int j = 0; j <= nstates; j++)
		{
			num1 = calprob.at(j);
			if (num1 >= 0)
			{
				tmpprob.push_back(num1);
			}
			else
			{
				tmpprob.push_back(0.0);
			}
		}
		getsome = 0.0;
		for (int j = 0; j <= nstates; j++)
		{
			getsome += tmpprob.at(j);
			tmpprob2.push_back(getsome);
		}
		n = -1;
		num2 = randprob.at(istep - 1);
		for (int j = 0; j <= nstates; j++)
		{
			if (num2 < tmpprob2.at(j) && j != istate && tmpprob2.at(j) >= rejsp)
				// reject the small probability.
			{
				n = j;
				break;
			}
		}
		// reject hopping up with certain energy.
		// output
		outpath = "gpv_hop_en.txt";
		out_data.open(outpath.c_str(), ios::app);
		out_data << showpoint << fixed;
		out_data << setw(5) << istep;
		out_data << scientific;
		out_data << setprecision(8);
		if (n != -1)
		{
			out_data << setw(20) << ennew.at(n) - ennew.at(istate);
		}
		else
		{
			out_data << setw(20) << ennew.at(istate) - ennew.at(istate);
		}
		out_data << setw(20) << rejkicoe*kinew;
		out_data << endl;
		out_data.close();
		// reject
		if (n != -1)
		{
			if (ennew.at(n) - ennew.at(istate) >= rejkicoe*kinew)
			{
				n = -1;
			}
		}
		// output.
		outpath = "root.in";
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str());
		if (n == -1)
		{
			out_data << setw(8) << istate << setw(8) << istate;
		}
		else
		{
			out_data << setw(8) << istate << setw(8) << n;
		}
		out_data << endl;
		out_data.close();
		// output
		outpath = "gpv_root.txt";
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str(), ios::app);
		out_data << setw(8) << istep;
		if (n == -1)
		{
			out_data << setw(8) << istate << setw(8) << istate;
		}
		else
		{
			out_data << setw(8) << istate << setw(8) << n;
		}
		out_data << endl;
		out_data.close();
		// output the probability and the state.
		tmppathfile = "gpv_prob.txt";
		out_data.open(tmppathfile.c_str(), ios::app);
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << scientific;
		out_data << setw(8) << istep;
		for (int j = 0; j <= calprob.size() - 1; j++)
		{
			out_data << setw(20) << tmpprob.at(j);
		}
		out_data << setw(20) << randprob.at(istep - 1);
		if (n == -1)
		{
			out_data << setw(8) << istate;
		}
		else
		{
			out_data << setw(8) << n;
		}
		out_data << endl;
		out_data.close();

		tmpprob.clear();
		tmpprob2.clear();
	}

	ini_y.clear();
	gsl_matrix_free(parmtnew);
	gsl_matrix_free(parmtold);
	gsl_matrix_free(parmteff);
}

#endif
