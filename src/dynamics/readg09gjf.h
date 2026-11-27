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
#ifndef _readg09gjf_h_
#define _readg09gjf_h_
#include "header.h"

using namespace std;
/*******************************************************************************
Read the geometry from the gjffile
created by Tian
*******************************************************************************/
class read_g09_gjf
{
private:
	string gjfpathfile;
public:
	// must assign value
	string path;
	string file;
	void setup();
	// functions
	void readgjf(vector<int>& atn, vector<double> &xx, vector<double> &yy, vector<double> &zz);
};
#endif
#endif
