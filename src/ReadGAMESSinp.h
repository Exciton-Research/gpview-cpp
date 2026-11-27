/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _readgamessinp_h_
#define _readgamessinp_h_

#include "header.h"
#include "GenFunc.h"

using namespace std;
/*****************************************************************************
Relate with the gjf file. (G09)
******************************************************************************/
class readgamessinp {
private:
	int natoms;
public:
	readgamessinp() {};
	~readgamessinp() {};
	void getCoordinates(string filename, vector<int>& atn, vector<double>& xx, 
		vector<double>& yy, vector<double>& zz);
	int getNumberofAtoms(string filename);

	void getCoordinatesUK(string filename, vector<int>& atn, vector<double>& xx,
		vector<double>& yy, vector<double>& zz);
	int getNumberofAtomsUK(string filename);
};

#endif