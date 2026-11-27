/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "ReadMDxyz.h"

using namespace std;
/*****************************************************************************
Setup
******************************************************************************/
int readmdxyzfile::mdxyz_set()
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(mdxyzpathfile.c_str());
	if (!in_data.is_open())
	{
		cout << "error: No such file!" << endl;
		in_data.close();
		return 0;
	}
	in_data.close();
	return 1;
}
/*****************************************************************************
Read the xyz file.
******************************************************************************/
void readmdxyzfile::mdxyz_0001(vector<int> &moln, vector<int> &atn, 
	vector<double> &xx, vector<double> &yy, vector<double> &zz)
{
	ifstream in_data;
	ofstream out_data;

	string getsome;
	int num1, num2;
	double numx, numy, numz;
	vector<string> tmpatn;

	in_data.open(mdxyzpathfile.c_str());
	// first molecule
	getline(in_data, getsome);
	num1 = stringtoint(getsome);
	moln.push_back(num1);
	getline(in_data, getsome);
	for (int i = 0; i <= num1 - 1; i++)
	{
		in_data >> getsome >> numx >> numy >> numz;
		getatnatn(getsome, tmpatn);
		num2 = stringtoint(tmpatn.at(0));
		atn.push_back(num2);
		xx.push_back(numx);
		yy.push_back(numy);
		zz.push_back(numz);
		tmpatn.clear();
	}
	getline(in_data, getsome);
	// loop
	while (in_data.good())
	{
		getline(in_data, getsome);
		if (num1 != stringtoint(getsome)) break;
		num1 = stringtoint(getsome);
		moln.push_back(num1);
		getline(in_data, getsome);
		
		for (int i = 0; i <= num1 - 1; i++)
		{
			in_data >> getsome >> numx >> numy >> numz;
			getatnatn(getsome, tmpatn);
			num2 = stringtoint(tmpatn.at(0));
			atn.push_back(num2);
			xx.push_back(numx);
			yy.push_back(numy);
			zz.push_back(numz);
			tmpatn.clear();
		}
		getline(in_data, getsome);
	}
	in_data.close();

	return;
}
/*****************************************************************************
write the xyz file.
******************************************************************************/
void readmdxyzfile::CurrentCoordinates2xyz(string filename, int natoms, int nmolecules,
	vector<int> atn, vector<double> xx, vector<double> yy, vector<double> zz)
{
	ofstream out_data;
	string outfile;

	outfile = filename;
	cout << "Write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	for (int j = 0; j <= nmolecules - 1; j++)
	{
		out_data << setw(4) << natoms << endl;
		out_data << "ANG   " << "0" << endl;
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << setw(5) << atn.at(j*natoms + i);
			out_data << setw(12) << xx.at(j*natoms + i);
			out_data << setw(12) << yy.at(j*natoms + i);
			out_data << setw(12) << zz.at(j*natoms + i);
			out_data << endl;
		}
	}
	out_data.close();

	return;
}