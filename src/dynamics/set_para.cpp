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
#include "hmpath.h"

using namespace std;
/******************************************************************************
Get the atomic mass.
******************************************************************************/
double getatmass(string ele)
{
	if (ele == "1" || ele == "H" || ele == "h") return 1.0079;
	if (ele == "3" || ele == "Li" || ele == "li") return 6.941;
	if (ele == "4" || ele == "Be" || ele == "be") return 9.012182;
	if (ele == "5" || ele == "B" || ele == "b") return 10.811;
	if (ele == "6" || ele == "C" || ele == "c") return 12.0107;
	if (ele == "7" || ele == "N" || ele == "n") return 14.0067;
	if (ele == "8" || ele == "O" || ele == "o") return 15.9994;
	if (ele == "9" || ele == "F" || ele == "f") return 18.9984032;
	if (ele == "11" || ele == "Na" || ele == "na") return 22.98976928;
	if (ele == "12" || ele == "Mg" || ele == "mg") return 24.3050;
	if (ele == "13" || ele == "Al" || ele == "al") return 26.9815386;
	if (ele == "14" || ele == "Si" || ele == "si") return 28.0855;
	if (ele == "15" || ele == "P" || ele == "p") return 30.973762;
	if (ele == "16" || ele == "S" || ele == "s") return 32.065;
	if (ele == "17" || ele == "Cl" || ele == "cl") return 35.453;

	return 0.0;
}
/******************************************************************************
Get the atomic mass.
if(basischo == "sto-3g")
if(basischo == "3-21g" || basischo == "6-31g")
if(basischo == "6-31g(d)")
if(basischo == "6-31g(d,p)")
if(basischo == "tzvp")
if(basischo == "user")
******************************************************************************/
int getAtomNumBF(string basischo, string ele)
{
	if (basischo == "sto-3g")
	{
		if (ele == "1" || ele == "H" || ele == "h") return 1;
		if (ele == "3" || ele == "Li" || ele == "li") return 5;
		if (ele == "4" || ele == "Be" || ele == "be") return 5;
		if (ele == "5" || ele == "B" || ele == "b") return 5;
		if (ele == "6" || ele == "C" || ele == "c") return 5;
		if (ele == "7" || ele == "N" || ele == "n") return 5;
		if (ele == "8" || ele == "O" || ele == "o") return 5;
		if (ele == "9" || ele == "F" || ele == "f") return 5;
		if (ele == "11" || ele == "Na" || ele == "na") return 9;
		if (ele == "12" || ele == "Mg" || ele == "mg") return 9;
		if (ele == "13" || ele == "Al" || ele == "al") return 9;
		if (ele == "14" || ele == "Si" || ele == "si") return 9;
		if (ele == "15" || ele == "P" || ele == "p") return 9;
		if (ele == "16" || ele == "S" || ele == "s") return 9;
		if (ele == "17" || ele == "Cl" || ele == "cl") return 9;
	}
	if (basischo == "3-21g" || basischo == "6-31g")
	{
		if (ele == "1" || ele == "H" || ele == "h") return 2;
		if (ele == "3" || ele == "Li" || ele == "li") return 9;
		if (ele == "4" || ele == "Be" || ele == "be") return 9;
		if (ele == "5" || ele == "B" || ele == "b") return 9;
		if (ele == "6" || ele == "C" || ele == "c") return 9;
		if (ele == "7" || ele == "N" || ele == "n") return 9;
		if (ele == "8" || ele == "O" || ele == "o") return 9;
		if (ele == "9" || ele == "F" || ele == "f") return 9;
		if (ele == "11" || ele == "Na" || ele == "na") return 13;
		if (ele == "12" || ele == "Mg" || ele == "mg") return 13;
		if (ele == "13" || ele == "Al" || ele == "al") return 13;
		if (ele == "14" || ele == "Si" || ele == "si") return 13;
		if (ele == "15" || ele == "P" || ele == "p") return 13;
		if (ele == "16" || ele == "S" || ele == "s") return 13;
		if (ele == "17" || ele == "Cl" || ele == "cl") return 13;
	}
	if (basischo == "6-31g(d)")
	{
		if (ele == "1" || ele == "H" || ele == "h") return 2;
		if (ele == "3" || ele == "Li" || ele == "li") return 15;
		if (ele == "4" || ele == "Be" || ele == "be") return 15;
		if (ele == "5" || ele == "B" || ele == "b") return 15;
		if (ele == "6" || ele == "C" || ele == "c") return 15;
		if (ele == "7" || ele == "N" || ele == "n") return 15;
		if (ele == "8" || ele == "O" || ele == "o") return 15;
		if (ele == "9" || ele == "F" || ele == "f") return 15;
		if (ele == "11" || ele == "Na" || ele == "na") return 19;
		if (ele == "12" || ele == "Mg" || ele == "mg") return 19;
		if (ele == "13" || ele == "Al" || ele == "al") return 19;
		if (ele == "14" || ele == "Si" || ele == "si") return 19;
		if (ele == "15" || ele == "P" || ele == "p") return 19;
		if (ele == "16" || ele == "S" || ele == "s") return 19;
		if (ele == "17" || ele == "Cl" || ele == "cl") return 19;
	}
	if (basischo == "6-31g(d,p)")
	{
		if (ele == "1" || ele == "H" || ele == "h") return 5;
		if (ele == "3" || ele == "Li" || ele == "li") return 15;
		if (ele == "4" || ele == "Be" || ele == "be") return 15;
		if (ele == "5" || ele == "B" || ele == "b") return 15;
		if (ele == "6" || ele == "C" || ele == "c") return 15;
		if (ele == "7" || ele == "N" || ele == "n") return 15;
		if (ele == "8" || ele == "O" || ele == "o") return 15;
		if (ele == "9" || ele == "F" || ele == "f") return 15;
		if (ele == "11" || ele == "Na" || ele == "na") return 19;
		if (ele == "12" || ele == "Mg" || ele == "mg") return 19;
		if (ele == "13" || ele == "Al" || ele == "al") return 19;
		if (ele == "14" || ele == "Si" || ele == "si") return 19;
		if (ele == "15" || ele == "P" || ele == "p") return 19;
		if (ele == "16" || ele == "S" || ele == "s") return 19;
		if (ele == "17" || ele == "Cl" || ele == "cl") return 19;
	}
	if (basischo == "tzvp")
	{
		if (ele == "1" || ele == "H" || ele == "h") return 6;
		if (ele == "3" || ele == "Li" || ele == "li") return 8;
		if (ele == "4" || ele == "Be" || ele == "be") return 11;
		if (ele == "5" || ele == "B" || ele == "b") return 19;
		if (ele == "6" || ele == "C" || ele == "c") return 19;
		if (ele == "7" || ele == "N" || ele == "n") return 19;
		if (ele == "8" || ele == "O" || ele == "o") return 19;
		if (ele == "9" || ele == "F" || ele == "f") return 19;
		if (ele == "11" || ele == "Na" || ele == "na") return 14;
		if (ele == "12" || ele == "Mg" || ele == "mg") return 14;
		if (ele == "13" || ele == "Al" || ele == "al") return 22;
		if (ele == "14" || ele == "Si" || ele == "si") return 22;
		if (ele == "15" || ele == "P" || ele == "p") return 22;
		if (ele == "16" || ele == "S" || ele == "s") return 22;
		if (ele == "17" || ele == "Cl" || ele == "cl") return 22;
	}
	if (basischo == "user")
	{
		ifstream in_data;
		string tmppath;
		string getsome;
		string s1, s2, s3;
		int num1;

		tmppath = gethomepath();
		tmppath.append("/ping/usrnbf.par");
		in_data.open(tmppath.c_str());
		do
		{
			in_data >> getsome;
		} while (getsome != "begin$");
		do
		{
			in_data >> s1 >> s2 >> s3 >> num1;
			if (ele == s1 || ele == s2 || ele == s3)
			{
				return num1;
			}
		} while (s1 != "end$");
		in_data.close();
	}
	return 0;
}
/******************************************************************************
get atomic number, symbol
******************************************************************************/
void getatomrep(string ele, vector<string>& atom)
{
	ifstream in_data;
	string tmppath;
	string getsome;
	string s1, s2, s3;
	int num1;

	atom.clear();

	tmppath = gethomepath();
	tmppath.append("/ping/usrnbf.par");
	in_data.open(tmppath.c_str());
	do
	{
		in_data >> getsome;
	} while (getsome != "begin$");
	do
	{
		in_data >> s1 >> s2 >> s3 >> num1;
		if (ele == s1 || ele == s2 || ele == s3)
		{
			atom.push_back(s1);
			atom.push_back(s2);
			atom.push_back(s3);
			break;
		}
	} while (in_data.good());
	in_data.close();
}
/******************************************************************************
get cpu mem
******************************************************************************/
void getmachine(string node, vector<int>& cpumem)
{
	ifstream in_data;
	string tmppath;
	string getsome;
	string s1;
	int cpu, mem;

	tmppath = gethomepath();
	tmppath.append("/ping/machine.par");
	in_data.open(tmppath.c_str());
	do
	{
		in_data >> getsome;
	} while (getsome != "begin$");
	do
	{
		in_data >> s1 >> cpu >> mem;
		if (node == s1)
		{
			cpumem.push_back(cpu);
			cpumem.push_back(mem);
			break;
		}
	} while (in_data.good());
	in_data.close();
}
/******************************************************************************
Convert the basis set string from gpv-namd input to gaussian input
by Tian
******************************************************************************/
string convertbasisgg(string a)
{
	string b;

	b = "sto-3g";
	if (a == "sto3g")	b = "sto-3g";
	if (a == "321g")		b = "3-21g";
	if (a == "631g")		b = "6-31g";
	if (a == "631gd")	b = "6-31g(d)";
	if (a == "631gdp")	b = "6-31g(d,p)";
	if (a == "tzvp")		b = "tzvp";

	return b;
}

#endif
