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
#ifndef _gpvrang_h_
#define _gpvrang_h_
#include "header.h"

using namespace std;
/******************************************************************************
Generate the random number.
by Tian
******************************************************************************/
class gpvrang
{

private:
	const gsl_rng_type * Tenv; // environment variables.
	gsl_rng * rbase;
public:
	// must assign value
	int rangenv; // the choice environment variable.
	unsigned long seed; // seed.
	void gpvrang_set(); // setup
	void gpvrang_free(); // free the base.
	// functions
	void gpvrang_0001(vector<double> &randnum, int n, double sigma); // Gaussian distribution.
	void gpvrang_0002(vector<double> &randnum, int n); // Uniform distribution. [0,1)
	void gpvrang_0003(vector<double>& randnum, int n); // Uniform distribution (0,1)
};
#endif
#endif
