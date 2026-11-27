/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _WriteG09Cube_h_
#define _WriteG09Cube_h_

#include "header.h"
#include "GenFunc.h"

using namespace std;
/*****************************************************************************
Density Analysis
******************************************************************************/
class WriteGaussianCube {
public:
	WriteGaussianCube();
	~WriteGaussianCube();
	string FileName;
	int natoms, iflag, NMOs, N1sign;
	string outputinform;
	vector<int> atn, griddim;
	vector<double> charge, xx, yy, zz, center, IX, IY, IZ;
	vector<string> keywords;
	void WriteCubeFile(int AUlabel, vector<double>& gridscalar, double scalefactor);
	void WriteOperaCubesFile(int AUlabel, vector<double>& gridscalar1, vector<double>& gridscalar2);
	void WriteCubeNCIRDGFile(vector<double>& gridscalar1, vector<double>& gridscalar2);
private:

};

#endif