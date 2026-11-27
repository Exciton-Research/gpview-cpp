/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "Readgjf.h"

using namespace std;
/*****************************************************************************
Setup
******************************************************************************/
int readgjffile::gjf_set()
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(gjfpathfile.c_str());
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
Read the gjf file.
******************************************************************************/
void readgjffile::gjf_0001(vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz)
{
	ifstream in_data;
	ofstream out_data;

	int charge = 0;
	int multiplicity = 1;
	string getsome;
	vector<string> tmpstr, calsome;

	in_data.open(gjfpathfile.c_str());
	do
	{
		getline(in_data, getsome);
	} while (getsome.size());
	do
	{
		getline(in_data, getsome);
	} while (getsome.size());
	getline(in_data, getsome);
	splitsentence(getsome, tmpstr, " ");
	// 0 1
	charge = stringtoint(tmpstr.at(0));
	multiplicity = stringtoint(tmpstr.at(1));
	// begin geometry
	do
	{
		getline(in_data, getsome);
		if (getsome.size() == 0)
		{
			break;
		}
		splitsentence(getsome, tmpstr, " ");
		if (tmpstr.size() != 4)
		{
			splitsentence(getsome, tmpstr, "	");
			if (tmpstr.size() != 4)
			{
				splitsentence(getsome, tmpstr, ",");
				if (tmpstr.size() != 4)
				{
					continue;
				}
			}
		}
		getatnatn(tmpstr.at(0), calsome);
		atn.push_back(stringtoint(calsome.at(0)));
		xx.push_back(stringtodouble(tmpstr.at(1)));
		yy.push_back(stringtodouble(tmpstr.at(2)));
		zz.push_back(stringtodouble(tmpstr.at(3)));
	} while (getsome.size());
	in_data.close();

	return;
}