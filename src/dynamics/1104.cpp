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
#include "gpvrang.h"
#include "collectfm.h"
#include "ReadG09log.h"
#include "createg09gjf.h"
#include "1000.h"

using namespace std;
/******************************************************************************
Read Frequency and Normal modes related
Generate the initial geometry and velocity for all trajectories.
Please read relevant materials in
http://www.gaussian.com/g_whitepap/vib.htm
created by Tian
******************************************************************************/
void gpv_1104(string basischo, string thry, string node, string loginfile,
	string freqoutfile, string gjfoutfile, string rwfchkfile, int maxtraj, double ttt,
	int nstates, int root, int charge, int multiplicity, int randcho)
{
	ifstream in_data;
	ofstream out_data;
	// read para from log file
	int natoms, linear, nummodes;
	vector<int> tppara;
	vector<int> atn;
	vector<double> xx, yy, zz;
	vector<double> atmass, tenen;
	vector<double> freq, red_mass;
	readg09log tplog;
	collectfm tpmo;

	tplog.g09logpathfile = loginfile;
	tplog.g09_set();
	natoms = tplog.getNumberofAtoms();

	gsl_matrix * rr = gsl_matrix_alloc(natoms, 3);
	// read atomic number, geometry
	tplog.getCoordinates(0, atn, xx, yy, zz);
	for (int i = 0; i <= natoms - 1; i++)
	{
		gsl_matrix_set(rr, i, 0, xx.at(i));
		gsl_matrix_set(rr, i, 1, yy.at(i));
		gsl_matrix_set(rr, i, 2, zz.at(i));
	}
	// check if the molecule is linear
	tpmo.natoms = natoms;
	tpmo.collfm_set();
	linear = tpmo.collfm_0001(rr);
	nummodes = 3 * natoms - 6 + linear;
	// get frequency and normal modes.
	gsl_matrix * mt_x = gsl_matrix_alloc(natoms, nummodes);
	gsl_matrix * mt_y = gsl_matrix_alloc(natoms, nummodes);
	gsl_matrix * mt_z = gsl_matrix_alloc(natoms, nummodes);
	gsl_matrix * mt_pp = gsl_matrix_alloc(nummodes, maxtraj);
	gsl_matrix * mt_qq = gsl_matrix_alloc(nummodes, maxtraj);

	tplog.getNormalModes(linear, freq, red_mass, mt_x, mt_y, mt_z);
	// frequency cm-1 au
	{
		for (int i = 0; i <= nummodes - 1; i++)
		{
			freq.at(i) = freq.at(i) / CON_AU2CM;
		}
	}
	// get the mass of atoms.
	{
		for (int i = 0; i <= natoms - 1; i++)
		{
			atmass.push_back(getatmass(inttostring(atn.at(i)))*CON_AU2MASS);
		}
	}
	// refer gaussian vibrational analysis webpage.
	// They stores l_cart instead of l_mwc.
	// Therefore, we need to transform them to mass weighted normal modes.
	// calculate the mass weighted normal modes.
	{
		double num1, num2;
		double sum_mm;

		for (int i = 0; i <= nummodes - 1; i++)
		{
			sum_mm = 0.0;
			for (int j = 0; j <= natoms - 1; j++)
			{
				num1 = gsl_matrix_get(mt_x, j, i);
				sum_mm += num1*num1*atmass.at(j);

				num1 = gsl_matrix_get(mt_y, j, i);
				sum_mm += num1*num1*atmass.at(j);

				num1 = gsl_matrix_get(mt_z, j, i);
				sum_mm += num1*num1*atmass.at(j);
			}
			for (int j = 0; j <= natoms - 1; j++)
			{
				num1 = gsl_matrix_get(mt_x, j, i);
				num2 = num1*sqrt(atmass.at(j)) / sqrt(sum_mm);
				gsl_matrix_set(mt_x, j, i, num2);

				num1 = gsl_matrix_get(mt_y, j, i);
				num2 = num1*sqrt(atmass.at(j)) / sqrt(sum_mm);
				gsl_matrix_set(mt_y, j, i, num2);

				num1 = gsl_matrix_get(mt_z, j, i);
				num2 = num1*sqrt(atmass.at(j)) / sqrt(sum_mm);
				gsl_matrix_set(mt_z, j, i, num2);
			}
		}
	}
	// output data for freq calculations.
	{
		string tmppathfile;

		tmppathfile = freqoutfile;

		cout << "write " << tmppathfile << "\n";
		out_data.open(tmppathfile.c_str());
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << scientific;
		out_data << "Natoms= " << natoms << "\n";
		out_data << "Nmodes= " << nummodes << "\n";
		out_data << "\n";
		out_data << "Frequency\n";
		out_data << "\n";
		for (int i = 0; i <= nummodes - 1; i++)
		{
			out_data << setw(20) << freq.at(i);
		}
		out_data << "\n";
		out_data << "\n";
		out_data << "n_modeX\n";
		out_data << "\n";
		for (int i = 0; i <= natoms - 1; i++)
		{
			for (int j = 0; j <= nummodes - 1; j++)
			{
				out_data << setw(20) << gsl_matrix_get(mt_x, i, j);
			}
			out_data << "\n";
		}
		out_data << "\n";
		out_data << "n_modeY\n";
		out_data << "\n";
		for (int i = 0; i <= natoms - 1; i++)
		{
			for (int j = 0; j <= nummodes - 1; j++)
			{
				out_data << setw(20) << gsl_matrix_get(mt_y, i, j);
			}
			out_data << "\n";
		}
		out_data << "\n";
		out_data << "n_modeZ\n";
		out_data << "\n";
		for (int i = 0; i <= natoms - 1; i++)
		{
			for (int j = 0; j <= nummodes - 1; j++)
			{
				out_data << setw(20) << gsl_matrix_get(mt_z, i, j);
			}
			out_data << "\n";
		}
		out_data << "\n";
		out_data.close();
	}
	// generate random numbers
	// based on the canonical Wigner distribution.
	// Temperature is taken into consideration.
	// reference: U. Werner, et al., Chemical Physics, 2008, 349(1-3).
	if (randcho == 1)
	{
		double sigma, alpha;
		gpvrang myrang1, myrang2;
		vector<double> randqq, randpp;

		srand(time(0));

		myrang1.rangenv = 0;
		myrang2.rangenv = 0;
		for (int i = 0; i <= nummodes - 1; i++)
		{
			alpha = tanh(freq.at(i) / CON_KB / ttt / 2.0);
			sigma = 1.0 / sqrt(2.0*alpha);
			myrang1.seed = rand();
			myrang1.gpvrang_set();
			myrang1.gpvrang_0001(randqq, maxtraj, sigma);
			myrang2.seed = rand();
			myrang2.gpvrang_set();
			myrang2.gpvrang_0001(randpp, maxtraj, sigma);
			for (int j = 0; j <= maxtraj - 1; j++)
			{
				gsl_matrix_set(mt_qq, i, j, randqq.at(j) / sqrt(freq.at(i)));
				gsl_matrix_set(mt_pp, i, j, randpp.at(j)*sqrt(freq.at(i)));
			}
			randqq.clear();
			randpp.clear();
		}
		myrang1.gpvrang_free();
		myrang2.gpvrang_free();
	}
	// from another reference???
	// This sampling method still gives a Gaussian distribution.
	if (randcho == 2)
	{
		gpvrang myrang1, myrang2;
		vector<double> randa1, randa2;

		srand(time(0));

		myrang1.rangenv = 0;
		myrang2.rangenv = 0;
		for (int i = 0; i <= nummodes - 1; i++)
		{
			myrang1.seed = rand();
			myrang1.gpvrang_set();
			myrang1.gpvrang_0002(randa1, maxtraj);
			myrang2.seed = rand();
			myrang2.gpvrang_set();
			myrang2.gpvrang_0002(randa2, maxtraj);
			for (int j = 0; j <= maxtraj - 1; j++)
			{
				gsl_matrix_set(mt_qq, i, j, randa1.at(j)*cos(2.0*PI*randa2.at(j)) / sqrt(freq.at(i)));
				gsl_matrix_set(mt_pp, i, j, randa1.at(j)*sin(2.0*PI*randa2.at(j))*sqrt(freq.at(i)));
			}
			randa1.clear();
			randa2.clear();
		}
		myrang1.gpvrang_free();
		myrang2.gpvrang_free();
	}
	// from the third reference.
	// Sampling method in Jade with the first vibrational state.
	// Lan Zhenggang
	if (randcho == 3)
	{
		double sigma, alpha;
		gpvrang myrang1;
		vector<double> randa1;
		double hmi = 0.0; // can be other values.

		srand(time(0));
		myrang1.rangenv = 0;
		for (int i = 0; i <= nummodes - 1; i++)
		{
			myrang1.seed = rand();
			myrang1.gpvrang_set();
			myrang1.gpvrang_0002(randa1, maxtraj);
			for (int j = 0; j <= maxtraj - 1; j++)
			{
				gsl_matrix_set(mt_qq, i, j, sqrt(2.0*hmi + 1.0)*sin(2.0*PI*randa1.at(j)) / sqrt(freq.at(i)));
				gsl_matrix_set(mt_pp, i, j, sqrt(2.0*hmi + 1.0)*cos(2.0*PI*randa1.at(j))*sqrt(freq.at(i)));
			}
			randa1.clear();
		}
		myrang1.gpvrang_free();
	}
	// update geometry for each trajectory.
	{
		double num1, num2, num3;
		double numxx, numyy, numzz;
		double numvx, numvy, numvz;
		vector<double> tmpxx, tmpyy, tmpzz;
		vector<double> tmpvx, tmpvy, tmpvz;
		gsl_matrix * tmprr = gsl_matrix_alloc(natoms, 3);
		gsl_matrix * tmpvv = gsl_matrix_alloc(natoms, 3);

		for (int i = 0; i <= maxtraj - 1; i++)
		{
			for (int j = 0; j <= natoms - 1; j++)
			{
				tmpxx.push_back(gsl_matrix_get(rr, j, 0) / CON_AU_LEN);
				tmpyy.push_back(gsl_matrix_get(rr, j, 1) / CON_AU_LEN);
				tmpzz.push_back(gsl_matrix_get(rr, j, 2) / CON_AU_LEN);
				tmpvx.push_back(0.0);
				tmpvy.push_back(0.0);
				tmpvz.push_back(0.0);
			}
			for (int j = 0; j <= natoms - 1; j++)
			{
				numxx = 0.0;
				numyy = 0.0;
				numzz = 0.0;
				numvx = 0.0;
				numvy = 0.0;
				numvz = 0.0;
				for (int m = 0; m <= nummodes - 1; m++)
				{
					num1 = gsl_matrix_get(mt_x, j, m);
					num2 = gsl_matrix_get(mt_qq, m, i);
					num3 = atmass.at(j);
					numxx += num1*num2 / sqrt(num3);

					num1 = gsl_matrix_get(mt_y, j, m);
					num2 = gsl_matrix_get(mt_qq, m, i);
					num3 = atmass.at(j);
					numyy += num1*num2 / sqrt(num3);

					num1 = gsl_matrix_get(mt_z, j, m);
					num2 = gsl_matrix_get(mt_qq, m, i);
					num3 = atmass.at(j);
					numzz += num1*num2 / sqrt(num3);

					num1 = gsl_matrix_get(mt_x, j, m);
					num2 = gsl_matrix_get(mt_pp, m, i);
					num3 = atmass.at(j);
					numvx += num1*num2 / sqrt(num3);

					num1 = gsl_matrix_get(mt_y, j, m);
					num2 = gsl_matrix_get(mt_pp, m, i);
					num3 = atmass.at(j);
					numvy += num1*num2 / sqrt(num3);

					num1 = gsl_matrix_get(mt_z, j, m);
					num2 = gsl_matrix_get(mt_pp, m, i);
					num3 = atmass.at(j);
					numvz += num1*num2 / sqrt(num3);
				}
				tmpxx.at(j) += numxx;
				tmpyy.at(j) += numyy;
				tmpzz.at(j) += numzz;
				tmpvx.at(j) += numvx;
				tmpvy.at(j) += numvy;
				tmpvz.at(j) += numvz;
			}
			// set up for next step
			for (int j = 0; j <= natoms - 1; j++)
			{
				gsl_matrix_set(tmprr, j, 0, tmpxx.at(j));
				gsl_matrix_set(tmprr, j, 1, tmpyy.at(j));
				gsl_matrix_set(tmprr, j, 2, tmpzz.at(j));
				gsl_matrix_set(tmpvv, j, 0, tmpvx.at(j));
				gsl_matrix_set(tmpvv, j, 1, tmpvy.at(j));
				gsl_matrix_set(tmpvv, j, 2, tmpvz.at(j));
			}
			// rescale velocity.
			{
				double enen;
				moleculecom tmpcos;
				collectfm tmpfm;
				vector<double> rrcm, vvcm;
				gsl_matrix * vvrot = gsl_matrix_alloc(natoms, 3);

				tmpcos.mass = atmass;
				tmpcos.natoms = natoms;
				tmpcos.mocom_set();
				tmpfm.natoms = natoms;
				tmpfm.collfm_set();

				enen = tmpfm.collfm_0006(tmpvv, atmass); // calculate the total energy.
				tmpcos.mocom_0003(tmprr, rrcm); // calculate center of mass coordinate
				tmpfm.collfm_0002(tmprr, rrcm); // move the molecule to center of mass
				tmpcos.mocom_0002(tmpvv, vvcm); // calculate center of mass velocity.
				tmpfm.collfm_0003(tmpvv, vvcm); // get rid of center of mass velocity.
				tmpcos.mocom_0001(tmpvv, tmprr, vvrot); // calculate center of mass rotational velocity.
				tmpfm.collfm_0004(tmpvv, vvrot); // get rid of rotations.
				tmpfm.collfm_0005(tmpvv, atmass, enen); // rescale the velocity to conserve energy.
				cout << "Total energy (before scale): " << enen*CON_AU2EV << " eV.\n";
				tenen.push_back(enen*CON_AU2EV);
				enen = tmpfm.collfm_0006(tmpvv, atmass); // calculate total energy.
				cout << "Total energy (after scale): " << enen*CON_AU2EV << " eV.\n";
				tmpcos.mocom_0002(tmpvv, vvcm); // calculate center of mass velocity.
				enen = tmpfm.collfm_0007(vvcm, atmass); // calculate translational energy.
				cout << "Translation energy (after scale): " << enen*CON_AU2EV << " eV.\n";
				tmpcos.mocom_0001(tmpvv, tmprr, vvrot); // calculate center of mass rotational velocity.
				enen = tmpfm.collfm_0008(vvrot, atmass);// calculate the rotational energy.
				cout << "Rotational energy (after scale): " << enen*CON_AU2EV << " eV.\n";
				gsl_matrix_free(vvrot);
				rrcm.clear();
				vvcm.clear();
			}
			// output velocity.
			{
				string outpathfile;

				outpathfile = "icond/velocity-";
				outpathfile.append(inttostring(i + 1));
				outpathfile.append(".in");
				cout << "write " << outpathfile << endl;
				out_data.open(outpathfile.c_str());
				out_data << fixed << showpoint;
				out_data << setprecision(8);
				out_data << scientific;
				for (int j = 0; j <= natoms - 1; j++)
				{
					out_data << setw(3) << atn.at(j);
					out_data << setw(20) << gsl_matrix_get(tmpvv, j, 0);
					out_data << setw(20) << gsl_matrix_get(tmpvv, j, 1);
					out_data << setw(20) << gsl_matrix_get(tmpvv, j, 2);
					out_data << "\n";
				}
				out_data.close();
			}
			// convert the unit of geometry to A
			for (int j = 0; j <= natoms - 1; j++)
			{
				gsl_matrix_set(tmprr, j, 0, tmpxx.at(j)*CON_AU_LEN);
				gsl_matrix_set(tmprr, j, 1, tmpyy.at(j)*CON_AU_LEN);
				gsl_matrix_set(tmprr, j, 2, tmpzz.at(j)*CON_AU_LEN);
			}
			// output geometry to gjf file.
			{
				create_g09_gjf tmpg09in;
				string tmppath;
				string tmpgjfoutfile;

				tmppath = "icond";
				tmpg09in.path = tmppath;

				tmpgjfoutfile = gjfoutfile;
				tmpgjfoutfile.append("-");
				tmpgjfoutfile.append(inttostring(i + 1));
				tmpg09in.file = tmpgjfoutfile;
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
			}

			tmpxx.clear();
			tmpyy.clear();
			tmpzz.clear();
			tmpvx.clear();
			tmpvy.clear();
			tmpvz.clear();
			gsl_matrix_set_zero(tmprr);
			gsl_matrix_set_zero(tmpvv);
		}// end of i

		gsl_matrix_free(tmprr);
		gsl_matrix_free(tmpvv);
	}
	// write shell script
	{
		string tmpshfile;
		int cpu, mem;
		vector<int> parmachine;

		getmachine(node, parmachine);
		cpu = parmachine.at(0);
		mem = parmachine.at(1);
		parmachine.clear();

		tmpshfile = "icond/gpv_icond.sh";
		cout << "write " << tmpshfile << endl;
		out_data.open(tmpshfile.c_str());
		out_data << "#PBS -S /bin/bash" << endl;
		out_data << "#PBS -j oe" << endl;
		out_data << "#PBS -l nodes=1:ppn=" << cpu << endl;
		out_data << "#PBS -l mem=" << mem << "gb" << endl;
		out_data << "#PBS -q " << node << endl << endl;

		out_data << "cd " << "icond" << endl;
		out_data << "for i in {1.." << maxtraj << "}" << endl;
		out_data << "  do" << endl;
		out_data << "    gfile=$(echo " << "\"" << gjfoutfile << "-\")" << "$i" << "$(echo \".gjf\")" << endl;
		out_data << "    g09 $gfile" << endl;
		out_data << "    rm Gau-*" << endl;
		out_data << "    rm *rwf" << endl;
		out_data << "    rm *chk" << endl;
		out_data << "  done" << endl;
		out_data.close();
	}
	// free memory
	gsl_matrix_free(rr);
	gsl_matrix_free(mt_x);
	gsl_matrix_free(mt_y);
	gsl_matrix_free(mt_z);
	gsl_matrix_free(mt_pp);
	gsl_matrix_free(mt_qq);
	tppara.clear();
	atn.clear();
	atmass.clear();
	freq.clear();
	red_mass.clear();

	return;
}

#endif
