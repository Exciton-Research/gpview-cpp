/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "ReadQcheminp.h"

using namespace std;

/*****************************************************************************
Get Coordinates
******************************************************************************/
void readqcheminp::getCoordinates(string filename, vector<int>& atn, vector<double>& xx,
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
		if (getsome == "$molecule") break;
	} while (in_data.good());
	in_data >> charge >> multiplicity;
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, words, " ");
		if (words.size() != 4)
		{
			splitsentence(getsome, words, "		");
			if (words.size() != 4)
			{
				splitsentence(getsome, words, ",");
				if (words.size() != 4)
				{
					continue;
				}
			}
		}
		if (words.size() == 4)
		{
			atn.push_back(stringtoint(words.at(0)));
			xx.push_back(stringtodouble(words.at(1)));
			yy.push_back(stringtodouble(words.at(2)));
			zz.push_back(stringtodouble(words.at(3)));
		}
		if (words.size() == 1)
		{
			if (words.at(0) == "$end") break;
		}
	} while (in_data.good());
	in_data.close();
}
/*****************************************************************************
Get Coordinates
******************************************************************************/
int readqcheminp::getNumberofAtoms(string filename)
{
	vector<int> atn;
	vector<double> xx, yy, zz;
	getCoordinates(filename, atn, xx, yy, zz);
	natoms = atn.size();

	return natoms;
}
