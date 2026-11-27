/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "ReadMOPROinp.h"

using namespace std;
/*****************************************************************************
Get Coordinates
******************************************************************************/
void readmoproinp::getCoordinates(string filename, vector<int>& atn, vector<double>& xx,
	vector<double>& yy, vector<double>& zz)
{
	atn.clear();
	xx.clear();
	yy.clear();
	zz.clear();
	ifstream in_data;
	string getsome;
	vector<string> words, atat;

	in_data.open(filename.c_str());
	do
	{
		in_data >> getsome;
		if (getsome == "geometry={") break;
	} while (in_data.good());
	in_data >> natoms;
	in_data >> getsome >> getsome;
	for (int i = 0; i <= natoms - 1; i++)
	{
		in_data >> getsome;
		splitsentence(getsome, words, ",");
		getatnatn(words.at(0), atat);
		atn.push_back(stringtoint(atat.at(0)));

		in_data >> getsome;
		splitsentence(getsome, words, ",");
		xx.push_back(stringtodouble(words.at(0)));
		in_data >> getsome;
		splitsentence(getsome, words, ",");
		yy.push_back(stringtodouble(words.at(0)));
		in_data >> getsome;
		splitsentence(getsome, words, ",");
		zz.push_back(stringtodouble(words.at(0)));
	}

	in_data.close();
}
/*****************************************************************************
Get Coordinates
******************************************************************************/
int readmoproinp::getNumberofAtoms(string filename)
{
	vector<int> atn;
	vector<double> xx, yy, zz;
	getCoordinates(filename, atn, xx, yy, zz);
	if (natoms != atn.size()) cout << "Read Error" << endl;

	return natoms;
}