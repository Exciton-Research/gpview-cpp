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
#ifndef _slatoverlap19_h_
#define _slatoverlap19_h_
#include "header.h"

using namespace std;
/******************************************************************************
Let's do the overlap of two slater determinants.
Similar to 0013.h, but use different method.
For closed shell system.
by Tian
12/18/2014
******************************************************************************/
class slatoverlap19
{

private:

public:
	// must assign value
	int nbasis; // the dimension of basis set.
	gsl_matrix * mtSS; // the overlap matrix.
	// functions
	double slatoverlap19_0001(vector<int> & slatbra, vector<int> & slatket);
	// calculate the overlap of two slater dets.
};
#endif
#endif
