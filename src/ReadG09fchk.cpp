/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "GenFunc.h"
#include "ReadG09fchk.h"
#include "ReadG09log.h"

using namespace std;
using namespace arma;
/*****************************************************************************
Constructor
******************************************************************************/
readg09fchk::readg09fchk()
{
}
/*****************************************************************************
Destructor
******************************************************************************/
readg09fchk::~readg09fchk()
{

}
/*****************************************************************************
get inform
******************************************************************************/
int readg09fchk::getCharge(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Charge")
			{
				num = stringtoint(word.at(2));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform
******************************************************************************/
int readg09fchk::getMultiplicity(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Multiplicity")
			{
				num = stringtoint(word.at(2));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform
******************************************************************************/
int readg09fchk::getNumber_of_atoms(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;
	
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Number" && word.at(2) == "atoms")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform
******************************************************************************/
int readg09fchk::getNumber_of_electrons(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Number" && word.at(2) == "electrons")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform
******************************************************************************/
int readg09fchk::getNumber_of_alpha_electrons(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Number" && word.at(2) == "alpha" && word.at(3) == "electrons")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform
******************************************************************************/
int readg09fchk::getNumber_of_beta_electrons(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Number" && word.at(2) == "beta" && word.at(3) == "electrons")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform
******************************************************************************/
int readg09fchk::getNumber_of_basis_functions(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Number" && word.at(2) == "basis" && word.at(3) == "functions")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform
******************************************************************************/
int readg09fchk::getNumber_of_contracted_shells(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Number" && word.at(2) == "contracted" && word.at(3) == "shells")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform
******************************************************************************/
int readg09fchk::getNumber_of_primitive_shells(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Number" && word.at(2) == "primitive" && word.at(3) == "shells")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get info
******************************************************************************/
void readg09fchk::getAtomicNumbers(string filename, vector<int>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	int getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Atomic" && word.at(1) == "numbers")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info
******************************************************************************/
void readg09fchk::getNuclearCharges(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Nuclear" && word.at(1) == "charges")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info
******************************************************************************/
void readg09fchk::getCurrentCoordinates(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Current" && word.at(1) == "cartesian" && word.at(2) == "coordinates")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info
******************************************************************************/
void readg09fchk::getIntegeratomicweights(string filename, vector<int>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	int getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Integer" && word.at(1) == "atomic" && word.at(2) == "weights")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getRealatomicweights(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Real" && word.at(1) == "atomic" && word.at(2) == "weights")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info I
******************************************************************************/
void readg09fchk::getShelltypes(string filename, vector<int>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	int getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Shell" && word.at(1) == "types")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info I
******************************************************************************/
void readg09fchk::getNumberofprimitivespershell(string filename, vector<int>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	int getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Number" && word.at(2) == "primitives" && word.at(4) == "shell")
			{
				num = stringtoint(word.at(7));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info I
******************************************************************************/
void readg09fchk::getShelltoatommap(string filename, vector<int>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	int getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Shell" && word.at(2) == "atom" && word.at(3) == "map")
			{
				num = stringtoint(word.at(6));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getPrimitiveexponents(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Primitive" && word.at(1) == "exponents")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getContractioncoefficients(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Contraction" && word.at(1) == "coefficients")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getSPContractioncoefficients(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "P(S=P)" && word.at(1) == "Contraction" && word.at(2) == "coefficients")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getCoordinatesofeachshell(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Coordinates" && word.at(2) == "each" && word.at(3) == "shell")
			{
				num = stringtoint(word.at(6));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
This coordinate is not used for generating cubes.
******************************************************************************/
void readg09fchk::getConstraintStructure(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Constraint" && word.at(1) == "Structure")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get inform I
******************************************************************************/
double readg09fchk::getVirialRatio(string filename)
{
	ifstream in_data;
	vector<string> word;
	double num = 1.0;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Virial" && word.at(1) == "Ratio")
			{
				num = stringtodouble(word.at(3));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
double readg09fchk::getSCFEnergy(string filename)
{
	ifstream in_data;
	vector<string> word;
	double num = 1.0;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "SCF" && word.at(1) == "Energy")
			{
				num = stringtodouble(word.at(3));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
double readg09fchk::getCISEnergy(string filename)
{
	ifstream in_data;
	vector<string> word;
	double num = 1.0;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "CIS" && word.at(1) == "Energy")
			{
				num = stringtodouble(word.at(3));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
double readg09fchk::getTotalEnergy(string filename)
{
	ifstream in_data;
	vector<string> word;
	double num = 1.0;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Total" && word.at(1) == "Energy")
			{
				num = stringtodouble(word.at(3));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
double readg09fchk::getPostSCFwavefunctionnorm(string filename)
{
	ifstream in_data;
	vector<string> word;
	double num = 1.0;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Post-SCF" && word.at(1) == "wavefunction")
			{
				num = stringtodouble(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
double readg09fchk::getRMSForce(string filename)
{
	ifstream in_data;
	vector<string> word;
	double num = 1.0;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "RMS" && word.at(1) == "Force")
			{
				num = stringtodouble(word.at(3));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
double readg09fchk::getRMSDensity(string filename)
{
	ifstream in_data;
	vector<string> word;
	double num = 1.0;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "RMS" && word.at(1) == "Density")
			{
				num = stringtodouble(word.at(3));
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getAlphaOrbitalEnergies(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Alpha" && word.at(1) == "Orbital" && word.at(2) == "Energies")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getAlphaMOcoefficients(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Alpha" && word.at(1) == "MO" && word.at(2) == "coefficients")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getBetaOrbitalEnergies(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Beta" && word.at(1) == "Orbital" && word.at(2) == "Energies")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getBetaMOcoefficients(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Beta" && word.at(1) == "MO" && word.at(2) == "coefficients")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getTotalSCFDensity(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Total" && word.at(1) == "SCF" && word.at(2) == "Density")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getSpinSCFDensity(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Spin" && word.at(1) == "SCF" && word.at(2) == "Density")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getTotalCIRho1Density(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Total" && word.at(1) == "CI" && word.at(2) == "Rho(1)")
			{
				num = stringtoint(word.at(6));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getTotalCIDensity(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Total" && word.at(1) == "CI" && word.at(2) == "Density")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getQEqcouplingtensors(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "QEq" && word.at(1) == "coupling" && word.at(2) == "tensors")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getMullikenCharges(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Mulliken" && word.at(1) == "Charges")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getCartesianGradient(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Cartesian" && word.at(1) == "Gradient")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getDipoleMoment(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "Dipole" && word.at(1) == "Moment")
			{
				num = stringtoint(word.at(4));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09fchk::getETranstatevalues(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	double getnum;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "ETran" && word.at(1) == "state" && word.at(2) == "values")
			{
				num = stringtoint(word.at(5));
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}








/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::CurrentCoordinates2xyz(string filename, string outdir)
{
	int natoms;
	vector<int> atn;
	vector<double> rr;
	ofstream out_data;
	string outfile;

	natoms = getNumber_of_atoms(filename);
	getAtomicNumbers(filename, atn);
	getCurrentCoordinates(filename, rr);

	outfile = outdir;
	outfile.append("/fchk2coord.xyz");
	cout << "Write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setw(4) << natoms << endl;
	out_data << "ANG   " << "0" << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << rr.at(3 * i) * CON_AU_LEN;
		out_data << setw(12) << rr.at(3 * i + 1) * CON_AU_LEN;
		out_data << setw(12) << rr.at(3 * i + 2) * CON_AU_LEN;
		out_data << endl;
	}
	out_data.close();

	atn.clear();
	rr.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::CurrentCoordinates2gjf(string filename, string outdir)
{
	int natoms;
	vector<int> atn;
	vector<double> rr;
	ofstream out_data;
	string outfile;

	natoms = getNumber_of_atoms(filename);
	getAtomicNumbers(filename, atn);
	getCurrentCoordinates(filename, rr);

	outfile = outdir;
	outfile.append("/fchk2coord.gjf");
	cout << "Write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << "%chk=fchk2coord.chk" << endl;
	out_data << "%rwf=fchk2coord.rwf" << endl;
	out_data << "%save" << endl;
	out_data << "#p hf sto-3g" << endl;
	out_data << endl;
	out_data << "fchk2coord" << endl;
	out_data << endl;
	out_data << " 0 1" << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << rr.at(3 * i) * CON_AU_LEN;
		out_data << setw(12) << rr.at(3 * i + 1) * CON_AU_LEN;
		out_data << setw(12) << rr.at(3 * i + 2) * CON_AU_LEN;
		out_data << endl;
	}
	out_data << endl;
	out_data.close();

	atn.clear();
	rr.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::WriteMullikenCharges(string filename, string outdir)
{
	ofstream out_data;
	int natoms;
	vector<double> mc;
	string outfile;

	natoms = getNumber_of_atoms(filename);
	getMullikenCharges(filename, mc);

	outfile = outdir;
	outfile.append("/fchk2MullikenCharges.txt");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << fixed << showpoint;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(12) << mc.at(i) << endl;
	}
	out_data.close();

	mc.clear();
}
/*****************************************************************************
convert info
This function is for Restricted Closed and Open Shell system.
******************************************************************************/
void readg09fchk::fchk2wfxRestrictClosedShell(string filename, string outdir)
{
	ofstream out_data;
	string outfile;

	outfile = outdir;
	outfile.append("/fchk2wfx");
	outfile.append(".wfx");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(8);
	out_data << scientific;
	out_data << "<Title>" << endl;
	out_data << " fchk2wfx" << endl;
	out_data << "</Title>" << endl;
	out_data << "<Keywords>" << endl;
	out_data << " GTO" << endl;
	out_data << "</Keywords>" << endl;
	out_data << "<Number of Nuclei>" << endl;
	int natoms = getNumber_of_atoms(filename);
	out_data << setw(5) << natoms << endl;
	out_data << "</Number of Nuclei>" << endl;

	out_data << "<Number of Occupied Molecular Orbitals>" << endl;
	int nbasis = getNumber_of_basis_functions(filename);
	out_data << setw(5) << nbasis << endl;
	out_data << "</Number of Occupied Molecular Orbitals>" << endl;

	out_data << "<Number of Perturbations>" << endl;
	out_data << setw(5) << 0 << endl;
	out_data << "</Number of Perturbations>" << endl;

	out_data << "<Net Charge>" << endl;
	out_data << setw(5) << getCharge(filename) << endl;
	out_data << "</Net Charge>" << endl;

	out_data << "<Number of Electrons>" << endl;
	out_data << setw(5) << getNumber_of_electrons(filename) << endl;
	out_data << "</Number of Electrons>" << endl;

	out_data << "<Number of Alpha Electrons>" << endl;
	out_data << setw(5) << getNumber_of_alpha_electrons(filename) << endl;
	out_data << "</Number of Alpha Electrons>" << endl;

	out_data << "<Number of Beta Electrons>" << endl;
	out_data << setw(5) << getNumber_of_beta_electrons(filename) << endl;
	out_data << "</Number of Beta Electrons>" << endl;

	out_data << "<Electronic Spin Multiplicity>" << endl;
	out_data << setw(5) << getMultiplicity(filename) << endl;
	out_data << "</Electronic Spin Multiplicity>" << endl;

	out_data << "<Number of Core Electrons>" << endl;
	out_data << setw(5) << 0 << endl;
	out_data << "</Number of Core Electrons>" << endl;

	out_data << "<Nuclear Names>" << endl;
	vector<int> atn;
	getAtomicNumbers(filename, atn);
	for (int i = 0; i <= natoms - 1; i++)
	{
		string ww;
		vector<string> atsym;
		getatsymsym(inttostring(atn.at(i)), atsym);
		ww = atsym.at(0);
		ww.append(inttostring(i + 1));
		out_data << setw(5) << ww << endl;
	}
	out_data << "</Nuclear Names>" << endl;

	out_data << "<Atomic Numbers>" << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i) << endl;
	}
	out_data << "</Atomic Numbers>" << endl;

	out_data << "<Nuclear Charges>" << endl;
	vector<double> atcharge;
	getNuclearCharges(filename, atcharge);
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(20) << atcharge.at(i) << endl;
	}
	out_data << "</Nuclear Charges>" << endl;

	out_data << "<Nuclear Cartesian Coordinates>" << endl;
	vector<double> coord;
	getCurrentCoordinates(filename, coord);
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(20) << coord.at(3 * i);
		out_data << setw(20) << coord.at(3 * i + 1);
		out_data << setw(20) << coord.at(3 * i + 2);
		out_data << endl;
	}
	out_data << "</Nuclear Cartesian Coordinates>" << endl;

	out_data << "<Number of Primitives>" << endl;
	vector<int> shelltypes, nppershell, shellatm;
	vector<int> pricenters, pritypes;
	vector<double> pexp,  ccoe,  ccoep;
	vector<double> priexp, contractcoe;
	vector<double> MOcoe;
	vector<int> bs2pri;
	vector<double> normconst;
	int lb;
	getShelltypes(filename, shelltypes);
	getNumberofprimitivespershell(filename, nppershell);
	getShelltoatommap(filename, shellatm);
	getPrimitiveexponents(filename, pexp);
	getContractioncoefficients(filename, ccoe);
	getSPContractioncoefficients(filename, ccoep);
	getAlphaMOcoefficients(filename, MOcoe);
	lb = 0;
	for (int i = 0; i <= shelltypes.size() - 1; i++)
	{
		if (shelltypes.at(i) == 0)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(1);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb+j), 0, 0, 0));
			}
			lb += nppershell.at(i);
			bs2pri.push_back(nppershell.at(i));
		}
		if (shelltypes.at(i) == 1)
		{
			
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(2);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(3);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(4);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == -1)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(1);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(2);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(3);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(4);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		// not right for 5d orbitals.
		if (shelltypes.at(i) == -2) // 5d
		{
			cout << "ERROR" << endl;
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(5);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(6);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(7);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(8);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(9);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(10);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == 2) // 6d
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(5);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(6);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(7);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(8);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(9);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(10);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == -3) // 7f
		{
			cout << "ERROR" << endl;
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(11);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 3, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(12);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 3, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(13);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 3));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(14);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(15);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(16);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(17);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(18);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(19);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(20);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == 3) // 10f
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(11);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 3, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(12);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 3, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(13);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 3));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(14);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(15);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(16);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(17);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(18);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(19);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(20);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
	}
	out_data << setw(5) << pricenters.size() << endl;
	out_data << "</Number of Primitives>" << endl;

	out_data << "<Primitive Centers>" << endl;
	for (int i = 0; i <= pricenters.size() - 1; i++)
	{
		out_data << setw(20) << pricenters.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Centers>" << endl;

	out_data << "<Primitive Types>" << endl;
	for (int i = 0; i <= pritypes.size() - 1; i++)
	{
		out_data << setw(20) << pritypes.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Types>" << endl;

	out_data << "<Primitive Exponents>" << endl;
	for (int i = 0; i <= pritypes.size() - 1; i++)
	{
		out_data << setw(20) << priexp.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Exponents>" << endl;

	out_data << "<Molecular Orbital Occupation Numbers>" << endl;
	int nelectron_alpha = getNumber_of_alpha_electrons(filename);
	int nelectron_beta = getNumber_of_beta_electrons(filename);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		if (i >= nelectron_alpha && i >= nelectron_beta)
		{
			out_data << setw(20) << 0.0 << endl;
		}
		else
		{
			double tmpnum = 0.0;
			if (i <= nelectron_alpha - 1) tmpnum += 1.0;
			if (i <= nelectron_beta - 1) tmpnum += 1.0;
			out_data << setw(20) << tmpnum << endl;
		}
	}
	out_data << "</Molecular Orbital Occupation Numbers>" << endl;

	out_data << "<Molecular Orbital Energies>" << endl;
	vector<double> orbena, orbenb;
	getAlphaOrbitalEnergies(filename, orbena);
	getBetaOrbitalEnergies(filename, orbenb);
	for (int i = 0; i <= orbena.size() - 1; i++)
	{
		out_data << setw(20) << orbena.at(i) << endl;
	}
	out_data << "</Molecular Orbital Energies>" << endl;

	out_data << "<Molecular Orbital Spin Types>" << endl;
	for (int i = 0; i <= orbena.size() - 1; i++)
	{
		out_data << setw(20) << "Alpha and Beta" << endl;
	}
	out_data << "</Molecular Orbital Spin Types>" << endl;

	out_data << "<Molecular Orbital Primitive Coefficients>" << endl;
	vec coemolorb(contractcoe.size());
	vec coecontract(contractcoe.size());
	vec prodcoe(contractcoe.size());
	mat coemo(nbasis, nbasis);
	mat coelarge(nbasis, contractcoe.size());

	for (int i = 0; i <= contractcoe.size() - 1; i++)
	{
		coecontract(i) = contractcoe.at(i);
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = MOcoe.at(i*nbasis + j);
		}
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		int m = 0;
		for (int j = 0; j <= nbasis - 1; j++)
		{
			for (int k = 0; k <= bs2pri.at(j) - 1; k++)
			{
				coelarge(i, m) = coemo(i, j);
				m++;
			}
		}
	}
	//coemo.save("coemonto.txt", raw_ascii);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			coemolorb(j) = coelarge(i, j);
		}
		prodcoe = coemolorb%coecontract;
		out_data << "<MO Number>" << endl;
		out_data << i + 1 << endl;
		out_data << "</MO Number>" << endl;
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			out_data << setw(20) << prodcoe.at(j)*normconst.at(j);
			if (j % 5 == 4) out_data << endl;
		}
		out_data << endl;
	}
	out_data << "</Molecular Orbital Primitive Coefficients>" << endl;
	
	out_data << "<Energy = T + Vne + Vee + Vnn>" << endl;
	out_data << setw(20) << getTotalEnergy(filename) << endl;
	out_data << "</Energy = T + Vne + Vee + Vnn>" << endl;

	out_data << "<Virial Ratio (-V/T)>" << endl;
	out_data << setw(20) << getVirialRatio(filename) << endl;
	out_data << "</Virial Ratio (-V/T)>" << endl;

	out_data.close();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::ntofchk2wfx(string filename, string outdir, string keyword, mat LL, vec s_eigen, string spintype2)
{
	ofstream out_data;
	string outfile;

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-");
	outfile.append(spintype2);
	outfile.append("-fchk2wfx.wfx");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(8);
	out_data << scientific;
	out_data << "<Title>" << endl;
	out_data << " fchk2wfx" << endl;
	out_data << "</Title>" << endl;
	out_data << "<Keywords>" << endl;
	out_data << " GTO" << endl;
	out_data << "</Keywords>" << endl;
	out_data << "<Number of Nuclei>" << endl;
	int natoms = getNumber_of_atoms(filename);
	out_data << setw(5) << natoms << endl;
	out_data << "</Number of Nuclei>" << endl;

	out_data << "<Number of Occupied Molecular Orbitals>" << endl;
	int nbasis = getNumber_of_basis_functions(filename);
	out_data << setw(5) << nbasis << endl;
	out_data << "</Number of Occupied Molecular Orbitals>" << endl;

	out_data << "<Number of Perturbations>" << endl;
	out_data << setw(5) << 0 << endl;
	out_data << "</Number of Perturbations>" << endl;

	out_data << "<Net Charge>" << endl;
	out_data << setw(5) << getCharge(filename) << endl;
	out_data << "</Net Charge>" << endl;

	out_data << "<Number of Electrons>" << endl;
	out_data << setw(5) << getNumber_of_electrons(filename) << endl;
	out_data << "</Number of Electrons>" << endl;

	out_data << "<Number of Alpha Electrons>" << endl;
	out_data << setw(5) << getNumber_of_alpha_electrons(filename) << endl;
	out_data << "</Number of Alpha Electrons>" << endl;

	out_data << "<Number of Beta Electrons>" << endl;
	out_data << setw(5) << getNumber_of_beta_electrons(filename) << endl;
	out_data << "</Number of Beta Electrons>" << endl;

	out_data << "<Electronic Spin Multiplicity>" << endl;
	out_data << setw(5) << getMultiplicity(filename) << endl;
	out_data << "</Electronic Spin Multiplicity>" << endl;

	out_data << "<Number of Core Electrons>" << endl;
	out_data << setw(5) << 0 << endl;
	out_data << "</Number of Core Electrons>" << endl;

	out_data << "<Nuclear Names>" << endl;
	vector<int> atn;
	getAtomicNumbers(filename, atn);
	for (int i = 0; i <= natoms - 1; i++)
	{
		string ww;
		vector<string> atsym;
		getatsymsym(inttostring(atn.at(i)), atsym);
		ww = atsym.at(0);
		ww.append(inttostring(i + 1));
		out_data << setw(5) << ww << endl;
	}
	out_data << "</Nuclear Names>" << endl;

	out_data << "<Atomic Numbers>" << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i) << endl;
	}
	out_data << "</Atomic Numbers>" << endl;

	out_data << "<Nuclear Charges>" << endl;
	vector<double> atcharge;
	getNuclearCharges(filename, atcharge);
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(20) << atcharge.at(i) << endl;
	}
	out_data << "</Nuclear Charges>" << endl;

	out_data << "<Nuclear Cartesian Coordinates>" << endl;
	vector<double> coord;
	getCurrentCoordinates(filename, coord);
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(20) << coord.at(3 * i);
		out_data << setw(20) << coord.at(3 * i + 1);
		out_data << setw(20) << coord.at(3 * i + 2);
		out_data << endl;
	}
	out_data << "</Nuclear Cartesian Coordinates>" << endl;
	
	out_data << "<Number of Primitives>" << endl;
	vector<int> shelltypes, nppershell, shellatm;
	vector<int> pricenters, pritypes;
	vector<double> pexp, ccoe, ccoep;
	vector<double> priexp, contractcoe;
	vector<double> MOcoe;
	vector<int> bs2pri;
	vector<double> normconst;
	int lb;
	getShelltypes(filename, shelltypes);
	getNumberofprimitivespershell(filename, nppershell);
	getShelltoatommap(filename, shellatm);
	getPrimitiveexponents(filename, pexp);
	getContractioncoefficients(filename, ccoe);
	getSPContractioncoefficients(filename, ccoep);
	getAlphaMOcoefficients(filename, MOcoe);
	lb = 0;
	for (int i = 0; i <= shelltypes.size() - 1; i++)
	{
		if (shelltypes.at(i) == 0)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(1);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 0));
			}
			lb += nppershell.at(i);
			bs2pri.push_back(nppershell.at(i));
		}
		if (shelltypes.at(i) == 1)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(2);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(3);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(4);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == -1)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(1);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(2);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(3);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(4);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		// May not right for d orbitals.
		if (shelltypes.at(i) == -2) // 5d
		{
			cout << "ERROR" << endl;
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(5);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(6);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(7);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(8);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(9);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(10);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == 2) // 6d
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(5);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(6);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(7);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(8);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(9);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(10);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == -3) // 7f
		{
			cout << "ERROR" << endl;
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(11);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 3, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(12);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 3, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(13);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 3));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(14);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(15);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(16);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(17);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(18);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(19);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(20);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == 3) // 10f
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(11);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 3, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(12);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 3, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(13);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 3));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(14);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(15);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(16);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(17);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(18);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(19);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(20);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
	}
	out_data << setw(5) << pricenters.size() << endl;
	out_data << "</Number of Primitives>" << endl;

	out_data << "<Primitive Centers>" << endl;
	for (int i = 0; i <= pricenters.size() - 1; i++)
	{
		out_data << setw(20) << pricenters.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Centers>" << endl;

	out_data << "<Primitive Types>" << endl;
	for (int i = 0; i <= pritypes.size() - 1; i++)
	{
		out_data << setw(20) << pritypes.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Types>" << endl;

	out_data << "<Primitive Exponents>" << endl;
	for (int i = 0; i <= pritypes.size() - 1; i++)
	{
		out_data << setw(20) << priexp.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Exponents>" << endl;

	out_data << "<Molecular Orbital Occupation Numbers>" << endl;
	for (int i = 0; i <= s_eigen.n_elem - 1; i++)
	{
		if (spintype2 == "NTO")
		{
			out_data << setw(20) << sqrt(2)*s_eigen(i) << endl;
		}
		else
		{
			out_data << setw(20) << s_eigen(i) << endl;
		}
	}
	out_data << "</Molecular Orbital Occupation Numbers>" << endl;

	out_data << "<Molecular Orbital Energies>" << endl;
	for (int i = 0; i <= s_eigen.n_elem - 1; i++)
	{
		if (spintype2 == "NTO")
		{
			out_data << setw(20) << sqrt(2)*s_eigen(i) << endl;
		}
		else
		{
			out_data << setw(20) << s_eigen(i) << endl;
		}
	}
	out_data << "</Molecular Orbital Energies>" << endl;

	out_data << "<Molecular Orbital Spin Types>" << endl;
	for (int i = 0; i <= s_eigen.n_elem - 1; i++)
	{
		out_data << setw(20) << spintype2 << endl;
	}
	out_data << "</Molecular Orbital Spin Types>" << endl;

	out_data << "<Molecular Orbital Primitive Coefficients>" << endl;
	vec coemolorb(contractcoe.size());
	vec coecontract(contractcoe.size());
	vec prodcoe(contractcoe.size());
	mat coemo(nbasis, nbasis);
	mat coelarge(nbasis, contractcoe.size());

	for (int i = 0; i <= contractcoe.size() - 1; i++)
	{
		coecontract(i) = contractcoe.at(i);
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = MOcoe.at(i*nbasis + j);
		}
	}
	//if (spintype2 == "NTO") coemo = LL*coemo; // NTO  & user specified
	//if (spintype2 == "NO" || spintype2 == "NDO") coemo = LL; // NO, NDO
	coemo = LL*coemo;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		int m = 0;
		for (int j = 0; j <= nbasis - 1; j++)
		{
			for (int k = 0; k <= bs2pri.at(j) - 1; k++)
			{
				coelarge(i, m) = coemo(i, j);
				m++;
			}
		}
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			coemolorb(j) = coelarge(i, j);
		}
		prodcoe = coemolorb%coecontract;
		out_data << "<MO Number>" << endl;
		out_data << i + 1 << endl;
		out_data << "</MO Number>" << endl;
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			out_data << setw(20) << prodcoe.at(j)*normconst.at(j);
			if (j % 5 == 4) out_data << endl;
		}
		out_data << endl;
	}
	out_data << "</Molecular Orbital Primitive Coefficients>" << endl;

	out_data << "<Energy = T + Vne + Vee + Vnn>" << endl;
	out_data << setw(20) << getTotalEnergy(filename) << endl;
	out_data << "</Energy = T + Vne + Vee + Vnn>" << endl;

	out_data << "<Virial Ratio (-V/T)>" << endl;
	out_data << setw(20) << getVirialRatio(filename) << endl;
	out_data << "</Virial Ratio (-V/T)>" << endl;

	out_data.close();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computentoRCS(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis, nfc, nfv, noa, nva;
	string xpyfile, xnyfile, outfile;
	readg09log myreadlog;
	ifstream in_data;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");
	nfc = findinteger(logfilename, "NFC=");
	nfv = findinteger(logfilename, "NFV=");
	noa = findinteger(logfilename, "NOA=");
	nva = findinteger(logfilename, "NVA=");
	for (int k = 1; k <= nstates; k++)
	{
		string keyword = "state";
		keyword.append(inttostring(k));

		xpyfile = path;
		xpyfile.append("/pxpy-rt");
		xpyfile.append(inttostring(k));
		xpyfile.append("-a.txt");
		xnyfile = path;
		xnyfile.append("/pxny-rt");
		xnyfile.append(inttostring(k));
		xnyfile.append("-a.txt");
		cout << "read " << xpyfile << endl;
		cout << "read " << xnyfile << endl;
		in_data.open(xpyfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO X+Y file.");
#else
			cout << "NO X+Y file." << endl;
#endif
			return;
		}
		in_data.close();
		in_data.open(xnyfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO X-Y file.");
#else
			cout << "NO X-Y file." << endl;
#endif

			return;
		}
		in_data.close();

		mat XY1, XY2, XY;
		XY1.load(xpyfile.c_str(), raw_ascii);
		XY2.load(xnyfile.c_str(), raw_ascii);
		XY = 0.5*(XY1 + XY2);
		// SVD decomposition.
		mat U;
		mat V;
		vec s;
		svd(U, s, V, XY, "std");
		U = trans(U);
		V = trans(V);

		// PR_NTO;
		{
			double num1 = 0.0;
			double num2 = 0.0;
			for (int i = 0; i <= s.n_elem - 1; i++)
			{
				num1 += s(i)*s(i);
				num2 += s(i)*s(i)*s(i)*s(i);
			}
			cout << "PR_NTO = " << num1*num1 / num2 << endl;
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-TDM-O2V.txt");
		cout << "write " << outfile << endl;
		XY.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-SVD-S.txt");
		cout << "write " << outfile << endl;
		s.save(outfile.c_str(), raw_ascii);

		mat LL = zeros(nbasis, nbasis);
		for (int i = 0; i <= noa - 1; i++)
		{
			for (int j = 0; j <= noa - 1; j++)
			{
				LL(nfc + i, nfc + j) = U(noa - 1 - i, j);
			}
		}
		
		for (int i = 0; i <= noa - 1; i++)
		{
			for (int j = 0; j <= nva + nfv - 1; j++)
			{
				LL(nfc + noa + i, nfc + noa + j) = V(i, j);
			}
		}
		double num1, num3;
		for (int i = 0; i <= nbasis - 1; i++)
		{
			num1 = 0.0;
			for (int j = 0; j <= nbasis - 1; j++)
			{
				if (abs(LL(i, j)) > num1)
				{
					num1 = abs(LL(i, j));
					num3 = LL(i, j);
				}
			}
			if (num3 < 0)
			{
				for (int j = 0; j <= nbasis - 1; j++)
				{
					LL(i, j) = -LL(i, j);
				}
			}
			for (int j = 0; j <= nbasis - 1; j++)
			{
				if (LL(i, j) < 0.000001) LL(i, j) = 0.0;
			}
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-SVD-VEC.txt");
		cout << "write " << outfile << endl;
		LL.save(outfile.c_str(), raw_ascii);

		vec s_eigen = zeros(nbasis);
		for (int i = 0; i <= noa - 1; i++)
		{
			s_eigen(nfc + i) = s(noa - 1 - i);
		}
		for (int i = 0; i <= noa - 1; i++)
		{
			s_eigen(noa + nfc + i) = s(i);
		}

		ntofchk2wfx(fchkfilename, path, keyword, LL, s_eigen, "NTO");
	}
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computeNO(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis;
	double getnum;
	string dmfile, outfile, ssfile;
	vector<double> ciden, mocoe;
	readg09log myreadlog;
	ifstream in_data;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");
	getTotalCIDensity(fchkfilename, ciden);
	getAlphaMOcoefficients(fchkfilename, mocoe);
		
	vec eigval;
	mat eigvec;
	vec eigvalnew(nbasis);
	mat eigvecnew(nbasis, nbasis);
	vec eigvalss;
	mat eigvecss;
	mat ss(nbasis, nbasis);
	mat dmII(nbasis, nbasis);
	mat coemo(nbasis, nbasis);

	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = mocoe.at(i*nbasis + j);
		}
	}
	// Read Overlap Matrix
	ssfile = path;
	ssfile.append("/overlap.txt");
	cout << "read " << ssfile << endl;
	in_data.open(ssfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("No Overlap Matrix file.");
#else
		cout << "No Overlap Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	in_data.open(ssfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			ss(i, j) = getnum;
			ss(j, i) = getnum;
		}
	}
	in_data.close();
	
	arma::eig_sym(eigvalss, eigvecss, ss, "std");
	ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

	string keyword = "state";
	keyword.append("-current-");
	srand(time(0));
	keyword.append(inttostring(rand()%1000));

	int m = 0;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			dmII(i, j) = ciden.at(m);
			dmII(j, i) = ciden.at(m);
			m++;
		}
	}
	// Diagonalize
	dmII = ss*dmII*ss;
	arma::eig_sym(eigval, eigvec, dmII, "std");
	eigvec = trans(eigvec)*ss*trans(coemo);

	for (int i = 0; i <= nbasis - 1; i++)
	{
		eigvalnew(nbasis - 1 - i) = eigval(i);
		for (int j = 0; j <= nbasis - 1; j++)
		{
			eigvecnew(nbasis - 1 - i, j) = eigvec(i, j);
		}
	}

	outfile = path;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-NO-eigval.txt");
	cout << "write " << outfile << endl;
	eigvalnew.save(outfile.c_str(), raw_ascii);

	outfile = path;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-NO-eigvec.txt");
	cout << "write " << outfile << endl;
	eigvecnew.save(outfile.c_str(), raw_ascii);

	ntofchk2wfx(fchkfilename, path, keyword, eigvecnew, eigvalnew, "NO");

	mocoe.clear();
	ciden.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computerhoNO(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis;
	double getnum;
	string dmfile, outfile, ssfile;
	vector<double> mocoe;
	readg09log myreadlog;
	ifstream in_data;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");
	getAlphaMOcoefficients(fchkfilename, mocoe);

	vec eigval;
	mat eigvec;
	vec eigvalnew(nbasis);
	mat eigvecnew(nbasis, nbasis);
	vec eigvalss;
	mat eigvecss;
	mat ss(nbasis, nbasis);
	mat dmII(nbasis, nbasis);
	mat coemo(nbasis, nbasis);

	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = mocoe.at(i*nbasis + j);
		}
	}
	// Read Overlap Matrix
	ssfile = path;
	ssfile.append("/overlap.txt");
	cout << "read " << ssfile << endl;
	in_data.open(ssfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("No Overlap Matrix file.");
#else
		cout << "No Overlap Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	in_data.open(ssfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			ss(i, j) = getnum;
			ss(j, i) = getnum;
		}
	}
	in_data.close();

	arma::eig_sym(eigvalss, eigvecss, ss, "std");
	ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

	for (int k = 1; k <= nstates; k++)
	{
		string keyword = "state";
		keyword.append(inttostring(k));

		dmfile = path;
		dmfile.append("/pdmAO-");
		dmfile.append(inttostring(k));
		dmfile.append(".txt");
		cout << "read " << dmfile << endl;
		in_data.open(dmfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO Density Matrix file.");
#else
			cout << "NO Density Matrix file." << endl;
#endif
			return;
		}
		in_data.close();
		// Read density Matrix
		in_data.open(dmfile.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			for (int j = 0; j <= i; j++)
			{
				in_data >> getnum;
				dmII(i, j) = getnum;
				dmII(j, i) = getnum;
			}
		}
		in_data.close();
		// Diagonalize
		dmII = (ss*dmII*ss)*2.0;
		arma::eig_sym(eigval, eigvec, dmII, "std");
		eigvec = trans(eigvec)*ss*trans(coemo);

		for (int i = 0; i <= nbasis - 1; i++)
		{
			eigvalnew(nbasis - 1 - i) = eigval(i);
			for (int j = 0; j <= nbasis - 1; j++)
			{
				eigvecnew(nbasis - 1 - i, j) = eigvec(i, j);
			}
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-NO-eigval.txt");
		cout << "write " << outfile << endl;
		eigvalnew.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-NO-eigvec.txt");
		cout << "write " << outfile << endl;
		eigvecnew.save(outfile.c_str(), raw_ascii);

		ntofchk2wfx(fchkfilename, path, keyword, eigvecnew, eigvalnew, "NO");
	}

	mocoe.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computeNDO(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis;
	double getnum;
	string dmfile, outfile, ssfile;
	readg09log myreadlog;
	ifstream in_data;
	vector<double> scfden, mocoe, ciden;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");

	vec eigval;
	mat eigvec;
	vec eigvalss;
	mat eigvecss;
	mat dmII(nbasis, nbasis);
	mat ss(nbasis, nbasis);
	mat denscf(nbasis, nbasis);
	mat coemo(nbasis, nbasis);

	getAlphaMOcoefficients(fchkfilename, mocoe);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = mocoe.at(i*nbasis + j);
		}
	}

	getTotalSCFDensity(fchkfilename, scfden);
	int m = 0;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			denscf(i, j) = scfden.at(m);
			denscf(j, i) = scfden.at(m);
			m++;
		}
	}

	getTotalCIDensity(fchkfilename, ciden);
	m = 0;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			dmII(i, j) = ciden.at(m);
			dmII(j, i) = ciden.at(m);
			m++;
		}
	}

	// Read Overlap Matrix
	ssfile = path;
	ssfile.append("/overlap.txt");
	cout << "read " << ssfile << endl;
	in_data.open(ssfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("No Overlap Matrix file.");
#else
		cout << "No Overlap Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	in_data.open(ssfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			ss(i, j) = getnum;
			ss(j, i) = getnum;
		}
	}
	in_data.close();
	arma::eig_sym(eigvalss, eigvecss, ss, "std");
	ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

	string keyword = "state-current-";
	srand(time(0));
	keyword.append(inttostring(rand()%1000));

	// Diagonalize
	dmII = ss*(dmII - denscf)*ss;
	arma::eig_sym(eigval, eigvec, dmII, "std");
	eigvec = trans(eigvec)*ss*trans(coemo);

	outfile = path;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-NDO-eigval.txt");
	cout << "write " << outfile << endl;
	eigval.save(outfile.c_str(), raw_ascii);

	outfile = path;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-NDO-eigvec.txt");
	cout << "write " << outfile << endl;
	eigvec.save(outfile.c_str(), raw_ascii);

	ntofchk2wfx(fchkfilename, path, keyword, eigvec, eigval, "NDO");

	mocoe.clear();
	scfden.clear();
	ciden.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computerhoNDO(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis;
	double getnum;
	string dmfile, outfile, ssfile;
	readg09log myreadlog;
	ifstream in_data;
	vector<double> scfden, mocoe;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");

	vec eigval;
	mat eigvec;
	vec eigvalss;
	mat eigvecss;
	mat dmII(nbasis, nbasis);
	mat ss(nbasis, nbasis);
	mat denscf(nbasis, nbasis);
	mat coemo(nbasis, nbasis);

	getAlphaMOcoefficients(fchkfilename, mocoe);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = mocoe.at(i*nbasis + j);
		}
	}

	getTotalSCFDensity(fchkfilename, scfden);
	int m = 0;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			denscf(i, j) = scfden.at(m);
			denscf(j, i) = scfden.at(m);
			m++;
		}
	}
	// Read Overlap Matrix
	ssfile = path;
	ssfile.append("/overlap.txt");
	cout << "read " << ssfile << endl;
	in_data.open(ssfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("No Overlap Matrix file.");
#else
		cout << "No Overlap Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	in_data.open(ssfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			ss(i, j) = getnum;
			ss(j, i) = getnum;
		}
	}
	in_data.close();
	arma::eig_sym(eigvalss, eigvecss, ss, "std");
	ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

	for (int k = 1; k <= nstates; k++)
	{
		string keyword = "state";
		keyword.append(inttostring(k));

		dmfile = path;
		dmfile.append("/pdmAO-");
		dmfile.append(inttostring(k));
		dmfile.append(".txt");
		cout << "read " << dmfile << endl;
		in_data.open(dmfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO Density Matrix file.");
#else
			cout << "NO Density Matrix file." << endl;
#endif
			return;
		}
		in_data.close();
		// Read density Matrix
		in_data.open(dmfile.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			for (int j = 0; j <= i; j++)
			{
				in_data >> getnum;
				dmII(i, j) = getnum;
				dmII(j, i) = getnum;
			}
		}
		in_data.close();
		// Diagonalize
		dmII = ss*(2.0*dmII - denscf)*ss;
		//dmII = ss*(2.0*dmII)*ss;
		arma::eig_sym(eigval, eigvec, dmII, "std");
		eigvec = trans(eigvec)*ss*trans(coemo);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-NDO-eigval.txt");
		cout << "write " << outfile << endl;
		eigval.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-NDO-eigvec.txt");
		cout << "write " << outfile << endl;
		eigvec.save(outfile.c_str(), raw_ascii);

		ntofchk2wfx(fchkfilename, path, keyword, eigvec, eigval, "NDO");
	}
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::NTOvecconvert(string fchkfilename, string path)
{
	int nbasis;
	vector<double> coe1;
	nbasis = getNumber_of_basis_functions(fchkfilename);
	getAlphaOrbitalEnergies(fchkfilename, coe1);
	vec eigval(nbasis);
	mat eigvec = eye(nbasis, nbasis);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		eigval(i) = sqrt(abs(coe1.at(i)))/sqrt(2);
	}
	string keyword = "NNTO";
	ntofchk2wfx(fchkfilename, path, keyword, eigvec, eigval, "NTO");
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computeNTObyTDMAO(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis, nfc, nfv, noa, nva;
	int nocc, nvirt;
	double getnum;
	string dmfile, outfile, ssfile;
	readg09log myreadlog;
	ifstream in_data;
	vector<double> mocoe;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");
	nfc = findinteger(logfilename, "NFC=");
	nfv = findinteger(logfilename, "NFV=");
	noa = findinteger(logfilename, "NOA=");
	nva = findinteger(logfilename, "NVA=");
	nocc = nfc + noa;
	nvirt = nfv + nva;
	//cout << nocc << " " << nvirt << endl;

	vec eigval = zeros(nbasis);
	mat eigvec = zeros(nbasis, nbasis);
	mat eigvecUU = zeros(nbasis, 3);
	mat eigvecVV = zeros(nbasis, 3);
	vec eigvalss;
	mat eigvecss;
	mat dmII;
	mat ss(nbasis, nbasis);
	mat coemo(nbasis, nbasis);
	mat U;
	mat V;
	mat UU;
	mat VV;
	vec S;

	getAlphaMOcoefficients(fchkfilename, mocoe);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = mocoe.at(i*nbasis + j);
		}
	}
	// Read Overlap Matrix
	ssfile = path;
	ssfile.append("/overlap.txt");
	cout << "read " << ssfile << endl;
	in_data.open(ssfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("No Overlap Matrix file.");
#else
		cout << "No Overlap Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	in_data.open(ssfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			ss(i, j) = getnum;
			ss(j, i) = getnum;
		}
	}
	in_data.close();
	arma::eig_sym(eigvalss, eigvecss, ss, "std");
	ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

	for (int k = 1; k <= nstates; k++)
	{
		string keyword = "state";
		keyword.append(inttostring(k));

		dmfile = path;
		dmfile.append("/ptdmaAO-");
		dmfile.append(inttostring(k));
		dmfile.append(".txt");
		cout << "read " << dmfile << endl;
		dmII.load(dmfile.c_str(),raw_ascii);
		// Diagonalize
		dmII = ss*dmII*ss;
		svd(U, S, V, dmII, "std");

		UU = trans(U);
		VV = trans(V);
		S = S / sqrt(2);
		U = trans(U)*ss*trans(coemo);
		V = trans(V)*ss*trans(coemo);

		int m = 0;
		int nU = 0;
		int nV = 0;
		int kk = 0;
		double maxnumU = 0.0;
		double maxnumV = 0.0;
		for (int i = 0; i <= nbasis - 1; i++)
		{
			nU = 0;
			nV = 0;
			maxnumU = 0.0;
			maxnumV = 0.0;
			if (S(i) >= 0.000001)
			{
				for (int j = 0; j <= nbasis - 1; j++)
				{
					if (abs(U(i, j)) >= maxnumU)
					{
						maxnumU = abs(U(i, j));
						nU = j + 1;
					}
					if (abs(V(i, j)) >= maxnumV)
					{
						maxnumV = abs(V(i, j));
						nV = j + 1;
					}
				}
				if (nU <= nocc && nV > nocc)
				{
					eigval(nocc - 1 - m) = S(i);
					eigval(nocc + m) = S(i);
					for (int mm = 0; mm <= nocc - 1; mm++)
					{
						eigvec(nocc - 1 - m, mm) = U(i, mm);
					}
					for (int mm = 0; mm <= nvirt - 1; mm++)
					{
						eigvec(nocc + m, nocc + mm) = V(i, nocc + mm);
					}
					m++;
					// get largest eigenvec in AO space
					if (m <= 3)
					{
						for (int uvk = 0; uvk <= nbasis - 1; uvk++)
						{
							eigvecUU(uvk, m - 1) = UU(i, uvk);
							eigvecVV(uvk, m - 1) = VV(i, uvk);
						}
					}
				}
				if (m >= nocc) break;
			}
		}
		// eliminate values
		{
			double num1, num3;
			for (int i = 0; i <= nbasis - 1; i++)
			{
				num1 = 0.0;
				for (int j = 0; j <= nbasis - 1; j++)
				{
					if (abs(eigvec(i, j)) > num1)
					{
						num1 = abs(eigvec(i, j));
						num3 = eigvec(i, j);
					}
				}
				if (num3 < 0)
				{
					for (int j = 0; j <= nbasis - 1; j++)
					{
						eigvec(i, j) = -eigvec(i, j);
					}
				}
				for (int j = 0; j <= nbasis - 1; j++)
				{
					if (eigvec(i, j) < 0.000001) eigvec(i, j) = 0.0;
				}
			}
		}
		// PR_NTO;
		{
			double num1 = 0.0;
			double num2 = 0.0;
			for (int i = 0; i <= nbasis - 1; i++)
			{
				num1 += eigval(i)*eigval(i);
				num2 += eigval(i)*eigval(i)*eigval(i)*eigval(i);
			}
			cout << "PR_NTO = " << num1*num1 / num2 << endl;
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-NTO-eigval.txt");
		cout << "write " << outfile << endl;
		eigval.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-NTO-eigvec.txt");
		cout << "write " << outfile << endl;
		eigvec.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-NTO-eigvecU.txt");
		cout << "write " << outfile << endl;
		eigvecUU.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-NTO-eigvecV.txt");
		cout << "write " << outfile << endl;
		eigvecVV.save(outfile.c_str(), raw_ascii);

		ntofchk2wfx(fchkfilename, path, keyword, eigvec, eigval, "NTO");
	}
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::fchk2wfxUnrestrictClosedShell(string filename, string outdir)
{
	ofstream out_data;
	string outfile;

	outfile = outdir;
	outfile.append("/fchk2wfx");
	outfile.append(".wfx");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(8);
	out_data << scientific;
	out_data << "<Title>" << endl;
	out_data << " fchk2wfx" << endl;
	out_data << "</Title>" << endl;
	out_data << "<Keywords>" << endl;
	out_data << " GTO" << endl;
	out_data << "</Keywords>" << endl;
	out_data << "<Number of Nuclei>" << endl;
	int natoms = getNumber_of_atoms(filename);
	out_data << setw(5) << natoms << endl;
	out_data << "</Number of Nuclei>" << endl;

	out_data << "<Number of Occupied Molecular Orbitals>" << endl;
	int nbasis = getNumber_of_basis_functions(filename);
	out_data << setw(5) << nbasis << endl;
	out_data << "</Number of Occupied Molecular Orbitals>" << endl;

	out_data << "<Number of Perturbations>" << endl;
	out_data << setw(5) << 0 << endl;
	out_data << "</Number of Perturbations>" << endl;

	out_data << "<Net Charge>" << endl;
	out_data << setw(5) << getCharge(filename) << endl;
	out_data << "</Net Charge>" << endl;

	out_data << "<Number of Electrons>" << endl;
	out_data << setw(5) << getNumber_of_electrons(filename) << endl;
	out_data << "</Number of Electrons>" << endl;

	out_data << "<Number of Alpha Electrons>" << endl;
	out_data << setw(5) << getNumber_of_alpha_electrons(filename) << endl;
	out_data << "</Number of Alpha Electrons>" << endl;

	out_data << "<Number of Beta Electrons>" << endl;
	out_data << setw(5) << getNumber_of_beta_electrons(filename) << endl;
	out_data << "</Number of Beta Electrons>" << endl;

	out_data << "<Electronic Spin Multiplicity>" << endl;
	out_data << setw(5) << getMultiplicity(filename) << endl;
	out_data << "</Electronic Spin Multiplicity>" << endl;

	out_data << "<Number of Core Electrons>" << endl;
	out_data << setw(5) << 0 << endl;
	out_data << "</Number of Core Electrons>" << endl;

	out_data << "<Nuclear Names>" << endl;
	vector<int> atn;
	getAtomicNumbers(filename, atn);
	for (int i = 0; i <= natoms - 1; i++)
	{
		string ww;
		vector<string> atsym;
		getatsymsym(inttostring(atn.at(i)), atsym);
		ww = atsym.at(0);
		ww.append(inttostring(i + 1));
		out_data << setw(5) << ww << endl;
	}
	out_data << "</Nuclear Names>" << endl;

	out_data << "<Atomic Numbers>" << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i) << endl;
	}
	out_data << "</Atomic Numbers>" << endl;

	out_data << "<Nuclear Charges>" << endl;
	vector<double> atcharge;
	getNuclearCharges(filename, atcharge);
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(20) << atcharge.at(i) << endl;
	}
	out_data << "</Nuclear Charges>" << endl;

	out_data << "<Nuclear Cartesian Coordinates>" << endl;
	vector<double> coord;
	getCurrentCoordinates(filename, coord);
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(20) << coord.at(3 * i);
		out_data << setw(20) << coord.at(3 * i + 1);
		out_data << setw(20) << coord.at(3 * i + 2);
		out_data << endl;
	}
	out_data << "</Nuclear Cartesian Coordinates>" << endl;

	out_data << "<Number of Primitives>" << endl;
	vector<int> shelltypes, nppershell, shellatm;
	vector<int> pricenters, pritypes;
	vector<double> pexp, ccoe, ccoep;
	vector<double> priexp, contractcoe;
	vector<double> MOcoea, MOcoeb;
	vector<int> bs2pri;
	vector<double> normconst;
	int lb;
	getShelltypes(filename, shelltypes);
	getNumberofprimitivespershell(filename, nppershell);
	getShelltoatommap(filename, shellatm);
	getPrimitiveexponents(filename, pexp);
	getContractioncoefficients(filename, ccoe);
	getSPContractioncoefficients(filename, ccoep);
	getAlphaMOcoefficients(filename, MOcoea);
	getBetaMOcoefficients(filename, MOcoeb);
	lb = 0;
	for (int i = 0; i <= shelltypes.size() - 1; i++)
	{
		if (shelltypes.at(i) == 0)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(1);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 0));
			}
			lb += nppershell.at(i);
			bs2pri.push_back(nppershell.at(i));
		}
		if (shelltypes.at(i) == 1)
		{

			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(2);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(3);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(4);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == -1)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(1);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(2);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(3);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(4);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		// May not right for d orbitals.
		if (shelltypes.at(i) == -2) // 5d
		{
			cout << "ERROR" << endl;
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(5);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(6);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(7);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(8);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(9);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(10);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == 2) // 6d
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(5);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(6);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(7);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(8);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(9);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(10);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == -3) // 7f
		{
			cout << "ERROR" << endl;
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(11);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 3, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(12);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 3, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(13);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 3));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(14);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(15);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(16);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(17);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(18);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(19);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(20);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == 3) // 10f
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(11);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 3, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(12);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 3, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(13);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 3));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(14);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(15);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(16);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(17);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(18);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(19);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(20);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
	}
	out_data << setw(5) << pricenters.size() << endl;
	out_data << "</Number of Primitives>" << endl;

	out_data << "<Primitive Centers>" << endl;
	for (int i = 0; i <= pricenters.size() - 1; i++)
	{
		out_data << setw(20) << pricenters.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Centers>" << endl;

	out_data << "<Primitive Types>" << endl;
	for (int i = 0; i <= pritypes.size() - 1; i++)
	{
		out_data << setw(20) << pritypes.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Types>" << endl;

	out_data << "<Primitive Exponents>" << endl;
	for (int i = 0; i <= pritypes.size() - 1; i++)
	{
		out_data << setw(20) << priexp.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Exponents>" << endl;

	out_data << "<Molecular Orbital Occupation Numbers>" << endl;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		if (i <= getNumber_of_alpha_electrons(filename) - 1)
		{
			out_data << setw(20) << 1.0 << endl;
		}
		else
		{
			out_data << setw(20) << 0.0 << endl;
		}
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		if (i <= getNumber_of_beta_electrons(filename) - 1)
		{
			out_data << setw(20) << 1.0 << endl;
		}
		else
		{
			out_data << setw(20) << 0.0 << endl;
		}
	}
	out_data << "</Molecular Orbital Occupation Numbers>" << endl;

	out_data << "<Molecular Orbital Energies>" << endl;
	vector<double> orbena, orbenb;
	getAlphaOrbitalEnergies(filename, orbena);
	getBetaOrbitalEnergies(filename, orbenb);
	for (int i = 0; i <= orbena.size() - 1; i++)
	{
		out_data << setw(20) << orbena.at(i) << endl;
	}
	for (int i = 0; i <= orbenb.size() - 1; i++)
	{
		out_data << setw(20) << orbenb.at(i) << endl;
	}
	out_data << "</Molecular Orbital Energies>" << endl;

	out_data << "<Molecular Orbital Spin Types>" << endl;
	for (int i = 0; i <= orbena.size() - 1; i++)
	{
		out_data << setw(20) << "Alpha" << endl;
	}
	for (int i = 0; i <= orbenb.size() - 1; i++)
	{
		out_data << setw(20) << "Beta" << endl;
	}
	out_data << "</Molecular Orbital Spin Types>" << endl;

	out_data << "<Molecular Orbital Primitive Coefficients>" << endl;
	vec coemolorb(contractcoe.size());
	vec coecontract(contractcoe.size());
	vec prodcoe(contractcoe.size());
	mat coemo(nbasis, nbasis);
	mat coelarge(nbasis, contractcoe.size());

	for (int i = 0; i <= contractcoe.size() - 1; i++)
	{
		coecontract(i) = contractcoe.at(i);
	}
	// alpha
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = MOcoea.at(i*nbasis + j);
		}
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		int m = 0;
		for (int j = 0; j <= nbasis - 1; j++)
		{
			for (int k = 0; k <= bs2pri.at(j) - 1; k++)
			{
				coelarge(i, m) = coemo(i, j);
				m++;
			}
		}
	}

	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			coemolorb(j) = coelarge(i, j);
		}
		prodcoe = coemolorb%coecontract;
		out_data << "<MO Number>" << endl;
		out_data << i + 1 << endl;
		out_data << "</MO Number>" << endl;
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			out_data << setw(20) << prodcoe.at(j)*normconst.at(j);
			if (j % 5 == 4) out_data << endl;
		}
		out_data << endl;
	}
	// beta
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = MOcoeb.at(i*nbasis + j);
		}
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		int m = 0;
		for (int j = 0; j <= nbasis - 1; j++)
		{
			for (int k = 0; k <= bs2pri.at(j) - 1; k++)
			{
				coelarge(i, m) = coemo(i, j);
				m++;
			}
		}
	}

	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			coemolorb(j) = coelarge(i, j);
		}
		prodcoe = coemolorb%coecontract;
		out_data << "<MO Number>" << endl;
		out_data << i + 1 << endl;
		out_data << "</MO Number>" << endl;
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			out_data << setw(20) << prodcoe.at(j)*normconst.at(j);
			if (j % 5 == 4) out_data << endl;
		}
		out_data << endl;
	}
	out_data << "</Molecular Orbital Primitive Coefficients>" << endl;

	out_data << "<Energy = T + Vne + Vee + Vnn>" << endl;
	out_data << setw(20) << getTotalEnergy(filename) << endl;
	out_data << "</Energy = T + Vne + Vee + Vnn>" << endl;

	out_data << "<Virial Ratio (-V/T)>" << endl;
	out_data << setw(20) << getVirialRatio(filename) << endl;
	out_data << "</Virial Ratio (-V/T)>" << endl;

	out_data.close();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::ntofchk2wfxURCS(string filename, string outdir, string keyword, 
	mat LLalpha, vec s_eigen_alpha, mat LLbeta, vec s_eigen_beta, string spintype2)
{
	ofstream out_data;
	string outfile;

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-");
	outfile.append(spintype2);
	outfile.append("-fchk2wfx.wfx");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(8);
	out_data << scientific;
	out_data << "<Title>" << endl;
	out_data << " fchk2wfx" << endl;
	out_data << "</Title>" << endl;
	out_data << "<Keywords>" << endl;
	out_data << " GTO" << endl;
	out_data << "</Keywords>" << endl;
	out_data << "<Number of Nuclei>" << endl;
	int natoms = getNumber_of_atoms(filename);
	out_data << setw(5) << natoms << endl;
	out_data << "</Number of Nuclei>" << endl;

	out_data << "<Number of Occupied Molecular Orbitals>" << endl;
	int nbasis = getNumber_of_basis_functions(filename);
	out_data << setw(5) << nbasis << endl;
	out_data << "</Number of Occupied Molecular Orbitals>" << endl;

	out_data << "<Number of Perturbations>" << endl;
	out_data << setw(5) << 0 << endl;
	out_data << "</Number of Perturbations>" << endl;

	out_data << "<Net Charge>" << endl;
	out_data << setw(5) << getCharge(filename) << endl;
	out_data << "</Net Charge>" << endl;

	out_data << "<Number of Electrons>" << endl;
	out_data << setw(5) << getNumber_of_electrons(filename) << endl;
	out_data << "</Number of Electrons>" << endl;

	out_data << "<Number of Alpha Electrons>" << endl;
	out_data << setw(5) << getNumber_of_alpha_electrons(filename) << endl;
	out_data << "</Number of Alpha Electrons>" << endl;

	out_data << "<Number of Beta Electrons>" << endl;
	out_data << setw(5) << getNumber_of_beta_electrons(filename) << endl;
	out_data << "</Number of Beta Electrons>" << endl;

	out_data << "<Electronic Spin Multiplicity>" << endl;
	out_data << setw(5) << getMultiplicity(filename) << endl;
	out_data << "</Electronic Spin Multiplicity>" << endl;

	out_data << "<Number of Core Electrons>" << endl;
	out_data << setw(5) << 0 << endl;
	out_data << "</Number of Core Electrons>" << endl;

	out_data << "<Nuclear Names>" << endl;
	vector<int> atn;
	getAtomicNumbers(filename, atn);
	for (int i = 0; i <= natoms - 1; i++)
	{
		string ww;
		vector<string> atsym;
		getatsymsym(inttostring(atn.at(i)), atsym);
		ww = atsym.at(0);
		ww.append(inttostring(i + 1));
		out_data << setw(5) << ww << endl;
	}
	out_data << "</Nuclear Names>" << endl;

	out_data << "<Atomic Numbers>" << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i) << endl;
	}
	out_data << "</Atomic Numbers>" << endl;

	out_data << "<Nuclear Charges>" << endl;
	vector<double> atcharge;
	getNuclearCharges(filename, atcharge);
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(20) << atcharge.at(i) << endl;
	}
	out_data << "</Nuclear Charges>" << endl;

	out_data << "<Nuclear Cartesian Coordinates>" << endl;
	vector<double> coord;
	getCurrentCoordinates(filename, coord);
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(20) << coord.at(3 * i);
		out_data << setw(20) << coord.at(3 * i + 1);
		out_data << setw(20) << coord.at(3 * i + 2);
		out_data << endl;
	}
	out_data << "</Nuclear Cartesian Coordinates>" << endl;

	out_data << "<Number of Primitives>" << endl;
	vector<int> shelltypes, nppershell, shellatm;
	vector<int> pricenters, pritypes;
	vector<double> pexp, ccoe, ccoep;
	vector<double> priexp, contractcoe;
	vector<double> MOcoealpha, MOcoebeta;
	vector<int> bs2pri;
	vector<double> normconst;
	int lb;
	getShelltypes(filename, shelltypes);
	getNumberofprimitivespershell(filename, nppershell);
	getShelltoatommap(filename, shellatm);
	getPrimitiveexponents(filename, pexp);
	getContractioncoefficients(filename, ccoe);
	getSPContractioncoefficients(filename, ccoep);
	getAlphaMOcoefficients(filename, MOcoealpha);
	getBetaMOcoefficients(filename, MOcoebeta);
	lb = 0;
	for (int i = 0; i <= shelltypes.size() - 1; i++)
	{
		if (shelltypes.at(i) == 0)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(1);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 0));
			}
			lb += nppershell.at(i);
			bs2pri.push_back(nppershell.at(i));
		}
		if (shelltypes.at(i) == 1)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(2);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(3);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(4);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == -1)
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(1);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(2);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(3);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(4);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoep.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		// May not right for d orbitals.
		if (shelltypes.at(i) == -2) // 5d
		{
			cout << "ERROR" << endl;
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(5);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(6);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(7);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(8);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(9);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(10);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == 2) // 6d
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(5);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(6);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(7);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(8);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(9);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(10);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == -3) // 7f
		{
			cout << "ERROR" << endl;
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(11);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 3, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(12);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 3, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(13);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 3));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(14);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(15);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(16);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(17);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(18);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(19);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(20);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
		if (shelltypes.at(i) == 3) // 10f
		{
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(11);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 3, 0, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(12);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 3, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(13);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 0, 3));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(14);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 1, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(15);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 2, 0, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(16);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 2, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(17);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 2, 0));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(18);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 0, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(19);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 0, 1, 2));
			}
			bs2pri.push_back(nppershell.at(i));
			for (int j = 0; j <= nppershell.at(i) - 1; j++)
			{
				pritypes.push_back(20);
				pricenters.push_back(shellatm.at(i));
				priexp.push_back(pexp.at(lb + j));
				contractcoe.push_back(ccoe.at(lb + j));
				normconst.push_back(norm_const_un(pexp.at(lb + j), 1, 1, 1));
			}
			bs2pri.push_back(nppershell.at(i));
			lb += nppershell.at(i);
		}
	}
	out_data << setw(5) << pricenters.size() << endl;
	out_data << "</Number of Primitives>" << endl;

	out_data << "<Primitive Centers>" << endl;
	for (int i = 0; i <= pricenters.size() - 1; i++)
	{
		out_data << setw(20) << pricenters.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Centers>" << endl;

	out_data << "<Primitive Types>" << endl;
	for (int i = 0; i <= pritypes.size() - 1; i++)
	{
		out_data << setw(20) << pritypes.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Types>" << endl;

	out_data << "<Primitive Exponents>" << endl;
	for (int i = 0; i <= pritypes.size() - 1; i++)
	{
		out_data << setw(20) << priexp.at(i);
		if (i % 5 == 4) out_data << endl;
	}
	out_data << endl;
	out_data << "</Primitive Exponents>" << endl;

	out_data << "<Molecular Orbital Occupation Numbers>" << endl;
	for (int i = 0; i <= s_eigen_alpha.n_elem - 1; i++)
	{
		if (spintype2 == "NTO")
		{
			out_data << setw(20) << sqrt(2)*s_eigen_alpha(i) << endl;
		}
		else
		{
			out_data << setw(20) << s_eigen_alpha(i) << endl;
		}
	}
	for (int i = 0; i <= s_eigen_beta.n_elem - 1; i++)
	{
		if (spintype2 == "NTO")
		{
			out_data << setw(20) << sqrt(2)*s_eigen_beta(i) << endl;
		}
		else
		{
			out_data << setw(20) << s_eigen_beta(i) << endl;
		}
	}
	out_data << "</Molecular Orbital Occupation Numbers>" << endl;

	out_data << "<Molecular Orbital Energies>" << endl;
	for (int i = 0; i <= s_eigen_alpha.n_elem - 1; i++)
	{
		if (spintype2 == "NTO")
		{
			out_data << setw(20) << sqrt(2)*s_eigen_alpha(i) << endl;
		}
		else
		{
			out_data << setw(20) << s_eigen_alpha(i) << endl;
		}
	}
	for (int i = 0; i <= s_eigen_beta.n_elem - 1; i++)
	{
		if (spintype2 == "NTO")
		{
			out_data << setw(20) << sqrt(2)*s_eigen_beta(i) << endl;
		}
		else
		{
			out_data << setw(20) << s_eigen_beta(i) << endl;
		}
	}
	out_data << "</Molecular Orbital Energies>" << endl;

	out_data << "<Molecular Orbital Spin Types>" << endl;
	for (int i = 0; i <= s_eigen_alpha.n_elem - 1; i++)
	{
		out_data << setw(20) << spintype2 << endl;
	}
	for (int i = 0; i <= s_eigen_beta.n_elem - 1; i++)
	{
		out_data << setw(20) << spintype2 << endl;
	}
	out_data << "</Molecular Orbital Spin Types>" << endl;

	out_data << "<Molecular Orbital Primitive Coefficients>" << endl;
	vec coemolorb(contractcoe.size());
	vec coecontract(contractcoe.size());
	vec prodcoe(contractcoe.size());
	mat coemo(nbasis, nbasis);
	mat coemoalpha(nbasis, nbasis);
	mat coemobeta(nbasis, nbasis);
	mat coelargealpha(nbasis, contractcoe.size());
	mat coelargebeta(nbasis, contractcoe.size());

	for (int i = 0; i <= contractcoe.size() - 1; i++)
	{
		coecontract(i) = contractcoe.at(i);
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = MOcoealpha.at(i*nbasis + j);
		}
	}
	coemoalpha = LLalpha*coemo;
	// alpha
	for (int i = 0; i <= nbasis - 1; i++)
	{
		int m = 0;
		for (int j = 0; j <= nbasis - 1; j++)
		{
			for (int k = 0; k <= bs2pri.at(j) - 1; k++)
			{
				coelargealpha(i, m) = coemoalpha(i, j);
				m++;
			}
		}
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			coemolorb(j) = coelargealpha(i, j);
		}
		prodcoe = coemolorb%coecontract;
		out_data << "<MO Number>" << endl;
		out_data << i + 1 << endl;
		out_data << "</MO Number>" << endl;
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			out_data << setw(20) << prodcoe.at(j)*normconst.at(j);
			if (j % 5 == 4) out_data << endl;
		}
		out_data << endl;
	}
	// beta
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = MOcoebeta.at(i*nbasis + j);
		}
	}
	coemobeta = LLbeta*coemo;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		int m = 0;
		for (int j = 0; j <= nbasis - 1; j++)
		{
			for (int k = 0; k <= bs2pri.at(j) - 1; k++)
			{
				coelargebeta(i, m) = coemobeta(i, j);
				m++;
			}
		}
	}
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			coemolorb(j) = coelargebeta(i, j);
		}
		prodcoe = coemolorb%coecontract;
		out_data << "<MO Number>" << endl;
		out_data << i + 1 << endl;
		out_data << "</MO Number>" << endl;
		for (int j = 0; j <= contractcoe.size() - 1; j++)
		{
			out_data << setw(20) << prodcoe.at(j)*normconst.at(j);
			if (j % 5 == 4) out_data << endl;
		}
		out_data << endl;
	}
	out_data << "</Molecular Orbital Primitive Coefficients>" << endl;

	out_data << "<Energy = T + Vne + Vee + Vnn>" << endl;
	out_data << setw(20) << getTotalEnergy(filename) << endl;
	out_data << "</Energy = T + Vne + Vee + Vnn>" << endl;

	out_data << "<Virial Ratio (-V/T)>" << endl;
	out_data << setw(20) << getVirialRatio(filename) << endl;
	out_data << "</Virial Ratio (-V/T)>" << endl;

	out_data.close();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computentoURCS(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis, nfc, nfv, noa, nva, nob, nvb;
	string xpyfile, xnyfile, outfile;
	readg09log myreadlog;
	ifstream in_data;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");
	nfc = findinteger(logfilename, "NFC=");
	nfv = findinteger(logfilename, "NFV=");
	noa = findinteger(logfilename, "NOA=");
	nva = findinteger(logfilename, "NVA=");
	nob = findinteger(logfilename, "NOB=");
	nvb = findinteger(logfilename, "NVB=");
	for (int k = 1; k <= nstates; k++)
	{
		string keyword00 = "state";
		keyword00.append(inttostring(k));
		// alpha
		string keyword = "state-alpha";
		mat XY1, XY2, XY;
		mat U;
		mat V;
		vec s;
		mat LLalpha = zeros(nbasis, nbasis);
		vec s_eigen_alpha = zeros(nbasis);
		double num0, num3;
		
		keyword.append(inttostring(k));
		xpyfile = path;
		xpyfile.append("/pxpy-rt");
		xpyfile.append(inttostring(k));
		xpyfile.append("-a.txt");
		xnyfile = path;
		xnyfile.append("/pxny-rt");
		xnyfile.append(inttostring(k));
		xnyfile.append("-a.txt");
		cout << "read " << xpyfile << endl;
		cout << "read " << xnyfile << endl;
		in_data.open(xpyfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO X+Y file.");
#else
			cout << "NO X+Y file." << endl;
#endif

			return;
		}
		in_data.close();
		in_data.open(xnyfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO X-Y file.");
#else
			cout << "NO X-Y file." << endl;
#endif

			return;
		}
		in_data.close();

		XY1.load(xpyfile.c_str(), raw_ascii);
		XY2.load(xnyfile.c_str(), raw_ascii);
		XY = 0.5*(XY1 + XY2);
		// SVD decomposition.
		svd(U, s, V, XY, "std");
		U = trans(U);
		V = trans(V);
		// PR_NTO;
		{
			double num1 = 0.0;
			double num2 = 0.0;
			for (int i = 0; i <= s.n_elem - 1; i++)
			{
				num1 += s(i)*s(i);
				num2 += s(i)*s(i)*s(i)*s(i);
			}
			cout << "PR_NTO = " << num1*num1 / num2 << endl;
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-TDM-O2V.txt");
		cout << "write " << outfile << endl;
		XY.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-SVD-S.txt");
		cout << "write " << outfile << endl;
		s.save(outfile.c_str(), raw_ascii);

		for (int i = 0; i <= noa - 1; i++)
		{
			for (int j = 0; j <= noa - 1; j++)
			{
				LLalpha(nfc + i, nfc + j) = U(noa - 1 - i, j);
			}
		}

		for (int i = 0; i <= noa - 1; i++)
		{
			for (int j = 0; j <= nva + nfv - 1; j++)
			{
				LLalpha(nfc + noa + i, nfc + noa + j) = V(i, j);
			}
		}
		
		for (int i = 0; i <= nbasis - 1; i++)
		{
			num0 = 0.0;
			for (int j = 0; j <= nbasis - 1; j++)
			{
				if (abs(LLalpha(i, j)) > num0)
				{
					num0 = abs(LLalpha(i, j));
					num3 = LLalpha(i, j);
				}
			}
			if (num3 < 0)
			{
				for (int j = 0; j <= nbasis - 1; j++)
				{
					LLalpha(i, j) = -LLalpha(i, j);
				}
			}
			for (int j = 0; j <= nbasis - 1; j++)
			{
				if (LLalpha(i, j) < 0.000001) LLalpha(i, j) = 0.0;
			}
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-SVD-VEC.txt");
		cout << "write " << outfile << endl;
		LLalpha.save(outfile.c_str(), raw_ascii);

		for (int i = 0; i <= noa - 1; i++)
		{
			s_eigen_alpha(nfc + i) = s(noa - 1 - i);
		}
		for (int i = 0; i <= noa - 1; i++)
		{
			s_eigen_alpha(noa + nfc + i) = s(i);
		}
		
		// beta
		string keywordbeta = "state-beta";
		mat XY1beta, XY2beta, XYbeta;
		mat Ubeta;
		mat Vbeta;
		vec sbeta;
		mat LLbeta = zeros(nbasis, nbasis);
		vec s_eigen_beta = zeros(nbasis);

		keywordbeta.append(inttostring(k));
		xpyfile = path;
		xpyfile.append("/pxpy-rt");
		xpyfile.append(inttostring(k));
		xpyfile.append("-b.txt");
		xnyfile = path;
		xnyfile.append("/pxny-rt");
		xnyfile.append(inttostring(k));
		xnyfile.append("-b.txt");
		cout << "read " << xpyfile << endl;
		cout << "read " << xnyfile << endl;
		in_data.open(xpyfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO X+Y file.");
#else
			cout << "NO X+Y file." << endl;
#endif

			return;
		}
		in_data.close();
		in_data.open(xnyfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO X-Y file.");
#else
			cout << "NO X-Y file." << endl;
#endif

			return;
		}
		in_data.close();

		XY1beta.load(xpyfile.c_str(), raw_ascii);
		XY2beta.load(xnyfile.c_str(), raw_ascii);
		XYbeta = 0.5*(XY1beta + XY2beta);
		// SVD decomposition.
		svd(Ubeta, sbeta, Vbeta, XYbeta, "std");
		Ubeta = trans(Ubeta);
		Vbeta = trans(Vbeta);
		// PR_NTO;
		{
			double num1 = 0.0;
			double num2 = 0.0;
			for (int i = 0; i <= sbeta.n_elem - 1; i++)
			{
				num1 += sbeta(i)*sbeta(i);
				num2 += sbeta(i)*sbeta(i)*sbeta(i)*sbeta(i);
			}
			cout << "PR_NTO = " << num1*num1 / num2 << endl;
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keywordbeta);
		outfile.append("-TDM-O2V.txt");
		cout << "write " << outfile << endl;
		XYbeta.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keywordbeta);
		outfile.append("-SVD-S.txt");
		cout << "write " << outfile << endl;
		sbeta.save(outfile.c_str(), raw_ascii);

		for (int i = 0; i <= nob - 1; i++)
		{
			for (int j = 0; j <= nob - 1; j++)
			{
				LLbeta(nfc + i, nfc + j) = Ubeta(nob - 1 - i, j);
			}
		}

		for (int i = 0; i <= nob - 1; i++)
		{
			for (int j = 0; j <= nvb + nfv - 1; j++)
			{
				LLbeta(nfc + nob + i, nfc + nob + j) = V(i, j);
			}
		}
		for (int i = 0; i <= nbasis - 1; i++)
		{
			num0 = 0.0;
			for (int j = 0; j <= nbasis - 1; j++)
			{
				if (abs(LLbeta(i, j)) > num0)
				{
					num0 = abs(LLbeta(i, j));
					num3 = LLbeta(i, j);
				}
			}
			if (num3 < 0)
			{
				for (int j = 0; j <= nbasis - 1; j++)
				{
					LLbeta(i, j) = -LLbeta(i, j);
				}
			}
			for (int j = 0; j <= nbasis - 1; j++)
			{
				if (LLbeta(i, j) < 0.000001) LLbeta(i, j) = 0.0;
			}
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keywordbeta);
		outfile.append("-SVD-VEC.txt");
		cout << "write " << outfile << endl;
		LLbeta.save(outfile.c_str(), raw_ascii);

		for (int i = 0; i <= nob - 1; i++)
		{
			s_eigen_beta(nfc + i) = sbeta(nob - 1 - i);
		}
		for (int i = 0; i <= nob - 1; i++)
		{
			s_eigen_beta(nob + nfc + i) = sbeta(i);
		}

		ntofchk2wfxURCS(fchkfilename, path, keyword00, LLalpha, s_eigen_alpha, LLbeta, s_eigen_beta, "NTO");
	}
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computerhoNOURCS(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis;
	double getnum;
	string dmfile, outfile, ssfile;
	vector<double> mocoe_alpha, mocoe_beta;
	readg09log myreadlog;
	ifstream in_data;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");
	getAlphaMOcoefficients(fchkfilename, mocoe_alpha);
	getBetaMOcoefficients(fchkfilename, mocoe_beta);

	vec eigval;
	mat eigvec;
	vec eigvalalpha(nbasis);
	mat eigvecalpha(nbasis, nbasis);
	vec eigvalbeta(nbasis);
	mat eigvecbeta(nbasis, nbasis);
	vec eigvalss;
	mat eigvecss;
	mat ss(nbasis, nbasis);
	mat dmII(nbasis, nbasis);
	mat coemo_alpha(nbasis, nbasis);
	mat coemo_beta(nbasis, nbasis);

	// Read Overlap Matrix
	ssfile = path;
	ssfile.append("/overlap.txt");
	cout << "read " << ssfile << endl;
	in_data.open(ssfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("No Overlap Matrix file.");
#else
		cout << "No Overlap Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	in_data.open(ssfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			ss(i, j) = getnum;
			ss(j, i) = getnum;
		}
	}
	in_data.close();

	arma::eig_sym(eigvalss, eigvecss, ss, "std");
	ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

	// alpha
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo_alpha(i, j) = mocoe_alpha.at(i*nbasis + j);
		}
	}
	// beta
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo_beta(i, j) = mocoe_beta.at(i*nbasis + j);
		}
	}
	for (int k = 1; k <= nstates; k++)
	{
		// alpha
		string keyword_alpha = "state-alpha";
		keyword_alpha.append(inttostring(k));

		dmfile = path;
		dmfile.append("/pdmaAO-");
		dmfile.append(inttostring(k));
		dmfile.append(".txt");
		cout << "read " << dmfile << endl;
		in_data.open(dmfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO Density Matrix file.");
#else
			cout << "NO Density Matrix file." << endl;
#endif
			return;
		}
		in_data.close();
		// Read density Matrix
		in_data.open(dmfile.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			for (int j = 0; j <= i; j++)
			{
				in_data >> getnum;
				dmII(i, j) = getnum;
				dmII(j, i) = getnum;
			}
		}
		in_data.close();
		// Diagonalize
		// 2.0 for matching nto and ndo.
		dmII = 2.0*ss*dmII*ss;
		arma::eig_sym(eigval, eigvec, dmII, "std");
		eigvec = trans(eigvec)*ss*trans(coemo_alpha);

		for (int i = 0; i <= nbasis - 1; i++)
		{
			eigvalalpha(nbasis - 1 - i) = eigval(i);
			for (int j = 0; j <= nbasis - 1; j++)
			{
				eigvecalpha(nbasis - 1 - i, j) = eigvec(i, j);
			}
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_alpha);
		outfile.append("-NO-eigval.txt");
		cout << "write " << outfile << endl;
		eigvalalpha.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_alpha);
		outfile.append("-NO-eigvec.txt");
		cout << "write " << outfile << endl;
		eigvecalpha.save(outfile.c_str(), raw_ascii);

		// beta
		string keyword_beta = "state-beta";
		keyword_beta.append(inttostring(k));

		dmfile = path;
		dmfile.append("/pdmbAO-");
		dmfile.append(inttostring(k));
		dmfile.append(".txt");
		cout << "read " << dmfile << endl;
		in_data.open(dmfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NO Density Matrix file.");
#else
			cout << "NO Density Matrix file." << endl;
#endif
			return;
		}
		in_data.close();
		// Read density Matrix
		in_data.open(dmfile.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			for (int j = 0; j <= i; j++)
			{
				in_data >> getnum;
				dmII(i, j) = getnum;
				dmII(j, i) = getnum;
			}
		}
		in_data.close();
		// Diagonalize
		// 2.0 for matching nto and ndo
		dmII = 2.0*ss*dmII*ss;
		arma::eig_sym(eigval, eigvec, dmII, "std");
		eigvec = trans(eigvec)*ss*trans(coemo_beta);

		for (int i = 0; i <= nbasis - 1; i++)
		{
			eigvalbeta(nbasis - 1 - i) = eigval(i);
			for (int j = 0; j <= nbasis - 1; j++)
			{
				eigvecbeta(nbasis - 1 - i, j) = eigvec(i, j);
			}
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_beta);
		outfile.append("-NO-eigval.txt");
		cout << "write " << outfile << endl;
		eigvalbeta.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_beta);
		outfile.append("-NO-eigvec.txt");
		cout << "write " << outfile << endl;
		eigvecbeta.save(outfile.c_str(), raw_ascii);

		string keyword = "state";
		keyword.append(inttostring(k));

		ntofchk2wfxURCS(fchkfilename, path, keyword, eigvecalpha, eigvalalpha, eigvecbeta, eigvalbeta, "NO");
	}

	mocoe_alpha.clear();
	mocoe_beta.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computerhoNDOURCS(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis;
	double getnum;
	string dmfile, outfile, ssfile;
	vector<double> mocoe_alpha, mocoe_beta;
	readg09log myreadlog;
	ifstream in_data;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");
	getAlphaMOcoefficients(fchkfilename, mocoe_alpha);
	getBetaMOcoefficients(fchkfilename, mocoe_beta);

	vec eigval;
	mat eigvec;
	vec eigvalalpha(nbasis);
	mat eigvecalpha(nbasis, nbasis);
	vec eigvalbeta(nbasis);
	mat eigvecbeta(nbasis, nbasis);
	vec eigvalss;
	mat eigvecss;
	mat ss(nbasis, nbasis);
	mat dmII(nbasis, nbasis);
	mat dmscf_alpha(nbasis, nbasis);
	mat dmscf_beta(nbasis, nbasis);
	mat coemo_alpha(nbasis, nbasis);
	mat coemo_beta(nbasis, nbasis);

	// Read Overlap Matrix
	ssfile = path;
	ssfile.append("/overlap.txt");
	cout << "read " << ssfile << endl;
	in_data.open(ssfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("No Overlap Matrix file.");
#else
		cout << "No Overlap Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	in_data.open(ssfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			ss(i, j) = getnum;
			ss(j, i) = getnum;
		}
	}
	in_data.close();

	arma::eig_sym(eigvalss, eigvecss, ss, "std");
	ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

	// alpha
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo_alpha(i, j) = mocoe_alpha.at(i*nbasis + j);
		}
	}
	dmfile = path;
	dmfile.append("/denscf-alpha.txt");
	cout << "read " << dmfile << endl;
	in_data.open(dmfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("SCF Density Matrix file.");
#else
		cout << "SCF Density Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	// Read density Matrix
	in_data.open(dmfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			dmscf_alpha(i, j) = getnum;
			dmscf_alpha(j, i) = getnum;
		}
	}
	in_data.close();
	// beta
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo_beta(i, j) = mocoe_beta.at(i*nbasis + j);
		}
	}
	dmfile = path;
	dmfile.append("/denscf-beta.txt");
	cout << "read " << dmfile << endl;
	in_data.open(dmfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("SCF Density Matrix file.");
#else
		cout << "SCF Density Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	// Read density Matrix
	in_data.open(dmfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			dmscf_beta(i, j) = getnum;
			dmscf_beta(j, i) = getnum;
		}
	}
	in_data.close();
	// states begin calculations
	for (int k = 1; k <= nstates; k++)
	{
		// alpha
		string keyword_alpha = "state-alpha";
		keyword_alpha.append(inttostring(k));

		dmfile = path;
		dmfile.append("/pdmaAO-");
		dmfile.append(inttostring(k));
		dmfile.append(".txt");
		cout << "read " << dmfile << endl;
		in_data.open(dmfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NDO Density Matrix file.");
#else
			cout << "NDO Density Matrix file." << endl;
#endif
			return;
		}
		in_data.close();
		// Read density Matrix
		in_data.open(dmfile.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			for (int j = 0; j <= i; j++)
			{
				in_data >> getnum;
				dmII(i, j) = getnum;
				dmII(j, i) = getnum;
			}
		}
		in_data.close();
		// Diagonalize
		// 2.0 to match NTO.
		dmII = 2.0*ss*(dmII-dmscf_alpha)*ss;
		arma::eig_sym(eigval, eigvec, dmII, "std");
		eigvec = trans(eigvec)*ss*trans(coemo_alpha);

		for (int i = 0; i <= nbasis - 1; i++)
		{
			eigvalalpha(i) = eigval(i);
			for (int j = 0; j <= nbasis - 1; j++)
			{
				eigvecalpha(i, j) = eigvec(i, j);
			}
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_alpha);
		outfile.append("-NDO-eigval.txt");
		cout << "write " << outfile << endl;
		eigvalalpha.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_alpha);
		outfile.append("-NDO-eigvec.txt");
		cout << "write " << outfile << endl;
		eigvecalpha.save(outfile.c_str(), raw_ascii);

		// beta
		string keyword_beta = "state-beta";
		keyword_beta.append(inttostring(k));

		dmfile = path;
		dmfile.append("/pdmbAO-");
		dmfile.append(inttostring(k));
		dmfile.append(".txt");
		cout << "read " << dmfile << endl;
		in_data.open(dmfile.c_str());
		if (!in_data.is_open())
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("NDO Density Matrix file.");
#else
			cout << "NDO Density Matrix file." << endl;
#endif
			return;
		}
		in_data.close();
		// Read density Matrix
		in_data.open(dmfile.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			for (int j = 0; j <= i; j++)
			{
				in_data >> getnum;
				dmII(i, j) = getnum;
				dmII(j, i) = getnum;
			}
		}
		in_data.close();
		// Diagonalize
		// 2.0 for matching nto
		dmII = 2.0*ss*(dmII-dmscf_beta)*ss;
		arma::eig_sym(eigval, eigvec, dmII, "std");
		eigvec = trans(eigvec)*ss*trans(coemo_beta);

		for (int i = 0; i <= nbasis - 1; i++)
		{
			eigvalbeta(i) = eigval(i);
			for (int j = 0; j <= nbasis - 1; j++)
			{
				eigvecbeta(i, j) = eigvec(i, j);
			}
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_beta);
		outfile.append("-NDO-eigval.txt");
		cout << "write " << outfile << endl;
		eigvalbeta.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_beta);
		outfile.append("-NDO-eigvec.txt");
		cout << "write " << outfile << endl;
		eigvecbeta.save(outfile.c_str(), raw_ascii);

		string keyword = "state";
		keyword.append(inttostring(k));

		ntofchk2wfxURCS(fchkfilename, path, keyword, eigvecalpha, eigvalalpha, eigvecbeta, eigvalbeta, "NDO");
	}

	mocoe_alpha.clear();
	mocoe_beta.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::NTOvecconvertURCS(string fchkfilename, string path)
{
	int nbasis;
	vector<double> coe1;
	nbasis = getNumber_of_basis_functions(fchkfilename);
	getAlphaOrbitalEnergies(fchkfilename, coe1);
	vec eigval(nbasis);
	mat eigvec = eye(nbasis, nbasis);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		eigval(i) = sqrt(abs(coe1.at(i))) / sqrt(2);
	}
	string keyword = "NNTO";
	ntofchk2wfxURCS(fchkfilename, path, keyword, eigvec, eigval, eigvec, eigval, "NTO");
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09fchk::computeNTObyTDMAOURCS(string fchkfilename, string logfilename, string path)
{
	int nstates, nbasis, nfc, nfv, noa, nva, nob, nvb;
	int nocc_alpha, nvirt_alpha;
	int nocc_beta, nvirt_beta;
	double getnum;
	string dmfile, outfile, ssfile;
	readg09log myreadlog;
	ifstream in_data;
	vector<double> mocoe_alpha, mocoe_beta;
	myreadlog.g09logpathfile = logfilename;
	myreadlog.g09_set();
	nstates = myreadlog.getNumberofExcitedStates();
	nbasis = findinteger(logfilename, "NBasis=");
	nfc = findinteger(logfilename, "NFC=");
	nfv = findinteger(logfilename, "NFV=");
	noa = findinteger(logfilename, "NOA=");
	nva = findinteger(logfilename, "NVA=");
	nob = findinteger(logfilename, "NOB=");
	nvb = findinteger(logfilename, "NVB=");
	nocc_alpha = nfc + noa;
	nvirt_alpha = nfv + nva;
	nocc_beta = nfc + nob;
	nvirt_beta = nfv + nvb;

	//vec eigval = zeros(nbasis);
	//mat eigvec = zeros(nbasis, nbasis);
	vec eigval_alpha = zeros(nbasis);
	mat eigvec_alpha = zeros(nbasis, nbasis);
	vec eigval_beta = zeros(nbasis);
	mat eigvec_beta = zeros(nbasis, nbasis);
	vec eigvalss;
	mat eigvecss;
	mat dmII;
	mat ss(nbasis, nbasis);
	mat coemo_alpha(nbasis, nbasis);
	mat coemo_beta(nbasis, nbasis);
	mat U;
	mat V;
	vec S;

	getAlphaMOcoefficients(fchkfilename, mocoe_alpha);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo_alpha(i, j) = mocoe_alpha.at(i*nbasis + j);
		}
	}
	getBetaMOcoefficients(fchkfilename, mocoe_beta);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo_beta(i, j) = mocoe_beta.at(i*nbasis + j);
		}
	}
	// Read Overlap Matrix
	ssfile = path;
	ssfile.append("/overlap.txt");
	cout << "read " << ssfile << endl;
	in_data.open(ssfile.c_str());
	if (!in_data.is_open())
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("No Overlap Matrix file.");
#else
		cout << "No Overlap Matrix file." << endl;
#endif
		return;
	}
	in_data.close();
	in_data.open(ssfile.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getnum;
			ss(i, j) = getnum;
			ss(j, i) = getnum;
		}
	}
	in_data.close();
	arma::eig_sym(eigvalss, eigvecss, ss, "std");
	ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

	for (int k = 1; k <= nstates; k++)
	{
		// alpha
		string keyword_alpha = "state-alpha";
		keyword_alpha.append(inttostring(k));

		dmfile = path;
		dmfile.append("/ptdmaAO-");
		dmfile.append(inttostring(k));
		dmfile.append(".txt");
		cout << "read " << dmfile << endl;
		dmII.load(dmfile.c_str(), raw_ascii);
		// Diagonalize
		dmII = ss*dmII*ss;
		svd(U, S, V, dmII, "std");

		S = S / sqrt(2);
		U = trans(U)*ss*trans(coemo_alpha);
		V = trans(V)*ss*trans(coemo_alpha);

		int m = 0;
		int nU = 0;
		int nV = 0;
		double maxnumU = 0.0;
		double maxnumV = 0.0;
		for (int i = 0; i <= nbasis - 1; i++)
		{
			nU = 0;
			nV = 0;
			maxnumU = 0.0;
			maxnumV = 0.0;
			if (S(i) >= 0.000001)
			{
				for (int j = 0; j <= nbasis - 1; j++)
				{
					if (abs(U(i, j)) >= maxnumU)
					{
						maxnumU = abs(U(i, j));
						nU = j + 1;
					}
					if (abs(V(i, j)) >= maxnumV)
					{
						maxnumV = abs(V(i, j));
						nV = j + 1;
					}
				}
				if (nU <= nocc_alpha && nV > nocc_alpha)
				{
					eigval_alpha(nocc_alpha - 1 - m) = S(i);
					eigval_alpha(nocc_alpha + m) = S(i);
					for (int mm = 0; mm <= nocc_alpha - 1; mm++)
					{
						eigvec_alpha(nocc_alpha - 1 - m, mm) = U(i, mm);
					}
					for (int mm = 0; mm <= nvirt_alpha - 1; mm++)
					{
						eigvec_alpha(nocc_alpha + m, nocc_alpha + mm) = V(i, nocc_alpha + mm);
					}
					m++;
				}
				if (m >= nocc_alpha) break;
			}
		}
		// eliminate values
		{
			double num1, num3;
			for (int i = 0; i <= nbasis - 1; i++)
			{
				num1 = 0.0;
				for (int j = 0; j <= nbasis - 1; j++)
				{
					if (abs(eigvec_alpha(i, j)) > num1)
					{
						num1 = abs(eigvec_alpha(i, j));
						num3 = eigvec_alpha(i, j);
					}
				}
				if (num3 < 0)
				{
					for (int j = 0; j <= nbasis - 1; j++)
					{
						eigvec_alpha(i, j) = -eigvec_alpha(i, j);
					}
				}
				for (int j = 0; j <= nbasis - 1; j++)
				{
					if (eigvec_alpha(i, j) < 0.000001) eigvec_alpha(i, j) = 0.0;
				}
			}
		}
		// PR_NTO;
		{
			double num1 = 0.0;
			double num2 = 0.0;
			for (int i = 0; i <= nbasis - 1; i++)
			{
				num1 += eigval_alpha(i)*eigval_alpha(i);
				num2 += eigval_alpha(i)*eigval_alpha(i)*eigval_alpha(i)*eigval_alpha(i);
			}
			cout << "PR_NTO = " << num1*num1 / num2 << endl;
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_alpha);
		outfile.append("-NTO-eigval.txt");
		cout << "write " << outfile << endl;
		eigval_alpha.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_alpha);
		outfile.append("-NTO-eigvec.txt");
		cout << "write " << outfile << endl;
		eigvec_alpha.save(outfile.c_str(), raw_ascii);

		// beta
		string keyword_beta = "state-beta";
		keyword_beta.append(inttostring(k));

		dmfile = path;
		dmfile.append("/ptdmaAO-");
		dmfile.append(inttostring(k));
		dmfile.append(".txt");
		cout << "read " << dmfile << endl;
		dmII.load(dmfile.c_str(), raw_ascii);
		// Diagonalize
		dmII = ss*dmII*ss;
		svd(U, S, V, dmII, "std");

		S = S / sqrt(2);
		U = trans(U)*ss*trans(coemo_beta);
		V = trans(V)*ss*trans(coemo_beta);

		m = 0;
		nU = 0;
		nV = 0;
		maxnumU = 0.0;
		maxnumV = 0.0;
		for (int i = 0; i <= nbasis - 1; i++)
		{
			nU = 0;
			nV = 0;
			maxnumU = 0.0;
			maxnumV = 0.0;
			if (S(i) >= 0.000001)
			{
				for (int j = 0; j <= nbasis - 1; j++)
				{
					if (abs(U(i, j)) >= maxnumU)
					{
						maxnumU = abs(U(i, j));
						nU = j + 1;
					}
					if (abs(V(i, j)) >= maxnumV)
					{
						maxnumV = abs(V(i, j));
						nV = j + 1;
					}
				}
				if (nU <= nocc_beta && nV > nocc_beta)
				{
					eigval_beta(nocc_beta - 1 - m) = S(i);
					eigval_beta(nocc_beta + m) = S(i);
					for (int mm = 0; mm <= nocc_beta - 1; mm++)
					{
						eigvec_beta(nocc_beta - 1 - m, mm) = U(i, mm);
					}
					for (int mm = 0; mm <= nvirt_beta - 1; mm++)
					{
						eigvec_beta(nocc_beta + m, nocc_beta + mm) = V(i, nocc_beta + mm);
					}
					m++;
				}
				if (m >= nocc_beta) break;
			}
		}
		// eliminate values
		{
			double num1, num3;
			for (int i = 0; i <= nbasis - 1; i++)
			{
				num1 = 0.0;
				for (int j = 0; j <= nbasis - 1; j++)
				{
					if (abs(eigvec_beta(i, j)) > num1)
					{
						num1 = abs(eigvec_beta(i, j));
						num3 = eigvec_beta(i, j);
					}
				}
				if (num3 < 0)
				{
					for (int j = 0; j <= nbasis - 1; j++)
					{
						eigvec_beta(i, j) = -eigvec_beta(i, j);
					}
				}
				for (int j = 0; j <= nbasis - 1; j++)
				{
					if (eigvec_beta(i, j) < 0.000001) eigvec_beta(i, j) = 0.0;
				}
			}
		}
		// PR_NTO;
		{
			double num1 = 0.0;
			double num2 = 0.0;
			for (int i = 0; i <= nbasis - 1; i++)
			{
				num1 += eigval_beta(i)*eigval_beta(i);
				num2 += eigval_beta(i)*eigval_beta(i)*eigval_beta(i)*eigval_beta(i);
			}
			cout << "PR_NTO = " << num1*num1 / num2 << endl;
		}

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_beta);
		outfile.append("-NTO-eigval.txt");
		cout << "write " << outfile << endl;
		eigval_beta.save(outfile.c_str(), raw_ascii);

		outfile = path;
		outfile.append("/");
		outfile.append(keyword_beta);
		outfile.append("-NTO-eigvec.txt");
		cout << "write " << outfile << endl;
		eigvec_beta.save(outfile.c_str(), raw_ascii);

		string keyword = "state";
		keyword.append(inttostring(k));
		ntofchk2wfxURCS(fchkfilename, path, keyword, eigvec_alpha, eigval_alpha, eigvec_beta, eigval_beta, "NTO");
	}
}
