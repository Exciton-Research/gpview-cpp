/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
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
