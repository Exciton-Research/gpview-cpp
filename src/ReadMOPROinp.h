/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _readmoproinp_h_
#define _readmoproinp_h_

#include "header.h"
#include "GenFunc.h"

using namespace std;
/*****************************************************************************
Relate with the gjf file. (G09)
******************************************************************************/
class readmoproinp {
private:
	int natoms;
public:
	readmoproinp() {};
	~readmoproinp() {};
	void getCoordinates(string filename, vector<int>& atn, vector<double>& xx,
		vector<double>& yy, vector<double>& zz);
	int getNumberofAtoms(string filename);
};

#endif