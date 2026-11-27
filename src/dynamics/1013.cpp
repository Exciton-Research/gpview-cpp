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
#include "set_para.h"
#include "GenFunc.h"
#include "ReadG09log.h"
#include "createg09gjf.h"

using namespace std;
/******************************************************************************
generate the input file for evaluate overlap integrals.
by Tian
******************************************************************************/
void gpv_1013(string basischo, string thry, string node, string logoldinfile,
	string lognewinfile, string gjfoutfile, string rwfchkfile, int charge, int multiplicity)
{
	ifstream in_data;
	ofstream out_data;

	vector<int> atn;
	// read parameters
	int natoms;
	vector<int> atnold, atnnew;
	vector<double> xxo, yyo, zzo;
	vector<double> xxn, yyn, zzn;
	readg09log geordold, geordnew;

	geordold.g09logpathfile = logoldinfile;
	geordold.g09_set();
	geordnew.g09logpathfile = lognewinfile;
	geordnew.g09_set();

	natoms = geordold.getNumberofAtoms();
	gsl_matrix * rr = gsl_matrix_alloc(2 * natoms, 3);
	gsl_matrix * rrold = gsl_matrix_alloc(natoms, 3);
	gsl_matrix * rrnew = gsl_matrix_alloc(natoms, 3);
	geordold.getCoordinates(0, atnold, xxo, yyo, zzo);
	geordnew.getCoordinates(0, atnnew, xxn, yyn, zzn);
	for (int i = 0; i <= natoms - 1; i++)
	{
		gsl_matrix_set(rrold, i, 0, xxo.at(i));
		gsl_matrix_set(rrold, i, 1, yyo.at(i));
		gsl_matrix_set(rrold, i, 2, zzo.at(i));
		gsl_matrix_set(rrnew, i, 0, xxn.at(i));
		gsl_matrix_set(rrnew, i, 1, yyn.at(i));
		gsl_matrix_set(rrnew, i, 2, zzn.at(i));
	}
	xxo.clear();
	yyo.clear();
	zzo.clear();
	xxn.clear();
	yyn.clear();
	zzn.clear();
	for (int i = 0; i <= natoms - 1; i++)
	{
		atn.push_back(atnold.at(i));
		gsl_matrix_set(rr, i, 0, gsl_matrix_get(rrnew, i, 0));
		gsl_matrix_set(rr, i, 1, gsl_matrix_get(rrnew, i, 1));
		gsl_matrix_set(rr, i, 2, gsl_matrix_get(rrnew, i, 2));
	}
	for (int i = 0; i <= natoms - 1; i++)
	{
		atn.push_back(atnnew.at(i));
		gsl_matrix_set(rr, i + natoms, 0, gsl_matrix_get(rrold, i, 0));
		gsl_matrix_set(rr, i + natoms, 1, gsl_matrix_get(rrold, i, 1));
		gsl_matrix_set(rr, i + natoms, 2, gsl_matrix_get(rrold, i, 2));
	}
	// output gjf file.
	{
		create_g09_gjf tmpg09in;

		tmpg09in.path = gjfoutfile;
		tmpg09in.rwfchkfile = rwfchkfile;
		tmpg09in.node = node;
		tmpg09in.thry = thry;
		tmpg09in.basischo = convertbasisgg(basischo);
		tmpg09in.charge = 2 * charge;
		tmpg09in.multiplicity = multiplicity;
		tmpg09in.atn = atn;
		tmpg09in.rr = rr;
		tmpg09in.setup();

		tmpg09in.gjfoverlap();
	}

	gsl_matrix_free(rr);
	gsl_matrix_free(rrold);
	gsl_matrix_free(rrnew);
	atn.clear();
	atnold.clear();
	atnnew.clear();
}

#endif
