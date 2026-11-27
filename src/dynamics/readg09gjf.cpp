/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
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
