/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "set_para.h"
#include "GenFunc.h"
#include "readg09gjf.h"

using namespace std;
/******************************************************************************
set up the parameters
by tian
******************************************************************************/
void read_g09_gjf::setup()
{
	ifstream in_data;

	gjfpathfile = path;
	gjfpathfile.append("/");
	gjfpathfile.append(file);
	gjfpathfile.append(".gjf");

	cout << "read " << gjfpathfile << "\n";
	in_data.open(gjfpathfile.c_str());
	if (!in_data.is_open())
	{
		cout << gjfpathfile << " doesn't exist!" << endl;
	}
	in_data.close();
}
/*****************************************************************************
Read the gjf file.
by Tian
******************************************************************************/
void read_g09_gjf::readgjf(vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(gjfpathfile.c_str());
	if (!in_data.is_open())
	{
		return;
	}
	in_data.close();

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
	int i = 0;
	do
	{
		getline(in_data, getsome);
		if (!getsome.size())
		{
			break;
		}
		splitsentence(getsome, tmpstr, " ");
		if (tmpstr.size() != 4)
		{
			cout << "error readgjf" << endl;
		}
		getatomrep(tmpstr.at(0), calsome);
		atn.push_back(stringtoint(calsome.at(0)));
		xx.push_back(stringtodouble(tmpstr.at(1)));
		yy.push_back(stringtodouble(tmpstr.at(2)));
		zz.push_back(stringtodouble(tmpstr.at(3)));
		i++;
	} while (getsome.size());
	in_data.close();
}

#endif
