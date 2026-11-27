/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _readmdxyzfile_h_
#define _readmdxyzfile_h_

#include "header.h"
#include "GenFunc.h"

using namespace std;
/*****************************************************************************
Relate with reading the xyz files.
******************************************************************************/
class readmdxyzfile {
private:
	
public:
	string mdxyzpathfile; // the full path
	int mdxyz_set();
	void mdxyz_0001(vector<int> &moln, vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz);
	// write xyz
	void CurrentCoordinates2xyz(string filename, int natoms, int nmolecules, vector<int> atn, vector<double> xx, vector<double> yy, vector<double> zz);
};

#endif