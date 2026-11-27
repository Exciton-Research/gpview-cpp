/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#ifndef _readg09gjf_h_
#define _readg09gjf_h_
#include "header.h"

using namespace std;
/*******************************************************************************
Read the geometry from the gjffile
created by Tian
*******************************************************************************/
class read_g09_gjf
{
private:
	string gjfpathfile;
public:
	// must assign value
	string path;
	string file;
	void setup();
	// functions
	void readgjf(vector<int>& atn, vector<double> &xx, vector<double> &yy, vector<double> &zz);
};
#endif
#endif
