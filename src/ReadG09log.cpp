/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "GenFunc.h"
#include "ReadG09log.h"

using namespace std;
/*****************************************************************************
Setup
******************************************************************************/
int readg09log::g09_set()
{
	ifstream in_data;
	ofstream out_data;
	// check if the file is exist!
	in_data.open(g09logpathfile.c_str());
	if (!in_data.is_open())
	{
		cout << "error: No such file!" << endl;
		return 0;
	}
	in_data.close();

	natoms = findinteger(g09logpathfile, "NAtoms=");
	nbasis = findinteger(g09logpathfile, "NBasis=");

	return 1;
}
/*****************************************************************************
Read the number of atoms
******************************************************************************/
int readg09log::g09_0001()
{
	return natoms;
}
int readg09log::getNumberofAtoms()
{
	return natoms;
}
/*****************************************************************************
Read the number of excited states
******************************************************************************/
int readg09log::g09_0002()
{
	ifstream in_data;
	ofstream out_data;

	int count = 0;
	string getsome;

	in_data.open(g09logpathfile.c_str());
	while (in_data.good())
	{
		in_data >> getsome;
		if (getsome == "Population")
		{
			in_data >> getsome;
			if (getsome == "analysis")
			{
				break;
			}
		}
		if (getsome == "Excited")
		{
			in_data >> getsome;
			if (getsome == "State")
			{
				count++;
			}
		}
	}
	in_data.close();
	return count;
}
int readg09log::getNumberofExcitedStates()
{
	ifstream in_data;
	ofstream out_data;

	int count = 0;
	string getsome;

	in_data.open(g09logpathfile.c_str());
	while (in_data.good())
	{
		in_data >> getsome;
		if (getsome == "Population")
		{
			in_data >> getsome;
			if (getsome == "analysis")
			{
				break;
			}
		}
		if (getsome == "Excited")
		{
			in_data >> getsome;
			if (getsome == "State")
			{
				count++;
			}
		}
	}
	in_data.close();
	return count;
}
/*****************************************************************************
Get the force
******************************************************************************/
void readg09log::g09_0003(vector<int> &atn, vector<double> &fxx, vector<double> &fyy, vector<double> &fzz)
{
	ifstream in_data;
	ofstream out_data;
	// check if we can open the file
	in_data.open(g09logpathfile.c_str());
	{
		string getsome;
		int i, cn, aa;
		double xx, yy, zz;
		int mark = 0;
		// find key words
		while (in_data.good())
		{
			in_data >> getsome;
			if (getsome == "Forces")
			{
				in_data >> getsome;
				if (getsome == "(Hartrees/Bohr)")
				{
					mark = 1;
					break;
				}
			}
		}
		if (mark == 1)
		{
			// find the data.
			for (i = 1; i <= 6; i++)
			{
				in_data >> getsome;
			}
			// read and write the data.
			for (i = 0; i <= natoms - 1; i++)
			{
				in_data >> cn >> aa >> xx >> yy >> zz;
				atn.push_back(aa);
				fxx.push_back(xx);
				fyy.push_back(yy);
				fzz.push_back(zz);
			}
		}
		else
		{
			cout << "error g09_0003" << endl;
			return;
		}
	}
	in_data.close();
	return;
}
void readg09log::getForce(vector<int> &atn, vector<double> &fxx, vector<double> &fyy, vector<double> &fzz)
{
	ifstream in_data;
	ofstream out_data;
	// check if we can open the file
	in_data.open(g09logpathfile.c_str());
	{
		string getsome;
		int i, cn, aa;
		double xx, yy, zz;
		int mark = 0;
		// find key words
		while (in_data.good())
		{
			in_data >> getsome;
			if (getsome == "Forces")
			{
				in_data >> getsome;
				if (getsome == "(Hartrees/Bohr)")
				{
					mark = 1;
					break;
				}
			}
		}
		if (mark == 1)
		{
			// find the data.
			for (i = 1; i <= 6; i++)
			{
				in_data >> getsome;
			}
			// read and write the data.
			for (i = 0; i <= natoms - 1; i++)
			{
				in_data >> cn >> aa >> xx >> yy >> zz;
				atn.push_back(aa);
				fxx.push_back(xx);
				fyy.push_back(yy);
				fzz.push_back(zz);
			}
		}
		else
		{
			cout << "error g09_0003" << endl;
			return;
		}
	}
	in_data.close();
	return;
}
/*****************************************************************************
Read the geometry
******************************************************************************/
void readg09log::g09_0004(int option, vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09logpathfile.c_str());
	{
		string getsome;
		int cn, aa, aty;
		double rx, ry, rz;

		while (in_data.good())
		{
			in_data >> getsome;
			if (getsome == "Input")
			{
				in_data >> getsome;
				if (getsome == "orientation:")
				{
					if (option == 0)
					{
						atn.clear();
						xx.clear();
						yy.clear();
						zz.clear();
					}
					for (int i = 1; i <= 13; i++)
					{
						in_data >> getsome;
					}
					for (int i = 0; i <= natoms - 1; i++)
					{
						in_data >> cn >> aa >> aty >> rx >> ry >> rz;
						atn.push_back(aa);
						xx.push_back(rx);
						yy.push_back(ry);
						zz.push_back(rz);
					}
				}
			}
		}
	}
	in_data.close();

	if (atn.size() != 0)
	{
		return;
	}
	in_data.open(g09logpathfile.c_str());
	{
		string getsome;
		int cn, aa, aty;
		double rx, ry, rz;

		while (in_data.good())
		{
			in_data >> getsome;
			if (getsome == "Standard")
			{
				in_data >> getsome;
				if (getsome == "orientation:")
				{
					if (option == 0)
					{
						atn.clear();
						xx.clear();
						yy.clear();
						zz.clear();
					}
					for (int i = 1; i <= 13; i++)
					{
						in_data >> getsome;
					}
					for (int i = 0; i <= natoms - 1; i++)
					{
						in_data >> cn >> aa >> aty >> rx >> ry >> rz;
						atn.push_back(aa);
						xx.push_back(rx);
						yy.push_back(ry);
						zz.push_back(rz);
					}
				}
			}
		}
	}
	in_data.close();

	return;
}
void readg09log::getCoordinates(int option, vector<int> &atn, vector<double> &xx, vector<double> &yy, vector<double> &zz)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09logpathfile.c_str());
	{
		string getsome;
		int cn, aa, aty;
		double rx, ry, rz;

		while (in_data.good())
		{
			in_data >> getsome;
			if (getsome == "Input")
			{
				in_data >> getsome;
				if (getsome == "orientation:")
				{
					if (option == 0)
					{
						atn.clear();
						xx.clear();
						yy.clear();
						zz.clear();
					}
					for (int i = 1; i <= 13; i++)
					{
						in_data >> getsome;
					}
					for (int i = 0; i <= natoms - 1; i++)
					{
						in_data >> cn >> aa >> aty >> rx >> ry >> rz;
						atn.push_back(aa);
						xx.push_back(rx);
						yy.push_back(ry);
						zz.push_back(rz);
					}
				}
			}
		}
	}
	in_data.close();

	if (atn.size() != 0)
	{
		return;
	}
	in_data.open(g09logpathfile.c_str());
	{
		string getsome;
		int cn, aa, aty;
		double rx, ry, rz;

		while (in_data.good())
		{
			in_data >> getsome;
			if (getsome == "Standard")
			{
				in_data >> getsome;
				if (getsome == "orientation:")
				{
					if (option == 0)
					{
						atn.clear();
						xx.clear();
						yy.clear();
						zz.clear();
					}
					for (int i = 1; i <= 13; i++)
					{
						in_data >> getsome;
					}
					for (int i = 0; i <= natoms - 1; i++)
					{
						in_data >> cn >> aa >> aty >> rx >> ry >> rz;
						atn.push_back(aa);
						xx.push_back(rx);
						yy.push_back(ry);
						zz.push_back(rz);
					}
				}
			}
		}
	}
	in_data.close();

	return;
}
/*******************************************************************************
read the excitation energy.
statelabel -- label the number of the state.
enen -- the energy.
ftotal -- the oscillator strength.
*******************************************************************************/
void readg09log::getExcitationEnergy(vector<int>& statelabel, vector<double>& enen, vector<double>& ftotal)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09logpathfile.c_str());
	if (!in_data.is_open())
	{
		return;
	}
	in_data.close();

	statelabel.clear();
	enen.clear();
	ftotal.clear();
	{
		string getsome;
		int num_modes;
		double energy, wave_length, fft;
		char aa;
		string s_colon, symm_group, unit_ev, unit_nm;

		in_data.open(g09logpathfile.c_str());
		do
		{
			in_data >> getsome;
			if (getsome == "Excited")
			{
				in_data >> getsome;
				if (getsome == "State")
				{
					in_data >> num_modes >> s_colon
						>> symm_group >> energy >> unit_ev
						>> wave_length >> unit_nm
						>> aa >> aa >> fft;
					statelabel.push_back(num_modes);
					enen.push_back(energy);
					ftotal.push_back(fft);
				}
			}
		} while (in_data.good());
		in_data.close();
		cout << "Total number of Excited States: " << ftotal.size() << endl;
	}

	return;
}
/*******************************************************************************
return the number of basis functions
*******************************************************************************/
int readg09log::getNumofBasisFunctions()
{
	cout << "The number of basis functions: " << nbasis << "\n";
	return nbasis;
}
/*******************************************************************************
get Mulliken atomic charges
*******************************************************************************/
void readg09log::getMullikenAtomicCharge(vector<double>& mcharge)
{
	ifstream in_data;
	string getsome;
	double getnum;

	mcharge.clear();
	in_data.open(g09logpathfile.c_str());
	if (in_data.is_open())
	{
		do
		{
			in_data >> getsome;
			if (getsome == "Mulliken")
			{
				in_data >> getsome;
				if (getsome == "atomic")
				{
					in_data >> getsome;
					if (getsome == "charges:")
					{
						in_data >> getsome;
						for (int i = 0; i <= natoms - 1; i++)
						{
							in_data >> getsome >> getsome >> getnum;
							mcharge.push_back(getnum);
						}
						break;
					}
				}
				if (getsome == "charges:")
				{
					in_data >> getsome;
					for (int i = 0; i <= natoms - 1; i++)
					{
						in_data >> getsome >> getsome >> getnum;
						mcharge.push_back(getnum);
					}
					break;
				}
				if (getsome == "charges")
				{
					in_data >> getsome;
					if (getsome == "and")
					{
						in_data >> getsome >> getsome >> getsome >> getsome;
						for (int i = 0; i <= natoms - 1; i++)
						{
							in_data >> getsome >> getsome >> getnum >> getsome;
							mcharge.push_back(getnum);
						}
						break;
					}
				}
			}
		} while (in_data.good());
	}
	in_data.close();
	if (mcharge.size() < 2)
	{
		mcharge.clear();
		for (int i = 0; i <= natoms - 1; i++)
		{
			mcharge.push_back(0.0);
		}
	}
	double tnum = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		tnum += mcharge.at(i);
	}
	if (abs(tnum) <= 0.00001)
	{
		tnum = 0.0;
	}
	cout << "Sum of Mulliken charges = " << tnum << endl;
}
/*******************************************************************************
read the ground state energy.
ATTENTION: the unit is A.U.
*******************************************************************************/
double readg09log::getGroundStateEnergy()
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09logpathfile.c_str());
	if (!in_data.is_open())
	{
		return 0.0;
	}

	in_data.close();
	double tenergy = 0.0;
	{
		string getsome;

		in_data.open(g09logpathfile.c_str());
		do
		{
			in_data >> getsome;
			if (getsome == "SCF")
			{
				in_data >> getsome;
				if (getsome == "Done:")
				{
					in_data >> getsome >> getsome >> tenergy;
					break;
				}
			}
		} while (in_data.good());
		in_data.close();
	}

	return tenergy;
}
/*******************************************************************************
read the ground state energy.
ATTENTION: the unit is A.U.
*******************************************************************************/
void readg09log::getSCFEnergy(vector<double>& scfen)
{
	scfen.clear();

	ifstream in_data;
	ofstream out_data;

	in_data.open(g09logpathfile.c_str());
	if (!in_data.is_open()) return;
	in_data.close();
	double tenergy = 0.0;
	{
		string getsome;

		in_data.open(g09logpathfile.c_str());
		do
		{
			in_data >> getsome;
			if (getsome == "SCF")
			{
				in_data >> getsome;
				if (getsome == "Done:")
				{
					in_data >> getsome >> getsome >> tenergy;
					scfen.push_back(tenergy);
				}
			}
		} while (in_data.good());
		in_data.close();
	}
	return;
}
/*******************************************************************************
read the parameter for extracting 635R
para -- the vector contain parameters.
The order: NBasis, NAE, NBE, NFC, NFV, NROrb, NOA, NOB, NVA, NVB, ROOTS TO SEEK.
*******************************************************************************/
void readg09log::get635Parameters(vector<int> & para)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09logpathfile.c_str());
	if (!in_data.is_open())
	{
		return;
	}
	in_data.close();

	para.clear();
	string getsome;

	int noa, nob; // the number of occupied orbital; noa = nae - nfc;
	int nva, nvb; // the number of virtual orbital;
	int nae, nbe; // the number of alpha electron and beta;
	int nfc, nfv; // froze central orbital, froze virtual orbital;
	int nrorb; // nrorb = noa + nva;
	int mseek; // number of verctors, roots to seek;

	noa = findinteger(g09logpathfile, "NOA=");
	nob = findinteger(g09logpathfile, "NOB=");
	nva = findinteger(g09logpathfile, "NVA=");
	nvb = findinteger(g09logpathfile, "NVB=");
	nae = findinteger(g09logpathfile, "NAE=");
	nbe = findinteger(g09logpathfile, "NBE=");
	nfc = findinteger(g09logpathfile, "NFC=");
	nfv = findinteger(g09logpathfile, "NFV=");
	nrorb = findinteger(g09logpathfile, "NROrb=");
	// read mseek
	in_data.open(g09logpathfile.c_str());
	do
	{
		in_data >> getsome;
		if (getsome == "roots")
		{
			in_data >> getsome;
			if (getsome == "to")
			{
				in_data >> getsome;
				if (getsome == "seek:")
				{
					in_data >> mseek;
					break;
				}
			}
		}
	} while (in_data.good());
	in_data.close();
	cout << "roots to seek: " << mseek << "\n";
	// output data
	para.push_back(nbasis);//0
	para.push_back(nae);//1
	para.push_back(nbe);//2
	para.push_back(nfc);//3
	para.push_back(nfv);//4
	para.push_back(nrorb);//5
	para.push_back(noa);//6
	para.push_back(nob);//7
	para.push_back(nva);//8
	para.push_back(nvb);//9
	para.push_back(mseek);//10
}
/*******************************************************************************
read the overlap matrix from G09 log file.
*******************************************************************************/
void readg09log::getOverlapMatrix(vector<int>& xl, vector<int>& yl, vector<string>& ss)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09logpathfile.c_str());
	if (!in_data.is_open())
	{
		return;
	}
	in_data.close();

	ss.clear();

	int num1;
	string getsome;
	vector<string> words;
	// begin
	in_data.open(g09logpathfile.c_str());
	do
	{
		in_data >> getsome;
		if (getsome == "Overlap")
		{
			in_data >> getsome;
			if (getsome == "***") break;
		}
	} while (in_data.good());
	getline(in_data, getsome);
	for (int i = 1; i <= nbasis; i++)
	{
		getline(in_data, getsome);
		splitsentence(getsome, words, " ");
		if (words.at(0) == "***")
		{
			break;
		}
		num1 = stringtoint(words.at(0));
		for (int j = num1; j <= nbasis; j++)
		{
			getline(in_data, getsome);
			words.clear();
			splitsentence(getsome, words, " ");
			if (words.size() == 0) continue;
			for (int k = 1; k <= words.size() - 1; k++)
			{
				xl.push_back(stringtoint(words.at(0)));
				yl.push_back(num1 + k - 1);
				ss.push_back(words.at(k));
			}
		}
	}
	in_data.close();
	cout << "xl size " << xl.size() << endl;
	cout << "yl size " << yl.size() << endl;
	cout << "ss size " << ss.size() << endl;
}
#ifdef GPVIEW_WITH_DYNAMICS
/*******************************************************************************
read the normal modes from the logfile
by Tian
linear -- 1 if the molecule is linear, will be calculated using a function in
freq -- the frequency for each mode.
*******************************************************************************/
void readg09log::getNormalModes(int linear, vector<double> & freq, vector<double> & red_mass,
	gsl_matrix * mt_x, gsl_matrix * mt_y, gsl_matrix * mt_z)
{

	ifstream in_data;
	ofstream out_data;

	in_data.open(g09logpathfile.c_str());
	if (!in_data.is_open())
	{
		return;
	}
	in_data.close();

	freq.clear();
	// read data
	{
		string getsome;
		int i, j, m;
		int nmodes, nblk;
		int num1, num2;
		int getnum1, getnum2;
		double getnumd;
		double mx, my, mz;

		nmodes = 3 * natoms - 6 + linear; // linear = 1 if the molecule is linear.
		// count the number of blocks.
		in_data.open(g09logpathfile.c_str());
		nblk = 0;
		do
		{
			in_data >> getsome;
			if (getsome == "Frequencies")
			{
				nblk++;
			}
		} while (in_data.good());
		cout << "The number of blocks to store normal modes: " << nblk << "\n";
		in_data.close();
		// read the normal modes.
		in_data.open(g09logpathfile.c_str());
		do
		{
			in_data >> getsome;
			if (getsome == "normal")
			{
				in_data >> getsome;
				if (getsome == "coordinates:")
				{
					break;
				}
			}
		} while (in_data.good());
		num1 = nmodes - (nblk - 1) * 3;
		for (i = 1; i <= nblk; i++)
		{
			if (i == nblk)
			{
				num2 = num1;
			}
			if (i != nblk)
			{
				num2 = 3;
			}
			for (j = 1; j <= 2 * num2; j++)
			{
				in_data >> getsome;
			}
			in_data >> getsome;
			in_data >> getsome;
			for (j = 1; j <= num2; j++)
			{
				in_data >> getnumd;
				freq.push_back(getnumd);
			}
			in_data >> getsome;
			in_data >> getsome;
			in_data >> getsome;
			for (j = 1; j <= num2; j++)
			{
				in_data >> getnumd;
				red_mass.push_back(getnumd);
			}
			do
			{
				in_data >> getsome;
				if (getsome == "Atom")
				{
					break;
				}
			} while (in_data.good());
			in_data >> getsome;
			for (j = 1; j <= 3 * num2; j++)
			{
				in_data >> getsome;
			}
			for (j = 1; j <= natoms; j++)
			{
				in_data >> getnum1;
				in_data >> getnum2;
				for (m = 1; m <= num2; m++)
				{
					in_data >> mx >> my >> mz;
					gsl_matrix_set(mt_x, j - 1, (i - 1) * 3 + (m - 1), mx);
					gsl_matrix_set(mt_y, j - 1, (i - 1) * 3 + (m - 1), my);
					gsl_matrix_set(mt_z, j - 1, (i - 1) * 3 + (m - 1), mz);
				}
			}
		}
		in_data.close();
	}

	return;
}
#endif
