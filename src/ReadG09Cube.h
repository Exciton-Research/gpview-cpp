/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _ReadG09Cube_h_
#define _ReadG09Cube_h_

#include "header.h"
#include "GenFunc.h"

using namespace std;
/*****************************************************************************
Gaussian Cube Read
******************************************************************************/
class ReadGaussianCube {
public:
	ReadGaussianCube();
	~ReadGaussianCube();
	void LoadFile(string);
	void GetCenter(vector<double> &center);
	void GetIncreasement(vector<double> &IX, vector<double> &IY, vector<double> &IZ);
	void GetGridNumberPoints(vector<int> &dim);
	int GetNumberofAtoms();
	int GetIflag();
	int GetNumberofOrbitals();
	int GetN1sign();
	void GetKeyWords(vector<string>& mykeyword);
	void GetOribital(int molabel, vector<double> &gridscalar);
	void GetMolecule(vector<int> &atn1, vector<double> &charge, vector<double> &xx1, 
		vector<double> &yy1, vector<double> &zz1);
private:
	string FileName;
	string keyword1 = "";
	string keyword2 = "";
	int molabel = 0;
	int natoms = 0;
	int iflag = 0;
	int NVal = 0;
	int NMOs = 1;
	int N1, N2, N3;
	int N1sign = 1;
	double X1, Y1, Z1, X2, Y2, Z2, X3, Y3, Z3;
	vector<int> atn;
	vector<double> origin, charge, xx, yy, zz;
};
#endif