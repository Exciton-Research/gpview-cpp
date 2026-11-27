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
#include "createg09gjf.h"

using namespace std;
/******************************************************************************
set up the parameters
by Tian
******************************************************************************/
void create_g09_gjf::setup()
{
	gjfpathfile = path;
	gjfpathfile.append("/");
	gjfpathfile.append(file);
	gjfpathfile.append(".gjf");
	// set up cpu and memory.
	{
		vector<int> cpumem;

		getmachine(node, cpumem);
		cpu = cpumem.at(0);
		mem = cpumem.at(1);

		cpumem.clear();
	}

}
/******************************************************************************
generate the gjf file for optimization
by Tian
******************************************************************************/
void create_g09_gjf::gjfopt()
{
	ifstream in_data;
	ofstream out_data;

	int natoms;

	natoms = atn.size();
	cout << "write " << gjfpathfile << "\n";
	out_data.open(gjfpathfile.c_str());
	out_data << "%chk=" << rwfchkfile << ".chk\n";
	out_data << "%mem=" << mem << "gb\n";
	out_data << "%nprocshared=" << cpu << "\n";

	out_data << "#p opt ";
	out_data << thry;
	out_data << " ";
	out_data << basischo;
	out_data << "\n";

	out_data << "\n";
	out_data << file << "\n";
	out_data << "\n";
	out_data << charge << " " << multiplicity << "\n";
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << setw(3) << atn.at(i);
		out_data << setw(20) << gsl_matrix_get(rr, i, 0);
		out_data << setw(20) << gsl_matrix_get(rr, i, 1);
		out_data << setw(20) << gsl_matrix_get(rr, i, 2);
		out_data << "\n";
	}
	out_data << "\n";
	out_data.close();
}
/******************************************************************************
generate the gjf file for dft.
by Tian
******************************************************************************/
void create_g09_gjf::gjfdft()
{
	ifstream in_data;
	ofstream out_data;

	int natoms;
	string tmpgjfpathfile;

	tmpgjfpathfile = path;
	tmpgjfpathfile.append("/");
	tmpgjfpathfile.append(file);
	tmpgjfpathfile.append("-gs.gjf");
	natoms = atn.size();
	cout << "write " << tmpgjfpathfile << "\n";
	out_data.open(tmpgjfpathfile.c_str());
	out_data << "%chk=" << rwfchkfile << ".chk\n";
	out_data << "%rwf=" << rwfchkfile << "-gs.rwf\n";
	out_data << "%save\n";
	out_data << "%mem=" << mem << "gb\n";
	out_data << "%nprocshared=" << cpu << "\n";

	out_data << "#p ";
	out_data << thry;
	out_data << " ";
	out_data << basischo;
	//	out_data << " Nosymm force\n";
	out_data << " scf=qc Nosymm force\n";

	out_data << "\n";
	out_data << file << "\n";
	out_data << "\n";
	out_data << charge << " " << multiplicity << "\n";
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << setw(3) << atn.at(i);
		out_data << setw(20) << gsl_matrix_get(rr, i, 0);
		out_data << setw(20) << gsl_matrix_get(rr, i, 1);
		out_data << setw(20) << gsl_matrix_get(rr, i, 2);
		out_data << "\n";
	}
	out_data << "\n";
	out_data.close();
}
/******************************************************************************
generate the gjf file for tddft.
by Tian
nstates -- number of states;
root -- the state interested;
******************************************************************************/
void create_g09_gjf::gjftddft(int nstates, int root)
{
	ifstream in_data;
	ofstream out_data;

	if (root == 0)
	{
		cout << "root = 0, it will be reset to root = 1" << endl;
		root = 1;
	}
	// output
	{
		int natoms;

		natoms = atn.size();
		cout << "write " << gjfpathfile << "\n";
		out_data.open(gjfpathfile.c_str());
		out_data << "%chk=" << rwfchkfile << ".chk\n";
		out_data << "%rwf=" << rwfchkfile << ".rwf\n";
		out_data << "%save\n";
		out_data << "%mem=" << mem << "gb\n";
		out_data << "%nprocshared=" << cpu << "\n";

		out_data << "#p td=(nstates=" << nstates << ",root=" << root << ") ";
		out_data << thry;
		out_data << " ";
		out_data << basischo;
		//	out_data << " Nosymm force iop(9/44=2,9/76=2000)\n";
		//	out_data << " Nosymm force iop(9/40=20) pop=full\n";
		out_data << " Nosymm force scf=qc iop(9/40=20) pop=full\n";
		//	out_data << " Nosymm force scf=(tight,maxcycle=10000) iop(9/40=20) pop=full\n";

		out_data << "\n";
		out_data << file << "\n";
		out_data << "\n";
		out_data << charge << " " << multiplicity << "\n";
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << showpoint << fixed;
			out_data << setprecision(8);
			out_data << setw(3) << atn.at(i);
			out_data << setw(20) << gsl_matrix_get(rr, i, 0);
			out_data << setw(20) << gsl_matrix_get(rr, i, 1);
			out_data << setw(20) << gsl_matrix_get(rr, i, 2);
			out_data << "\n";
		}
		out_data << "\n";
		out_data.close();
	}
}
/******************************************************************************
generate the gjf file for optimization and frequency calculations.
by Tian
******************************************************************************/
void create_g09_gjf::gjfoptfreq()
{
	ifstream in_data;
	ofstream out_data;

	{
		int natoms;

		natoms = atn.size();
		cout << "write " << gjfpathfile << "\n";
		out_data.open(gjfpathfile.c_str());
		out_data << "%chk=" << rwfchkfile << ".chk\n";
		out_data << "%rwf=" << rwfchkfile << ".rwf\n";
		out_data << "%save\n";
		out_data << "%mem=" << mem << "gb\n";
		out_data << "%nprocshared=" << cpu << "\n";

		out_data << "#p opt freq ";
		out_data << thry;
		out_data << " ";
		out_data << basischo;
		out_data << "\n";

		out_data << "\n";
		out_data << file << "\n";
		out_data << "\n";
		out_data << charge << " " << multiplicity << "\n";
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << showpoint << fixed;
			out_data << setprecision(8);
			out_data << setw(3) << atn.at(i);
			out_data << setw(20) << gsl_matrix_get(rr, i, 0);
			out_data << setw(20) << gsl_matrix_get(rr, i, 1);
			out_data << setw(20) << gsl_matrix_get(rr, i, 2);
			out_data << "\n";
		}
		out_data << "\n";
		out_data.close();
	}
}
/******************************************************************************
generate the gjf file for overlap matrix
by Tian
******************************************************************************/
void create_g09_gjf::gjfoverlap()
{
	ifstream in_data;
	ofstream out_data;

	{
		int i;
		int natoms;

		natoms = atn.size();
		cout << "natoms " << natoms << "\n";
		cout << "write " << gjfpathfile << "\n";
		out_data.open(gjfpathfile.c_str());
		//	out_data << "%kjob l302\n";
		out_data << "%chk=" << rwfchkfile << ".chk\n";
		out_data << "%rwf=" << rwfchkfile << ".rwf\n";
		out_data << "%save\n";
		out_data << "%mem=" << mem << "gb\n";
		out_data << "%nprocshared=" << cpu << "\n";

		//	out_data << "#p Geom=NoTest ";
		out_data << "#p HF/";
		out_data << basischo;
		out_data << " Nosymm iop(2/12=3,3/33=1) guess=only pop=full\n";

		out_data << "\n";
		out_data << file << "\n";
		out_data << "\n";
		out_data << charge << " " << multiplicity << "\n";
		for (i = 0; i <= natoms - 1; i++)
		{
			out_data << showpoint << fixed;
			out_data << setprecision(8);
			out_data << setw(3) << atn.at(i);
			out_data << setw(20) << gsl_matrix_get(rr, i, 0);
			out_data << setw(20) << gsl_matrix_get(rr, i, 1);
			out_data << setw(20) << gsl_matrix_get(rr, i, 2);
			out_data << "\n";
		}
		out_data << "\n";
		out_data.close();
	}
}
/******************************************************************************
generate the gjf file for casscf.
by Tian
nroot -- the number of states. nroot = 1 for ground state.
******************************************************************************/
void create_g09_gjf::gjfcasscf(int nroot, int ne, int no)
{
	ifstream in_data;
	ofstream out_data;

	{
		int i;
		int natoms;

		natoms = atn.size();
		cout << "write " << gjfpathfile << "\n";
		out_data.open(gjfpathfile.c_str());
		out_data << "%chk=" << rwfchkfile << ".chk\n";
		out_data << "%rwf=" << rwfchkfile << ".rwf\n";
		out_data << "%save\n";
		out_data << "%mem=" << mem << "gb\n";
		out_data << "%nprocshared=" << cpu << "\n";

		out_data << "#p opt=(conical,maxcycle=1) cas("
			<< ne << "," << no << ",nroot=" << nroot << ") ";
		out_data << basischo;
		out_data << " pop=full nosymm\n";

		out_data << "\n";
		out_data << file << "\n";
		out_data << "\n";
		out_data << charge << " " << multiplicity << "\n";
		for (i = 0; i <= natoms - 1; i++)
		{
			out_data << showpoint << fixed;
			out_data << setprecision(8);
			out_data << setw(3) << atn.at(i);
			out_data << setw(20) << gsl_matrix_get(rr, i, 0);
			out_data << setw(20) << gsl_matrix_get(rr, i, 1);
			out_data << setw(20) << gsl_matrix_get(rr, i, 2);
			out_data << "\n";
		}
		out_data << "\n";
		out_data.close();
	}
}

#endif
