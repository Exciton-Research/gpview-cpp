/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _readmopacinp_h_
#define _readmopacinp_h_

#include "header.h"
#include "GenFunc.h"

using namespace std;
/*****************************************************************************
Relate with the gjf file. (G09)
******************************************************************************/
class readmopacinp {
private:
	int natoms;
public:
	readmopacinp() {};
	~readmopacinp() {};
	void getCoordinates(string filename, vector<int>& atn, vector<double>& xx,
		vector<double>& yy, vector<double>& zz);
	int getNumberofAtoms(string filename);
	void getCoordinatesINT(string filename, vector<int>& atn, vector<double>& xx,
		vector<double>& yy, vector<double>& zz);
	int getNumberofAtomsINT(string filename);
};

#endif