/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "GenFunc.h"

using namespace std;
/******************************************************************************
Print out the recent time.
******************************************************************************/
void tptime()
{
	time_t timer;
	struct tm * timeinfo;

	time(&timer);
	timeinfo = localtime(&timer);
	cout << asctime(timeinfo);
}
/******************************************************************************
Convert a string to lower case.
******************************************************************************/
string strlower(string ss)
{
	for (int i = 0; i < ss.size(); i++)
	{
		ss.at(i) = tolower(ss.at(i));
	}
	return ss;
}
/*****************************************************************************
Find an integer from a file.
******************************************************************************/
long findinteger(string path, string tofind)
{
	ifstream in_data;
	ofstream out_data;

	string tt;
	long value = 0;

	//	cout << "read " << path << "\n";
	in_data.open(path.c_str());
	if (in_data.is_open())
	{
		while (in_data.good())
		{
			in_data >> tt;
			if (tt == tofind)
			{
				in_data >> value;
				break;
			}
		}
		in_data.close();
	}
	else
	{
		cout << "error 0002 findinteger.\n";
	}

	return value;
}
/******************************************************************************
Find a string from a file.
******************************************************************************/
string findstring(string path, string tofind)
{
	ifstream in_data;
	ofstream out_data;

	string tt;
	string value;

	in_data.open(path.c_str());
	if (in_data.is_open())
	{
		while (in_data.good())
		{
			in_data >> tt;
			if (tt == tofind)
			{
				in_data >> value;
				break;
			}
		}
		in_data.close();
	}
	else
	{
		value = "error";
		cout << "error 0002 findstring.\n";
	}

	return value;
}
/******************************************************************************
Find a string from a file.
******************************************************************************/
double finddouble(string path, string tofind)
{
	ifstream in_data;
	ofstream out_data;

	string tt;
	double value = 0.001;

	in_data.open(path.c_str());
	if (in_data.is_open())
	{
		while (in_data.good())
		{
			in_data >> tt;
			if (tt == tofind)
			{
				in_data >> value;
				break;
			}
		}
		in_data.close();
	}
	else
	{
		cout << "error 0002 finddouble.\n";
	}

	return value;
}
/******************************************************************************
Change the type of an integer to a string.
******************************************************************************/
string inttostring(long a)
{
	string b;
	stringstream ss;
	ss << a;
	ss >> b;

	return b;
}
/******************************************************************************
Change the type of a string to an integer.
******************************************************************************/
long stringtoint(string a)
{
	long b;
	stringstream ss;
	ss << a;
	ss >> b;

	return b;
}
/******************************************************************************
Change the type of a string to an double.
******************************************************************************/
double stringtodouble(string a)
{
	double b;
	stringstream ss;
	ss << a;
	ss >> b;

	return b;
}
/******************************************************************************
change the type of a double to an string.
******************************************************************************/
string doubletostring(double a)
{
	string b;
	stringstream ss;
	ss << a;
	ss >> b;

	return b;
}
/******************************************************************************
Change the type of a double to an int.
******************************************************************************/
long doubletoint(double a)
{
	long b;
	stringstream ss;

	ss << a;
	ss >> b;
	if (b <= a - 0.5)
	{
		b = b + 1;
	}

	return b;
}
/******************************************************************************
change the type of an int to an double.
a -- input integer
******************************************************************************/
double inttodouble(long a)
{
	double b;
	stringstream ss;
	ss << a;
	ss >> b;

	return b;
}
/******************************************************************************
replace a word in a string.
******************************************************************************/
string replace_word(string name, string word1, char word2)
{
	string bb = name;
	size_t found = bb.find_first_of(word1);

	while (found != string::npos)
	{
		bb[found] = word2;
		found = bb.find_first_of(word1, found + 1);
	}

	return bb;
}
/********************************************************************************
Split a sentence into words.
comments: The 'bla' represents symbols to split the sentence, like " ", ",", ":"
and so on. So, bla can be set to ":,;. ", which means each of the symbols will be
treated as a place to break a sentence.
For example,
"We are going to, break; the sentence. into words."
bla = ",;. "
results
We
are
going
to
break
the
sentence
into
words
********************************************************************************/
void splitsentence(string sentence, vector<string> &words, const char * bla)
{
	words.clear();
	char * cstr = new char[sentence.size() + 1];
	strcpy(cstr, sentence.c_str());

	char * pp = strtok(cstr, bla);
	while (pp != 0)
	{
		words.push_back(pp);
		pp = strtok(NULL, bla);
	}

	delete[] cstr;
	return;
}
/********************************************************************************
Quick sort
This function is not used so far.
You need to test the result before you use it.
The previous test has been done once in 2014.
********************************************************************************/
void quicksort(vector<double> &arr)
{
	vector<double> arr1;
	vector<double> arr2;
	vector<double> arr3;
	int i, j;

	srand(time(0));
	j = rand() % (arr.size() - 1);

	if (arr.size() <= 1)
	{
		return;
	}
	for (i = 0; i <= arr.size() - 1; i++)
	{
		if (arr.at(i) < arr.at(j))
		{
			arr1.push_back(arr.at(i));
		}
		if (arr.at(i) == arr.at(j))
		{
			arr2.push_back(arr.at(i));
		}
		if (arr.at(i) > arr.at(j))
		{
			arr3.push_back(arr.at(i));
		}
	}
	arr.clear();
	if (arr1.size() >= 1)
	{
		quicksort(arr1);
		for (i = 0; i <= arr1.size() - 1; i++)
		{
			arr.push_back(arr1.at(i));
		}
	}
	for (i = 0; i <= arr2.size() - 1; i++)
	{
		arr.push_back(arr2.at(i));
	}
        if (arr3.size() >= 1)
        {
                quicksort(arr3);
                for (i = 0; i <= arr3.size() - 1; i++)
                {
                        arr.push_back(arr3.at(i));
                }
        }

        arr1.clear();
        arr2.clear();
        arr3.clear();
}
/********************************************************************************
Get the atomic number from by input atom symboles.
*********************************************************************************/
void atsymbol2atn(string atsym, vector<string> &atnum)
{
	atnum.clear();

	unsigned int i;
	vector<string> word;
	string element_symbol = 
		"H  He  Li  Be  B  C  N  O  F  Ne  Na  Mg  Al  Si  P  S  Cl  Ar  K  Ca  Sc  Ti  V  Cr  Mn  Fe  Co  Ni  Cu  Zn  Ga  Ge  As  Se  Br  Kr  Rb  Sr  Y  Zr  Nb  Mo  Tc  Ru  Rh  Pd  Ag  Cd  In  Sn  Sb  Te  I  Xe  Cs  Ba  La  Ce  Pr  Nd  Pm  Sm  Eu  Gd  Tb  Dy  Ho  Er  Tm  Yb  Lu  Hf  Ta  W  Re  Os  Ir  Pt  Au  Hg  Tl  Pb  Bi  Po  At  Rn  Fr  Ra  Ac  Th  Pa  U  Np  Pu  Am  Cm  Bk  Cf  Es  Fm  Md  No  Lr  Rf  Db  Sg  Bh  Hs  Mt  Ds  Rg  Cn  Uut  Fl  Uup  Lv  Uus  Uuo";
	splitsentence(element_symbol, word, " ");

	for (i = 0; i <= word.size() - 1; i++)
	{
		if (atsym == word.at(i))
		{
			break;
		}
	}
	atnum.push_back(inttostring(i+1));

	word.clear();
	return;
}
/********************************************************************************
Get the atomic number from by input atom symboles.
*********************************************************************************/
void atn2atsymbol(int atnum, vector<string> &atsym)
{
	atsym.clear();
	vector<string> word;
	string element_symbol =
		"H  He  Li  Be  B  C  N  O  F  Ne  Na  Mg  Al  Si  P  S  Cl  Ar  K  Ca  Sc  Ti  V  Cr  Mn  Fe  Co  Ni  Cu  Zn  Ga  Ge  As  Se  Br  Kr  Rb  Sr  Y  Zr  Nb  Mo  Tc  Ru  Rh  Pd  Ag  Cd  In  Sn  Sb  Te  I  Xe  Cs  Ba  La  Ce  Pr  Nd  Pm  Sm  Eu  Gd  Tb  Dy  Ho  Er  Tm  Yb  Lu  Hf  Ta  W  Re  Os  Ir  Pt  Au  Hg  Tl  Pb  Bi  Po  At  Rn  Fr  Ra  Ac  Th  Pa  U  Np  Pu  Am  Cm  Bk  Cf  Es  Fm  Md  No  Lr  Rf  Db  Sg  Bh  Hs  Mt  Ds  Rg  Cn  Uut  Fl  Uup  Lv  Uus  Uuo";
	splitsentence(element_symbol, word, " ");

	atsym.push_back(word.at(atnum-1));

	word.clear();
	return;
}
/********************************************************************************
Get the atomic number from by input atom symbol or atomic number.
*********************************************************************************/
void getatnatn(string getsome, vector<string> &atnum)
{
	atnum.clear();
	vector<string> word;
	string element_symbol =
		"H  He  Li  Be  B  C  N  O  F  Ne  Na  Mg  Al  Si  P  S  Cl  Ar  K  Ca  Sc  Ti  V  Cr  Mn  Fe  Co  Ni  Cu  Zn  Ga  Ge  As  Se  Br  Kr  Rb  Sr  Y  Zr  Nb  Mo  Tc  Ru  Rh  Pd  Ag  Cd  In  Sn  Sb  Te  I  Xe  Cs  Ba  La  Ce  Pr  Nd  Pm  Sm  Eu  Gd  Tb  Dy  Ho  Er  Tm  Yb  Lu  Hf  Ta  W  Re  Os  Ir  Pt  Au  Hg  Tl  Pb  Bi  Po  At  Rn  Fr  Ra  Ac  Th  Pa  U  Np  Pu  Am  Cm  Bk  Cf  Es  Fm  Md  No  Lr  Rf  Db  Sg  Bh  Hs  Mt  Ds  Rg  Cn  Uut  Fl  Uup  Lv  Uus  Uuo";
	splitsentence(element_symbol, word, " ");

	for (int i = 0; i <= word.size() - 1; i++)
	{
		if (getsome == word.at(i) || getsome == inttostring(i+1))
		{
			atnum.push_back(inttostring(i+1));
		}
	}

	word.clear();
	return;
}
/********************************************************************************
Get the atom symbol from by input atom symboles or atomic number.
*********************************************************************************/
void getatsymsym(string getsome, vector<string> &atsym)
{
	atsym.clear();
	vector<string> word;
	string element_symbol =
		"H  He  Li  Be  B  C  N  O  F  Ne  Na  Mg  Al  Si  P  S  Cl  Ar  K  Ca  Sc  Ti  V  Cr  Mn  Fe  Co  Ni  Cu  Zn  Ga  Ge  As  Se  Br  Kr  Rb  Sr  Y  Zr  Nb  Mo  Tc  Ru  Rh  Pd  Ag  Cd  In  Sn  Sb  Te  I  Xe  Cs  Ba  La  Ce  Pr  Nd  Pm  Sm  Eu  Gd  Tb  Dy  Ho  Er  Tm  Yb  Lu  Hf  Ta  W  Re  Os  Ir  Pt  Au  Hg  Tl  Pb  Bi  Po  At  Rn  Fr  Ra  Ac  Th  Pa  U  Np  Pu  Am  Cm  Bk  Cf  Es  Fm  Md  No  Lr  Rf  Db  Sg  Bh  Hs  Mt  Ds  Rg  Cn  Uut  Fl  Uup  Lv  Uus  Uuo";
	splitsentence(element_symbol, word, " ");

	for (int i = 0; i <= word.size() - 1; i++)
	{
		if (getsome == word.at(i) || getsome == inttostring(i + 1))
		{
			atsym.push_back(word.at(i));
		}
	}

	word.clear();
	return;
}
/********************************************************************************
Determint the bond between atoms by distance.
*********************************************************************************/
unsigned short bondlegnth2connect(int a1, int a2, double len)
{
	double diff = 1.0;
	double lenstd, lenstd2;
	double negstd = 0.2;
	double bd = 0;

	// hydrogen
	if (a1 == 1)
	{
		if (a2 == 1)
		{
			lenstd = 0.74;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 5)
		{
			lenstd = 1.19;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 6)
		{
			lenstd = 1.09;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 7)
		{
			lenstd = 1.01;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 8)
		{
			lenstd = 0.96;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 9)
		{
			lenstd = 0.92;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 14)
		{
			lenstd = 1.48;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 15)
		{
			lenstd = 1.42;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 16)
		{
			lenstd = 1.34;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 17)
		{
			lenstd = 1.27;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 32)
		{
			lenstd = 1.53;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 33)
		{
			lenstd = 1.52;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 34)
		{
			lenstd = 1.46;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 35)
		{
			lenstd = 1.41;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 50)
		{
			lenstd = 1.70;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 52)
		{
			lenstd = 1.70;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 1.61;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 4)
	{
		if (a2 == 6)
		{
			lenstd = 1.93;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 5)
	{
		if (a2 == 6)
		{
			lenstd = 1.56;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	// carbon
	if (a1 == 6)
	{
		if (a2 == 6)
		{
			lenstd = 1.54;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 6)
		{
			lenstd = 1.54;
			lenstd2 = 1.34;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 2) bd = 2;
		}
		if (a2 == 6)
		{
			lenstd = 1.34;
			lenstd2 = 1.20;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 3) bd = 3;
		}
		if (a2 == 7)
		{
			lenstd = 1.47;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 7)
		{
			lenstd = 1.47;
			lenstd2 = 1.38;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 2) bd = 2;
		}
		if (a2 == 7)
		{
			lenstd = 1.38;
			lenstd2 = 1.158;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 3) bd = 3;
		}
		if (a2 == 8)
		{
			lenstd = 1.43;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 8)
		{
			lenstd = 1.43;
			lenstd2 = 1.23;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 2) bd = 2;
		}
		if (a2 == 8)
		{
			lenstd = 1.23;
			lenstd2 = 1.13;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 3) bd = 3;
		}
		if (a2 == 9)
		{
			lenstd = 1.35;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 12)
		{
			lenstd = 2.07;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 13)
		{
			lenstd = 2.24;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 14)
		{
			lenstd = 1.86;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 15)
		{
			lenstd = 1.87;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 16)
		{
			lenstd = 1.82;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 17)
		{
			lenstd = 1.77;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 24)
		{
			lenstd = 1.92;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 33)
		{
			lenstd = 1.98;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 34)
		{
			lenstd = 2.71; // or 1.98
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 35)
		{
			lenstd = 1.94;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 42)
		{
			lenstd = 2.08;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 49)
		{
			lenstd = 2.16;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 50)
		{
			lenstd = 2.14;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 51)
		{
			lenstd = 2.20;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 52)
		{
			lenstd = 2.05;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 2.14;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 74)
		{
			lenstd = 2.06;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 82)
		{
			lenstd = 2.29;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 83)
		{
			lenstd = 2.30;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 7)
	{
		if (a2 == 7)
		{
			lenstd = 1.45;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 7)
		{
			lenstd = 1.45;
			lenstd2 = 1.24;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 2) bd = 2;
		}
		if (a2 == 7)
		{
			lenstd = 1.24;
			lenstd2 = 1.10;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 3) bd = 3;
		}
		if (a2 == 8)
		{
			lenstd = 1.36;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 8)
		{
			lenstd = 1.36;
			lenstd2 = 1.22;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 2) bd = 2;
		}
		if (a2 == 9)
		{
			lenstd = 1.39;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 14)
		{
			lenstd = 1.72;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 15)
		{
			lenstd = 1.77;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 16)
		{
			lenstd = 1.68;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 17)
		{
			lenstd = 1.91;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 35)
		{
			lenstd = 2.14;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 2.22;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 8)
	{
		if (a2 == 8)
		{
			lenstd = 1.48;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 8)
		{
			lenstd = 1.48;
			lenstd2 = 1.21;
			if (len <= lenstd2 + (lenstd - lenstd2) / 5.0)
				if (bd < 2) bd = 2;
		}
		if (a2 == 9)
		{
			lenstd = 1.42;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 14)
		{
			lenstd = 1.61;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 15)
		{
			lenstd = 1.60;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 16)
		{
			lenstd = 1.51;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 17)
		{
			lenstd = 1.64;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 35)
		{
			lenstd = 1.72;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 1.94;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 9)
	{
		if (a2 == 9)
		{
			lenstd = 1.42;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 14)
		{
			lenstd = 1.56;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 15)
		{
			lenstd = 1.56;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 16)
		{
			lenstd = 2.10;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 17)
		{
			lenstd = 1.66;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 35)
		{
			lenstd = 1.78;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 1.87;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 14)
	{
		if (a2 == 14)
		{
			lenstd = 2.34;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 15)
		{
			lenstd = 2.27;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 16)
		{
			lenstd = 2.10;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 17)
		{
			lenstd = 2.04;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 35)
		{
			lenstd = 2.16;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 2.40;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 15)
	{
		if (a2 == 15)
		{
			lenstd = 2.21;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 17)
		{
			lenstd = 2.04;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 35)
		{
			lenstd = 2.22;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 2.43;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 16)
	{
		if (a2 == 16)
		{
			lenstd = 2.04;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 17)
		{
			lenstd = 2.01;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 35)
		{
			lenstd = 2.25;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 2.34;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 17)
	{
		if (a2 == 17)
		{
			lenstd = 1.99;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 35)
		{
			lenstd = 2.14;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 2.43;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 35)
	{
		if (a2 == 35)
		{
			lenstd = 2.28;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
		if (a2 == 53)
		{
			lenstd = 2.48;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}
	if (a1 == 53)
	{
		if (a2 == 53)
		{
			lenstd = 2.67;
			diff = (len - lenstd) / lenstd;
			if (diff <= negstd)
				if (bd < 1) bd = 1;
		}
	}

	return bd;
}
/********************************************************************************
Find minimum in a vector
********************************************************************************/
int findminelement(vector<int>& myarray)
{
	int num = myarray.at(0);
	for (unsigned int i = 0; i <= myarray.size() - 1; i++)
	{
		if (myarray.at(i) <= num)
		{
			num = myarray.at(i);
		}
	}
	return (num);
}
/********************************************************************************
Find maximum in a vector
********************************************************************************/
int findmaxelement(vector<int>& myarray)
{
	int num = myarray.at(0);
	for (unsigned int i = 0; i <= myarray.size() - 1; i++)
	{
		if (myarray.at(i) >= num)
		{
			num = myarray.at(i);
		}
	}
	return (num);
}
/********************************************************************************
Find minimum in a vector
********************************************************************************/
double findminelementd(vector<double>& myarray)
{
	double num = myarray.at(0);
	for (unsigned int i = 0; i <= myarray.size() - 1; i++)
	{
		if (myarray.at(i) <= num)
		{
			num = myarray.at(i);
		}
	}
	return (num);
}
/********************************************************************************
Find maximum in a vector
********************************************************************************/
double findmaxelementd(vector<double>& myarray)
{
	double num = myarray.at(0);
	for (unsigned int i = 0; i <= myarray.size() - 1; i++)
	{
		if (myarray.at(i) >= num)
		{
			num = myarray.at(i);
		}
	}
	return (num);
}
/******************************************************************************
Calcualte double factorial
******************************************************************************/
double d_fact(double n)
{
	double i;
	double dfact = 1.0;

	if (n == 0.0 || n == -1.0)
	{
		dfact = 1.0;
	}
	else
	{
		for (i = n; i >= 1.0; i = i - 2.0)
		{
			dfact = dfact * i;
		}
	}

	return dfact;
}
/******************************************************************************
Calcualte normalized constant.
******************************************************************************/
double norm_const_un(double orb_coeff, double cart_ang_x, double cart_ang_y, double cart_ang_z)
{
	double norm_cons, num1;

	num1 = 3.1415926;

	norm_cons = pow(2.0 * orb_coeff / num1, 0.75) * pow(4.0 * orb_coeff, (cart_ang_x + cart_ang_y + cart_ang_z) * 0.5) /
		pow(d_fact(2.0 * cart_ang_x - 1.0) * d_fact(2.0 * cart_ang_y - 1.0) * d_fact(2.0 * cart_ang_z - 1.0), 0.5);

	return norm_cons;
}
/******************************************************************************
Compute the cross product of two 3 dim vectors.
by Tian
x, y -- the two vector
z -- the result vector
******************************************************************************/
void crossprod(vector<double> &x, vector<double> &y, vector<double> &z)
{
        double num1;

        z.clear();

        num1 = x.at(1) * y.at(2) - x.at(2) * y.at(1);
        z.push_back(num1);
        num1 = x.at(2) * y.at(0) - x.at(0) * y.at(2);
        z.push_back(num1);
        num1 = x.at(0) * y.at(1) - x.at(1) * y.at(0);
        z.push_back(num1);

        return;
}
/******************************************************************************
calculate the coordinates of a projection point of a vector on another.

xx1 -- the first point
xx2 -- the second point
xx3 -- the third point
to get the fourth point s.t.
xx4 - xx1 = k (xx2 - xx1)
(xx3 - xx4) (xx2 - xx1) = 0
dimension is 3.
******************************************************************************/
void vec_project_point(vector<double> &xx1, vector<double> &xx2, vector<double> &xx3, vector<double> &xx4)
{
	xx4.clear();
	double norm, dotprod;
	double calnum;

	norm = 0.0;
	norm += (xx2.at(0) - xx1.at(0))*(xx2.at(0) - xx1.at(0));
	norm += (xx2.at(1) - xx1.at(1))*(xx2.at(1) - xx1.at(1));
	norm += (xx2.at(2) - xx1.at(2))*(xx2.at(2) - xx1.at(2));

	dotprod = 0.0;
	dotprod += (xx3.at(0) - xx2.at(0))*(xx2.at(0) - xx1.at(0));
	dotprod += (xx3.at(1) - xx2.at(1))*(xx2.at(1) - xx1.at(1));
	dotprod += (xx3.at(2) - xx2.at(2))*(xx2.at(2) - xx1.at(2));

	calnum = (xx2.at(0) - xx1.at(0))*dotprod / norm + xx2.at(0);
	xx4.push_back(calnum);
	calnum = (xx2.at(1) - xx1.at(1))*dotprod / norm + xx2.at(1);
	xx4.push_back(calnum);
	calnum = (xx2.at(2) - xx1.at(2))*dotprod / norm + xx2.at(2);
	xx4.push_back(calnum);

	return;
}
/******************************************************************************
calculate the coordinate of a point that a vector rotate around another

xx1 -- point 1
xx2 -- point 2
xx3 -- point 3
xxr satisfies
(xxr - xx4)(xx2-xx1) = 0
||xxr-xx4|| = ||xx3-xx4||
******************************************************************************/
void vec_rotation_point(vector<double> &xx1, vector<double> &xx2, vector<double> &xx3, double theta, vector<double> &xxr)
{
	xxr.clear();

	vector<double> xx4;
	vector<double> vv1, vv2, vv3;
	double norm1, norm2, calnum;

	vec_project_point(xx1, xx2, xx3, xx4);

	vv1.push_back(xx2.at(0) - xx1.at(0));
	vv1.push_back(xx2.at(1) - xx1.at(1));
	vv1.push_back(xx2.at(2) - xx1.at(2));
	vv2.push_back(xx3.at(0) - xx4.at(0));
	vv2.push_back(xx3.at(1) - xx4.at(1));
	vv2.push_back(xx3.at(2) - xx4.at(2));
	crossprod(vv1, vv2, vv3);

	norm1 = 0.0;
	norm1 += vv2.at(0)*vv2.at(0);
	norm1 += vv2.at(1)*vv2.at(1);
	norm1 += vv2.at(2)*vv2.at(2);
	norm1 = sqrt(norm1);
	norm2 = 0.0;
	norm2 += vv3.at(0)*vv3.at(0);
	norm2 += vv3.at(1)*vv3.at(1);
	norm2 += vv3.at(2)*vv3.at(2);
	norm2 = sqrt(norm2);

	vv3.at(0) = vv3.at(0)*norm1 / norm2;
	vv3.at(1) = vv3.at(1)*norm1 / norm2;
	vv3.at(2) = vv3.at(2)*norm1 / norm2;

	calnum = vv2.at(0)*cos(theta) + vv3.at(0)*sin(theta);
	xxr.push_back(xx4.at(0) + calnum);
	calnum = vv2.at(1)*cos(theta) + vv3.at(1)*sin(theta);
	xxr.push_back(xx4.at(1) + calnum);
	calnum = vv2.at(2)*cos(theta) + vv3.at(2)*sin(theta);
	xxr.push_back(xx4.at(2) + calnum);

	vv1.clear();
	vv2.clear();
	vv3.clear();
	xx4.clear();
	return;
}
/********************************************************************************
nuclear wave function.
harmonic oscillator wave function.
Hermite polynomial HN_{n+1}= 2xHN_n - HN'_n
HN'_n= 2nHN_{n-1}
by Tian
This function was written in spring 2015.
It might be used in initial condition sampling for gpv-namd.
It has never been used, so need to be tested before use.
********************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
double wf_herm(double coe, double x, int n)
{
	int i;
	double numh, num1;
	double hn, herm;
	vector<double> HN;

	HN.push_back(1.0);
	HN.push_back(2.0*x);
	if (n >= 2)
	{
		for (i = 2; i <= n; i++)
		{
			num1 = 2.0*x*HN.at(i - 1) - 2.0*inttodouble(i - 1)*HN.at(i - 2);
			HN.push_back(num1);
		}
	}
	hn = HN.at(n);
	// harmonic oscillator wave function.
	numh = coe*hn*exp(-x*x*0.5);
	// the density (probability).
	herm = numh*numh;

	HN.clear();
	return herm;
}
/******************************************************************************
calculate the determinant of a square matrix from gsl library using LU decom
by Tian
******************************************************************************/
double getmtdet(gsl_matrix * mt)
{
	int i, j;
	double det;
	int signum;
	gsl_permutation * p = gsl_permutation_calloc(mt->size1);
	gsl_matrix * tmpmt = gsl_matrix_alloc(mt->size1, mt->size2);

	if (mt->size1 != mt->size2)
	{
		cout << "error 0002.cpp getmtdet" << endl;
		return 0.0;
	}
	// copy the elements to a new matrix.
	for (i = 0; i <= mt->size1 - 1; i++)
	{
		for (j = 0; j <= mt->size2 - 1; j++)
		{
			gsl_matrix_set(tmpmt, i, j, gsl_matrix_get(mt, i, j));
		}
	}
	// calculate the det.
	gsl_linalg_LU_decomp(tmpmt, p, &signum);
	det = gsl_linalg_LU_det(tmpmt, signum);

	gsl_permutation_free(p);
	gsl_matrix_free(tmpmt);

	return det;
}
/******************************************************************************
Linear mapping from one vector to another.
The matrix should be a ***square matrix***.
by Tian
mt -- the transform matrix
x -- the initial vector
y -- the output vector
dim -- dim of x, y and mt
******************************************************************************/
void linmapping(gsl_matrix* mt, vector<double> &x, vector<double> &y, int dim)
{
        int i, j;
        double num1, num2;

        y.clear();
        for (i = 0; i <= dim - 1; i++)
        {
                num1 = 0.0; 
                for (j = 0; j <= dim - 1; j++)
                {
                        num2 = gsl_matrix_get(mt, i, j);
                        num1 = num1 + num2 * x.at(j);
                }
                y.push_back(num1);
        }

        return;
}
/******************************************************************************
Compute the inverse of a 3 dim matrix.
by Tian
mt -- the input matrix
invertmt -- the inversed matrix
******************************************************************************/
void inversemt(gsl_matrix * mt, gsl_matrix * invertmt)
{
	double numdet, num1, num2, num3, num4, numcal;

	gsl_matrix_set_zero(invertmt);

	numdet = getmtdet(mt);
	if (abs(numdet) <= 0.000001) // need to modify
	{
		goto error;
	}

	num1 = gsl_matrix_get(mt, 1, 1);
	num2 = gsl_matrix_get(mt, 2, 2);
	num3 = gsl_matrix_get(mt, 1, 2);
	num4 = gsl_matrix_get(mt, 2, 1);
	numcal = (num1 * num2 - num3 * num4) / numdet;
	gsl_matrix_set(invertmt, 0, 0, numcal);

	num1 = gsl_matrix_get(mt, 0, 2);
	num2 = gsl_matrix_get(mt, 2, 1);
	num3 = gsl_matrix_get(mt, 0, 1);
	num4 = gsl_matrix_get(mt, 2, 2);
	numcal = (num1 * num2 - num3 * num4) / numdet;
	gsl_matrix_set(invertmt, 0, 1, numcal);

	num1 = gsl_matrix_get(mt, 0, 1);
	num2 = gsl_matrix_get(mt, 1, 2);
	num3 = gsl_matrix_get(mt, 0, 2);
	num4 = gsl_matrix_get(mt, 1, 1);
	numcal = (num1 * num2 - num3 * num4) / numdet;
	gsl_matrix_set(invertmt, 0, 2, numcal);

	num1 = gsl_matrix_get(mt, 1, 2);
	num2 = gsl_matrix_get(mt, 2, 0);
	num3 = gsl_matrix_get(mt, 1, 0);
	num4 = gsl_matrix_get(mt, 2, 2);
	numcal = (num1 * num2 - num3 * num4) / numdet;
	gsl_matrix_set(invertmt, 1, 0, numcal);

	num1 = gsl_matrix_get(mt, 0, 0);
	num2 = gsl_matrix_get(mt, 2, 2);
	num3 = gsl_matrix_get(mt, 0, 2);
	num4 = gsl_matrix_get(mt, 2, 0);
	numcal = (num1 * num2 - num3 * num4) / numdet;
	gsl_matrix_set(invertmt, 1, 1, numcal);

	num1 = gsl_matrix_get(mt, 0, 2);
	num2 = gsl_matrix_get(mt, 1, 0);
	num3 = gsl_matrix_get(mt, 0, 0);
	num4 = gsl_matrix_get(mt, 1, 2);
	numcal = (num1 * num2 - num3 * num4) / numdet;
	gsl_matrix_set(invertmt, 1, 2, numcal);

	num1 = gsl_matrix_get(mt, 1, 0);
	num2 = gsl_matrix_get(mt, 2, 1);
	num3 = gsl_matrix_get(mt, 1, 1);
	num4 = gsl_matrix_get(mt, 2, 0);
	numcal = (num1 * num2 - num3 * num4) / numdet;
	gsl_matrix_set(invertmt, 2, 0, numcal);

	num1 = gsl_matrix_get(mt, 0, 1);
	num2 = gsl_matrix_get(mt, 2, 0);
	num3 = gsl_matrix_get(mt, 0, 0);
	num4 = gsl_matrix_get(mt, 2, 1);
	numcal = (num1 * num2 - num3 * num4) / numdet;
	gsl_matrix_set(invertmt, 2, 1, numcal);

	num1 = gsl_matrix_get(mt, 0, 0);
	num2 = gsl_matrix_get(mt, 1, 1);
	num3 = gsl_matrix_get(mt, 0, 1);
	num4 = gsl_matrix_get(mt, 1, 0);
	numcal = (num1 * num2 - num3 * num4) / numdet;
	gsl_matrix_set(invertmt, 2, 2, numcal);

	return;
error: cout << "inversemt error!\n";
}
/******************************************************************************
Calculate the average
by Tian
******************************************************************************/
double cal_average(vector<double>& aa)
{
	int ave = 0.0;

	for (int i = 0; i <= aa.size() - 1; i++)
	{
		ave += aa.at(i);
	}
	ave /= inttodouble(aa.size());

	return ave;
}

#endif
