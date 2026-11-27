/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "header.h"

using namespace std;

double getatmass(string ele); // get the mass of atoms.
int getAtomNumBF(string basischo, string ele); // get the number of basis functions
void getatomrep(string ele, vector<string>& atom); // get representation of atoms
void getmachine(string node, vector<int>& cpumem); // get cpu and mem from node
string convertbasisgg(string a); // convert the basis function type.

#endif
