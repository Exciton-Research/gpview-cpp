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
#include "createg09gjf.h"
#include "1000.h"

using namespace std;
/******************************************************************************
Temprary file for initial conditions.
This function is used to read .dat file from Dr. Likai Du and Dr. Zhenggang Lan
Then, it will write the gjf file and velocity file.
created by Tian
******************************************************************************/
void gpv_1106(string basischo, string thry, string node, 
	string rrinfile, string gjfoutfile, string vvinfile, string rwfchkfile,
	int maxtraj, int nstates, int root, int charge, int multiplicity)
{
	ifstream in_data;
	ofstream out_data;

	string tmprrin, tmpvvin;
	int natoms;
	//	read natoms
	tmprrin = rrinfile;
	in_data.open(tmprrin.c_str());
	in_data >> natoms;
	in_data.close();

	tmpvvin = vvinfile;
	// read all rr and vv.
	gsl_matrix* rra = gsl_matrix_alloc(maxtraj*natoms, 3);
	gsl_matrix* vva = gsl_matrix_alloc(maxtraj*natoms, 3);
	string atmm;
	string getsome;
	double xxx, yyy, zzz;
	vector<int> atna;
	vector<string> syatm;

	in_data.open(tmprrin.c_str());
	for (int i = 0; i <= maxtraj - 1; i++)
	{
		in_data >> getsome >> getsome >> getsome;
		for (int j = 0; j <= natoms - 1; j++)
		{
			in_data >> atmm >> xxx >> yyy >> zzz;
			getatomrep(atmm, syatm);
			atna.push_back(stringtoint(syatm.at(0)));
			gsl_matrix_set(rra, i*natoms + j, 0, xxx);
			gsl_matrix_set(rra, i*natoms + j, 1, yyy);
			gsl_matrix_set(rra, i*natoms + j, 2, zzz);
		}
	}
	in_data.close();

	in_data.open(tmpvvin.c_str());
	for (int i = 0; i <= maxtraj - 1; i++)
	{
		in_data >> getsome >> getsome >> getsome;
		for (int j = 0; j <= natoms - 1; j++)
		{
			in_data >> atmm >> xxx >> yyy >> zzz;
			gsl_matrix_set(vva, i*natoms + j, 0, xxx);
			gsl_matrix_set(vva, i*natoms + j, 1, yyy);
			gsl_matrix_set(vva, i*natoms + j, 2, zzz);
		}
	}
	in_data.close();
	// write the gjf and velocity files.
	for (int i = 0; i <= maxtraj - 1; i++)
	{
		vector<int> atn;
		gsl_matrix* tmprr = gsl_matrix_alloc(natoms, 3);
		gsl_matrix* tmpvv = gsl_matrix_alloc(natoms, 3);
		string tmpoutpath, tmpvout;
		// assign atn tmprr tmpvv
		for (int j = 0; j <= natoms - 1; j++)
		{
			atn.push_back(atna.at(i*natoms + j));
			gsl_matrix_set(tmprr, j, 0, gsl_matrix_get(rra, i*natoms + j, 0)*CON_AU_LEN);
			gsl_matrix_set(tmprr, j, 1, gsl_matrix_get(rra, i*natoms + j, 1)*CON_AU_LEN);
			gsl_matrix_set(tmprr, j, 2, gsl_matrix_get(rra, i*natoms + j, 2)*CON_AU_LEN);
			//	gsl_matrix_set(tmprr, j, 0, gsl_matrix_get(rra, i*natoms+j, 0));
			//	gsl_matrix_set(tmprr, j, 1, gsl_matrix_get(rra, i*natoms+j, 1));
			//	gsl_matrix_set(tmprr, j, 2, gsl_matrix_get(rra, i*natoms+j, 2));
			gsl_matrix_set(tmpvv, j, 0, gsl_matrix_get(vva, i*natoms + j, 0));
			gsl_matrix_set(tmpvv, j, 1, gsl_matrix_get(vva, i*natoms + j, 1));
			gsl_matrix_set(tmpvv, j, 2, gsl_matrix_get(vva, i*natoms + j, 2));
		}
		// write gjf file
		create_g09_gjf tmpg09in;
		tmpoutpath = "path";
		tmpoutpath.append(inttostring(i + 1));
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
	}
	gsl_matrix_free(rra);
	gsl_matrix_free(vva);
}

#endif
