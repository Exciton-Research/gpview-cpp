/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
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
