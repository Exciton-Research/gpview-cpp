/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "ReadG09Cube.h"

using namespace std;
/*****************************************************************************
Constructor
******************************************************************************/
ReadGaussianCube::ReadGaussianCube()
{

}
/*****************************************************************************
Destructor
******************************************************************************/
ReadGaussianCube::~ReadGaussianCube()
{
	origin.clear();
	atn.clear();
	charge.clear();
	xx.clear();
	yy.clear();
	zz.clear();
}
/*****************************************************************************
Open file and Read Data
******************************************************************************/
void ReadGaussianCube::LoadFile(string myfile)
{
	FileName = myfile;
	cout << "read " << myfile << endl;
	ifstream in_data;

	string getsome;
	vector<string> getwords;
	in_data.open(FileName.c_str());
	if (!in_data.is_open()) return;
	// read the first line
	getline(in_data, getsome);
	cout << getsome << endl;
	splitsentence(getsome, getwords, " =");
	keyword1 = getwords.at(getwords.size() - 2);
	keyword2 = getwords.at(getwords.size() - 1);
	// read the second line
	getline(in_data, getsome);
	cout << getsome << endl;
	// read the third line
	origin.clear();
	getline(in_data, getsome);
	splitsentence(getsome, getwords, " ");
	natoms = abs(stringtoint(getwords.at(0)));
	iflag = stringtoint(getwords.at(0));
	origin.push_back(stringtodouble(getwords.at(1)));
	origin.push_back(stringtodouble(getwords.at(2)));
	origin.push_back(stringtodouble(getwords.at(3)));
	if (getwords.size() == 5)
	{
		NVal = stringtoint(getwords.at(4));
	}
	// read the fourth line
	getline(in_data, getsome);
	splitsentence(getsome, getwords, " ");
	N1 = abs(stringtoint(getwords.at(0)));
	N1sign = stringtoint(getwords.at(0)) / N1;
	X1 = stringtodouble(getwords.at(1));
	Y1 = stringtodouble(getwords.at(2));
	Z1 = stringtodouble(getwords.at(3));
	// read the fifth line
	getline(in_data, getsome);
	splitsentence(getsome, getwords, " ");
	N2 = abs(stringtoint(getwords.at(0)));
	X2 = stringtodouble(getwords.at(1));
	Y2 = stringtodouble(getwords.at(2));
	Z2 = stringtodouble(getwords.at(3));
	// read the sixth line
	getline(in_data, getsome);
	splitsentence(getsome, getwords, " ");
	N3 = abs(stringtoint(getwords.at(0)));
	X3 = stringtodouble(getwords.at(1));
	Y3 = stringtodouble(getwords.at(2));
	Z3 = stringtodouble(getwords.at(3));
	// read molecule
	atn.clear();
	charge.clear();
	xx.clear();
	yy.clear();
	zz.clear();
	for (int i = 0; i <= natoms - 1; i++)
	{
		int num1;
		double num2, numx, numy, numz;
		in_data >> num1 >> num2 >> numx >> numy >> numz;
		atn.push_back(num1);
		charge.push_back(num2);
		xx.push_back(numx);
		yy.push_back(numy);
		zz.push_back(numz);
	}
	// this line optional
	if (keyword1 == "mo" || keyword1 == "MO")
	{
		in_data >> NMOs;
	}
	in_data.close();
}
/*****************************************************************************
Return the center for Grids.
******************************************************************************/
void ReadGaussianCube::GetCenter(vector<double>& center)
{
	center.clear();
	for (unsigned int i = 0; i <= origin.size() - 1; i++)
	{
		center.push_back(origin.at(i));
	}
}
/*****************************************************************************
Return the number of atoms.
******************************************************************************/
int ReadGaussianCube::GetNumberofAtoms()
{
	return natoms;
}
/*****************************************************************************
Return IFlag.
******************************************************************************/
int ReadGaussianCube::GetIflag()
{
	return iflag;
}
/*****************************************************************************
Return the sign of N1.
******************************************************************************/
int ReadGaussianCube::GetN1sign()
{
	return N1sign;
}
/*****************************************************************************
Return the number of Molecular Orbitals
******************************************************************************/
int ReadGaussianCube::GetNumberofOrbitals()
{
	return NMOs;
}
/*****************************************************************************
Return the increasement for Grid Scalars.
******************************************************************************/
void ReadGaussianCube::GetIncreasement(vector<double> &IX, vector<double> &IY, vector<double> &IZ)
{
	IX.clear();
	IY.clear();
	IZ.clear();

	IX.push_back(X1);
	IX.push_back(X2);
	IX.push_back(X3);
	IY.push_back(Y1);
	IY.push_back(Y2);
	IY.push_back(Y3);
	IZ.push_back(Z1);
	IZ.push_back(Z2);
	IZ.push_back(Z3);
}
/*****************************************************************************
Return the dimension of grid
******************************************************************************/
void ReadGaussianCube::GetGridNumberPoints(vector<int> &dim)
{
	dim.clear();
	dim.push_back(N1);
	dim.push_back(N2);
	dim.push_back(N3);
}
/*****************************************************************************
Return the keywords in the first line
******************************************************************************/
void ReadGaussianCube::GetKeyWords(vector<string>& mykeyword)
{
	mykeyword.clear();
	mykeyword.push_back(keyword1);
	mykeyword.push_back(keyword2);
}
/*****************************************************************************
Return the scalar of Molecular Orbitals
******************************************************************************/
void ReadGaussianCube::GetOribital(int molabel, vector<double> &gridscalar)
{
	ifstream in_data;
	string getsome;
	
	in_data.open(FileName.c_str());
	if (!in_data.is_open()) return;
	/*Read Before Grid*/
	for (int i = 0; i <= 5; i++) // read the first six lines
	{
		getline(in_data, getsome);
	}
	for (int i = 0; i <= natoms - 1; i++) // read molecule
	{
		getline(in_data, getsome);
	}
	if (keyword1 == "mo" || keyword1 == "MO") // read MO information
	{
		in_data >> getsome;
		for (int i = 0; i <= NMOs - 1; i++)
		{
			in_data >> getsome;
		}
	}
	/*Read Grid Points*/
	double num1;
	for (int m = 0; m <= NMOs - 1; m++)
	{
		gridscalar.clear();
		for (int i = 0; i <= N1*N2*N3 - 1; i++)
		{
			in_data >> num1;
			gridscalar.push_back(num1);
		}
		if (m + 1 >= molabel) break;
	}
	in_data.close();
}
/*****************************************************************************
Return the atomic number and geometry
******************************************************************************/
void ReadGaussianCube::GetMolecule(vector<int> &atn1, vector<double> &charge1, 
	vector<double> &xx1, vector<double> &yy1, vector<double> &zz1)
{
	atn1.clear();
	charge1.clear();
	xx1.clear();
	yy1.clear();
	zz1.clear();
	for (int i = 0; i <= natoms - 1; i++)
	{
		atn1.push_back(atn.at(i));
		charge1.push_back(charge.at(i));
		xx1.push_back(xx.at(i));
		yy1.push_back(yy.at(i));
		zz1.push_back(zz.at(i));
	}
}