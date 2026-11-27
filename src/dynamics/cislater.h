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
#ifndef _cislater_h_
#define _cislater_h_
#include "header.h"

using namespace std;
/******************************************************************************
Build the slater determinants.
by Tian
******************************************************************************/
class cislater
{
private:

public:
	// must assign value
	int minorb; // the lowest orbital. = 1 or nfc+1
	int maxorb; // equal to nae or nbe in close shell.
	// functions
	void cislater_0001(vector<int> & slat, int forb, int torb, int spin);
	// build the slater det. CIS or ground state.
	void cislater_0002(vector<int> & slat, int forb, int torb);
	// prepare determinant. 
};
#endif
#endif
