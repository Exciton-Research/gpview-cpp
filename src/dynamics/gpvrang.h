/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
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
