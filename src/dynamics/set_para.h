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
#include "header.h"

using namespace std;

double getatmass(string ele); // get the mass of atoms.
int getAtomNumBF(string basischo, string ele); // get the number of basis functions
void getatomrep(string ele, vector<string>& atom); // get representation of atoms
void getmachine(string node, vector<int>& cpumem); // get cpu and mem from node
string convertbasisgg(string a); // convert the basis function type.

#endif
