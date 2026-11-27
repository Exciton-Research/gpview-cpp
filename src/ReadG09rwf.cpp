/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "GenFunc.h"
#include "ReadG09rwf.h"

using namespace std;
/******************************************************************************
set up the path of the dumped file.
by Tian
******************************************************************************/
void readg09rwf::setup(string outpath, string file, int numbasis)
{
	g09pathfile = file;
	path = outpath;

	cout << "read " << g09pathfile << "\n";

	nbasis = numbasis;
}
/******************************************************************************
output density matrix and transition density matrix for excited states.
From 633R
******************************************************************************/
void readg09rwf::get001(int nstates)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09pathfile.c_str());
	if (!in_data.is_open()) return;
	in_data.close();
	if (nbasis == 0)
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("Number of basis functions can't be 0.");
#else
		cout << "Number of basis functions can't be 0." << endl;
#endif
		return;
	}
	if (nstates == 0)
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("Number of states cannot be 0.");
#else
		cout << "Number of states cannot be 0." << endl;
#endif
		return;
	}
	// double check the length
	long getlen = 0;
	long fixlen;
	long fixlen22;
	long callen;
	long callen22;
	{
		getlen = findinteger(g09pathfile, "length");
		fixlen = nstates*nbasis*(nbasis + 1) / 2 + 2 * nstates*nbasis*nbasis;
		fixlen22 = nstates*nbasis*(nbasis + 1) + 2 * nstates*nbasis*nbasis;
		callen = fixlen + nstates + 1;
		callen22 = fixlen22 + nstates + 1;
		if ((callen < getlen && callen22 < getlen) || (getlen < fixlen && getlen < fixlen22))
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("The number of basis functions is not correct.");
#else
			cout << "The number of basis functions is not correct." << endl;
#endif
			return;
		}
	}
	// read and output data.
	{
		string getsome;
		string outpath;
		int i, j, m, n;

		in_data.open(g09pathfile.c_str());
		do
		{
			in_data >> getsome;
			if (getsome == "right):")
			{
				break;
			}
		} while (in_data.good());
		// the first several elements don't count.
		if (abs(getlen - callen) < abs(getlen - callen22))
		{
			for (i = 1; i <= getlen - fixlen; i++)
			{
				in_data >> getsome;
			}
		}
		else
		{
			for (i = 1; i <= getlen - fixlen22; i++)
			{
				in_data >> getsome;
			}
		}
		
		// density matrix ( half matrix )
		for (i = 1; i <= nstates; i++)
		{
			if (abs(getlen - callen) < abs(getlen - callen22))
			{
				outpath = path;
				outpath.append("/");
				outpath.append("pdmAO-");
				outpath.append(inttostring(i));
				outpath.append(".txt");
				cout << "write " << outpath << "\n";
				out_data.open(outpath.c_str());
				for (j = 1; j <= nbasis; j++)
				{
					for (m = 1; m <= j; m++)
					{
						in_data >> getsome;
						getsome = replace_word(getsome, "dD", 'e');
						out_data << fixed << showpoint;
						out_data << setw(20) << getsome;
					}
					out_data << "\n";
				}
				out_data.close();
			}
			else
			{
				for (int k = 0; k <= 1; k++)
				{
					outpath = path;
					outpath.append("/");
					if (k == 0)
					{
						outpath.append("pdmaAO-");
					}
					if (k == 1)
					{
						outpath.append("pdmbAO-");
					}
					outpath.append(inttostring(i));
					outpath.append(".txt");
					cout << "write " << outpath << "\n";
					out_data.open(outpath.c_str());
					for (j = 1; j <= nbasis; j++)
					{
						for (m = 1; m <= j; m++)
						{
							in_data >> getsome;
							getsome = replace_word(getsome, "dD", 'e');
							out_data << fixed << showpoint;
							out_data << setw(20) << getsome;
						}
						out_data << "\n";
					}
					out_data.close();
				}
			}
		}

		// transition density matrix.
		for (i = 1; i <= nstates; i++)
		{
			for (j = 0; j <= 1; j++)
			{
				outpath = path;
				outpath.append("/");
				if (j == 0)
				{
					outpath.append("ptdmaAO-");
				}
				if (j == 1)
				{
					outpath.append("ptdmbAO-");
				}
				outpath.append(inttostring(i));
				outpath.append(".txt");
				cout << "write " << outpath << "\n";
				out_data.open(outpath.c_str());
				for (m = 1; m <= nbasis; m++)
				{
					for (n = 1; n <= nbasis; n++)
					{
						in_data >> getsome;
						getsome = replace_word(getsome, "dD", 'e');
						out_data << fixed << showpoint;
						out_data << setw(20) << getsome;
					}
					out_data << "\n";
				}
				out_data.close();
			}
		}
		in_data.close();
	}
	cout << "Normal Terminate !" << endl;
}
/******************************************************************************
This function can be used to output several different matrix, such as overlap
matrix, fock matrix, etc.
514R 528R, 530R, 532R, 534R, 536R, 536R, 538R, 571R, 655R, 659R
So far, only 528R, 536R, 538R.
by Tian
******************************************************************************/
void readg09rwf::get002(int option)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09pathfile.c_str());
	if (!in_data.is_open()) return;
	in_data.close();
	if (nbasis == 0)
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("Number of basis functions can't be 0.");
#else
		cout << "Number of basis functions can't be 0." << endl;
#endif
		return;
	}
	// double check the length
	{
		int getlen = 0;
		int callen;

		getlen = findinteger(g09pathfile, "length");
		callen = nbasis*(nbasis + 1) / 2;
		if (getlen != callen)
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("Number of basis functions is not correct.");
#else
			cout << "Number of basis functions is not correct." << endl;
#endif
			return;
		}
	}
	// read and out put the matrix. (half matrix)
	{
		string getsome;
		string outpath;
		int i, j;

		// read data.
		in_data.open(g09pathfile.c_str());
		do
		{
			in_data >> getsome;
			if (getsome == "right):")
			{
				break;
			}
		} while (in_data.good());
		// output matrices.
		outpath = path;
		switch (option)
		{
		case 514:
		{
			outpath.append("/overlap.txt");
			break;
		}
		case 524:
		{
			outpath.append("/mocoe-alpha.txt");
			break;
		}
		case 526:
		{
			outpath.append("/mocoe-beta.txt");
			break;
		}
		case 528:
		{
			outpath.append("/denscf-alpha.txt");
			break;
		}
		case 530:
		{
			outpath.append("/denscf-beta.txt");
			break;
		}
		case 532:
		{
			outpath.append("/denscf-total.txt");
			break;
		}
		case 534:
		{
			outpath.append("/denscf-spin.txt");
			break;
		}
		case 536:
		{
			outpath.append("/fockra.txt");
			break;
		}
		case 538:
		{
			outpath.append("/fockrb.txt");
			break;
		}
		default: 
		{
			outpath.append("/mt-");
			outpath.append(inttostring(option));
			outpath.append(".txt");
			break;
		}
		}
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str());
		for (i = 1; i <= nbasis; i++)
		{
			for (j = 1; j <= i; j++)
			{
				in_data >> getsome;
				getsome = replace_word(getsome, "dD", 'e');
				out_data << fixed << showpoint;
				out_data << setw(20) << getsome;
			}
			out_data << endl;
		}
		out_data.close();
		in_data.close();
	}

	cout << "Normal Terminate !";
}
/******************************************************************************
This function can be used to output several different matrix,
such as MO coefficient.
524R, 526R
by Tian
******************************************************************************/
void readg09rwf::get003(int option)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09pathfile.c_str());
	if (!in_data.is_open()) return;
	in_data.close();
	if (nbasis == 0)
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("Number of basis functions can't be 0.");
#else
		cout << "Number of basis functions can't be 0." << endl;
#endif
		return;
	}
	// double check the length
	{
		int getlen = 0;
		int callen;

		getlen = findinteger(g09pathfile, "length");
		callen = nbasis*nbasis;
		if (getlen != callen)
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("Number of basis functions is not correct.");
#else
			cout << "Number of basis functions is not correct." << endl;
#endif
			return;
		}
	}
	// read and output the matrix.
	{
		string getsome;
		string outpath;
		int i, j;
		// read title;
		in_data.open(g09pathfile.c_str());
		do
		{
			in_data >> getsome;
			if (getsome == "right):")
			{
				break;
			}
		} while (in_data.good());
		// output
		outpath = path;
		switch (option)
		{
		case 524:
		{
			outpath.append("/MOra.txt");
			break;
		}
		case 526:
		{
			outpath.append("/MOrb.txt");
			break;
		}
		default:
		{
			outpath.append("/mt-");
			outpath.append(inttostring(option));
			outpath.append(".txt");
			break;
		}
		}
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str());
		for (i = 1; i <= nbasis; i++)
		{
			for (j = 1; j <= nbasis; j++)
			{
				in_data >> getsome;
				getsome = replace_word(getsome, "dD", 'e');
				out_data << fixed << showpoint;
				out_data << setw(20) << getsome;
			}
			out_data << "\n";
		}
		out_data.close();
		in_data.close();
	}

	cout << "Normal Terminate !" << endl;
}
/******************************************************************************
This function can be used to output matrix.
522R
by Tian
******************************************************************************/
void readg09rwf::get004()
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09pathfile.c_str());
	if (!in_data.is_open()) return;
	in_data.close();
	if (nbasis == 0)
	{
#ifdef GPVIEW_WITH_GUI
		Fl::error("Number of basis functions can't be 0.");
#else
		cout << "Number of basis functions can't be 0." << endl;
#endif
		return;
	}
	// double check the length
	{
		int getlen = 0;
		int callen;

		getlen = findinteger(g09pathfile, "length");
		callen = nbasis * 2;
		if (getlen != callen)
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("Number of basis functions is not correct.");
#else
			cout << "Number of basis functions is not correct." << endl;
#endif
			return;
		}
	}
	// read and output the matrix.
	{
		string getsome;
		string outpath;
		int i;
		// begin to read
		in_data.open(g09pathfile.c_str());
		do
		{
			in_data >> getsome;
			if (getsome == "right):")
			{
				break;
			}
		} while (in_data.good());
		// output MOenra
		outpath = path;
		outpath.append("/MOenra.txt");
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str());
		for (i = 1; i <= nbasis; i++)
		{
			in_data >> getsome;
			getsome = replace_word(getsome, "dD", 'e');
			out_data << fixed << showpoint;
			out_data << setw(20) << getsome;
		}
		out_data.close();
		// output MOenrb
		outpath = path;
		outpath.append("/MOenrb.txt");
		cout << "write " << outpath << "\n";
		out_data.open(outpath.c_str());
		for (i = 1; i <= nbasis; i++)
		{
			in_data >> getsome;
			getsome = replace_word(getsome, "dD", 'e');
			out_data << fixed << showpoint;
			out_data << setw(20) << getsome;
		}
		out_data.close();

		in_data.close();
	}

	cout << "Normal Terminate !" << endl;
}
/******************************************************************************
This function can be used to output matrix.
635R
by Tian
******************************************************************************/
void readg09rwf::get005(int mseek, int noa, int nob, int nva, int nvb)
{
	ifstream in_data;
	ofstream out_data;

	in_data.open(g09pathfile.c_str());
	if (!in_data.is_open()) return;
	in_data.close();
	// double check the length
	{
		int getlen = 0;
		int callen;

		getlen = findinteger(g09pathfile, "length");
		callen = 12 + 2 * mseek*(noa*nva + nob*nvb) + mseek; // the order
		cout << "Total Length of elements = " << getlen << endl;
		cout << "Total Length of elements = " << callen << endl;
		if (getlen != callen)
		{
#ifdef GPVIEW_WITH_GUI
			Fl::error("The parameters are not correct.");
#else
			cout << "The parameters are not correct." << endl;
#endif
			return;
		}
	}
	// read and output the matrix.
	{
		string getsome;
		string outpath;
		int i, j, m, n, k;

		in_data.open(g09pathfile.c_str());
		do
		{
			in_data >> getsome;
			if (getsome == "right):")
			{
				break;
			}
		} while (in_data.good());
		// the first 12 is useless.
		for (i = 0; i <= 11; i++)
		{
			in_data >> getsome;
		}
		// read X+Y and X-Y
		for (i = 0; i <= 1; i++) // 0 for |x+y>, 1 for |x-y>
		{
			for (j = 1; j <= mseek; j++) // number of roots
			{
				for (m = 0; m <= 1; m++) // 0 for alpha, 1 for beta.
				{
					outpath = path;
					if (i == 0)
					{
						outpath.append("/pxpy-");
					}
					if (i == 1)
					{
						outpath.append("/pxny-");
					}
					outpath.append("rt");
					outpath.append(inttostring(j));
					if (m == 0)
					{
						outpath.append("-a.txt");
						out_data.open(outpath.c_str());
						out_data << fixed << showpoint;
						for (n = 1; n <= noa; n++)
						{
							for (k = 1; k <= nva; k++)
							{
								in_data >> getsome;
								getsome = replace_word(getsome, "dD", 'e');
								out_data << setw(20) << getsome;
							}
							out_data << "\n";
						}
					}
					if (m == 1)
					{
						outpath.append("-b.txt");
						out_data.open(outpath.c_str());
						out_data << fixed << showpoint;
						for (n = 1; n <= nob; n++)
						{
							for (k = 1; k <= nvb; k++)
							{
								in_data >> getsome;
								getsome = replace_word(getsome, "dD", 'e');
								out_data << setw(20) << getsome;
							}
							out_data << "\n";
						}
					}
					cout << "write " << outpath << "\n";
					out_data.close();
				}
			}
		}
		// the last mseek number of elements don't count. Let's double check.
		i = 0;
		do
		{
			in_data >> getsome;
			i++;
		} while (in_data.good());
		if (i - 1 != mseek)
		{
#ifdef GPVIEW_WITH_GUI
			cout << "Warning in reading. Last used elements not correct!" << endl;
#else
			cout << "Warning in reading. Last used elements not correct!" << endl;
#endif
			return;
		}
		else
		{
			cout << "Normal Terminate !" << endl;
		}
		in_data.close();
	}
}
