/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _readgjf_h_
#define _readgjf_h_

#include "header.h"
#include "GenFunc.h"

using namespace std;
/*****************************************************************************
Relate with the gjf file. (G09)
******************************************************************************/
class readgjffile {
private:

public:
	string gjfpathfile; // the full path
	int gjf_set();
	void gjf_0001(vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz);
};

#endif