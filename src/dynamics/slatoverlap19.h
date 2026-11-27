/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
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
