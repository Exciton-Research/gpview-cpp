/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "ReadMOPACinp.h"

using namespace std;
/*****************************************************************************
Get Coordinates
******************************************************************************/
void readmopacinp::getCoordinates(string filename, vector<int>& atn, vector<double>& xx,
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
		getline(in_data, getsome);
		splitsentence(getsome, words, " ");
		if (words.size() != 7)
		{
			splitsentence(getsome, words, "		");
			if (words.size() != 7)
			{
				splitsentence(getsome, words, ",");
				if (words.size() != 7)
				{
					continue;
				}
			}
		}
		if (words.size() == 7)
		{
			getatnatn(words.at(0), atat);
			atn.push_back(stringtoint(atat.at(0)));
			xx.push_back(stringtodouble(words.at(1)));
			yy.push_back(stringtodouble(words.at(3)));
			zz.push_back(stringtodouble(words.at(5)));
		}
	} while (in_data.good());
	in_data.close();

	words.clear();
}
/*****************************************************************************
Get Coordinates
******************************************************************************/
int readmopacinp::getNumberofAtoms(string filename)
{
	vector<int> atn;
	vector<double> xx, yy, zz;
	getCoordinates(filename, atn, xx, yy, zz);
	natoms = atn.size();

	return natoms;
}

/*****************************************************************************
Get Coordinates
******************************************************************************/
void readmopacinp::getCoordinatesINT(string filename, vector<int>& atn, vector<double>& xx,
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
		getline(in_data, getsome);
		splitsentence(getsome, words, " ");
		if (words.size() == 10)
		{
			getatnatn(words.at(0), atat);
			atn.push_back(stringtoint(atat.at(0)));
			xx.push_back(stringtodouble(words.at(1)));
			yy.push_back(stringtodouble(words.at(3)));
			zz.push_back(stringtodouble(words.at(5)));
		}
	} while (in_data.good());
	in_data.close();

	words.clear();
}
/*****************************************************************************
Get Coordinates
******************************************************************************/
int readmopacinp::getNumberofAtomsINT(string filename)
{
	vector<int> atn;
	vector<double> xx, yy, zz;
	getCoordinatesINT(filename, atn, xx, yy, zz);
	natoms = atn.size();

	return natoms;
}