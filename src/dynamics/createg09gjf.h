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
#ifndef _createg09gjf_
#define _createg09gjf_
#include "header.h"

using namespace std;
/******************************************************************************
This class is for creating the input file for g09
created by Tian
******************************************************************************/
class create_g09_gjf
{
private:
	string gjfpathfile;
	int cpu;
	int mem;
public:
	// must assign value
	string path; // the path of the file.
	string file; // do not include the extensiion. only the file name.
	string rwfchkfile; // the name of rwf fchk and chk file. no extention, only file name.
	string node; // the name of the node.
	vector<int> atn;
	gsl_matrix * rr;
	string thry;
	string basischo;
	int charge;
	int multiplicity;
	void setup();
	// function
	void gjfopt(); // optimization.
	void gjfdft(); // dft.
	void gjftddft(int nstates, int root); // tddft.
	void gjfoptfreq(); // frequency.
	void gjfoverlap(); // overlap integrals.
	void gjfcasscf(int nroot, int ne, int no); // casscf.
	void gjfuser(string optionfile); // you will have a file store the line on users' command
};
#endif
#endif
