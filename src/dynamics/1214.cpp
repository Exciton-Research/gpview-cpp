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
#include "GenFunc.h"
#include "ReadG09log.h"
#include "CIoverlap20.h"
#include "1000.h"

using namespace std;
/******************************************************************************
compute the CI overlap matrix.
Same with 1206.cpp but with different method.
Since our system is closed shell system, we only need to consider alpha or beta.
by Tian
******************************************************************************/
void gpv_1214(string loginfile, double negstd, int mcho)
{
	ifstream in_data;
	ofstream out_data;
	// read para from log file
	int nstates;
	vector<int> tppara;
	readg09log tplog;

	tplog.g09logpathfile = loginfile;
	tplog.g09_set();
	tplog.get635Parameters(tppara);
	nstates = tplog.getNumberofExcitedStates();
	// read the matrix
	int nbasis, nae, nbe, noa, nob, nva, nvb, nfc, nfv;
	int orbmax, orbmin;
	CIoverlap20 tpci;

	nbasis = tppara.at(0);
	nae = tppara.at(1);
	nbe = tppara.at(2);
	nfc = tppara.at(3);
	nfv = tppara.at(4);
	noa = tppara.at(6);
	nob = tppara.at(7);
	nva = tppara.at(8);
	nvb = tppara.at(9);

	tpci.nbasis = nbasis;
	tpci.nae = nae;
	tpci.nbe = nbe;
	tpci.noa = noa;
	tpci.nob = nob;
	tpci.nva = nva;
	tpci.nvb = nvb;
	tpci.nfc = nfc;
	tpci.nfv = nfv;
	tpci.negstd = negstd;
	// read SS and MOs.
	gsl_matrix * ss = gsl_matrix_alloc(nbasis, nbasis);
	gsl_matrix * mtSS = gsl_matrix_alloc(nbasis, nbasis);
	gsl_matrix * morabra = gsl_matrix_alloc(nbasis, nbasis);
	gsl_matrix * moraket = gsl_matrix_alloc(nbasis, nbasis);

	gsl_matrix_set_zero(ss);
	gsl_matrix_set_zero(mtSS);
	gsl_matrix_set_zero(morabra);
	gsl_matrix_set_zero(moraket);
	// Read overlap matrix
	{
		int i, j;
		string sspath;
		double getsome;
		gsl_matrix * tmpss = gsl_matrix_alloc(2 * nbasis, 2 * nbasis);
		gsl_matrix_set_zero(tmpss);

		sspath = "ss.txt";
		cout << "read " << sspath << "\n";
		in_data.open(sspath.c_str());
		for (i = 0; i <= 2 * nbasis - 1; i++)
		{
			for (j = 0; j <= i; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(tmpss, i, j, getsome);
			}
		}
		in_data.close();
		for (i = 0; i <= nbasis - 1; i++)
		{
			for (j = 0; j <= nbasis - 1; j++)
			{
				getsome = gsl_matrix_get(tmpss, i + nbasis, j);
				gsl_matrix_set(ss, i, j, getsome);
			}
		}

		gsl_matrix_free(tmpss);
		//	out_data.open("aoSS.txt");
		//	out_data << showpoint << fixed;
		//	out_data << setprecision(8);
		//	out_data << scientific;
		//	for(i = 0; i <= nbasis-1; i++)
		//	{
		//		for(j = 0; j <= nbasis-1; j++)
		//		{
		//			out_data << setw(5) << i+1 << setw(5) << j+1 << setw(20) << gsl_matrix_get(ss, i, j) << endl;
		//		}
		//	}
		//	out_data.close();
	}
	// read MOs
	{
		int i, j;
		string mopath;
		double getsome;
		// read morabra;
		mopath = "MOra-old.txt";
		cout << "read " << mopath << "\n";
		in_data.open(mopath.c_str());
		for (i = 0; i <= nbasis - 1; i++)
		{
			for (j = 0; j <= nbasis - 1; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(morabra, i, j, getsome);
			}
		}
		in_data.close();
		// read moraket;
		mopath = "MOra-new.txt";
		cout << "read " << mopath << "\n";
		in_data.open(mopath.c_str());
		for (i = 0; i <= nbasis - 1; i++)
		{
			for (j = 0; j <= nbasis - 1; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(moraket, j, i, getsome); // Transpose matrix
			}
		}
		in_data.close();
	}
	// calculate the C(t)S(t,t+deltat)C(t+deltat)^T
	{
		gsl_matrix * pd1 = gsl_matrix_alloc(nbasis, nbasis);

		gsl_matrix_set_zero(pd1);
		gsl_blas_dgemm(CblasNoTrans, CblasNoTrans, 1.0, morabra, ss, 0.0, pd1);
		gsl_blas_dgemm(CblasNoTrans, CblasNoTrans, 1.0, pd1, moraket, 0.0, mtSS);
		/*
		for( int i = 0; i <= nbasis-1; i++ )
		{
		cout << " " << gsl_matrix_get( mtSS, i, i );
		}
		cout << "\n";
		*/
		double calsome = 0.0;
		out_data.open("mtSS.txt");
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << scientific;
		for (int i = 0; i <= nbasis - 1; i++)
		{
			for (int j = 0; j <= nbasis - 1; j++)
			{
				if (j == i)
				{
					calsome += abs(gsl_matrix_get(mtSS, i, j) - 1.0);
				}
				else
				{
					calsome += abs(gsl_matrix_get(mtSS, i, j));
				}
				out_data << setw(5) << i + 1 << setw(5) << j + 1 << setw(20) << gsl_matrix_get(mtSS, i, j) << endl;
			}
		}
		out_data << "CSC^T - I " << calsome << endl;
		out_data.close();

		out_data.open("mtSS-diag.txt");
		out_data << showpoint << fixed;
		out_data << setprecision(3);
		for (int i = 0; i <= nbasis - 1; i++)
		{
			out_data << setw(8) << gsl_matrix_get(mtSS, i, i);
		}
		out_data.close();

		gsl_matrix_free(pd1);
	}
	// get the orbmax and orbmin.
	{
		string tmppath;

		tmppath = "actspace.tmp";
		orbmax = findinteger(tmppath, "HighMO=");
		orbmin = findinteger(tmppath, "LowMO=");
	}
	// calculate the CI overlap. 
	tpci.orbmax = orbmax;
	tpci.orbmin = orbmin;
	tpci.mtSS = mtSS;
	{
		int i, j;
		int istep;
		double getsome;
		string cipath, cioutpath;
		string tmppath;
		gsl_matrix* tmpmt = gsl_matrix_alloc(nstates + 1, nstates + 1);

		cipath = "/cioverlap.tmp";
		cout << "write " << cipath << "\n";
		out_data.open(cipath.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << scientific;
		for (i = 0; i <= nstates; i++)
		{
			for (j = 0; j <= nstates; j++)
			{
				if (i != j)
				{
					tpci.sbra = i;
					tpci.sket = j;
					tpci.CIoverlap20_set();
					if (i == 0)
					{
						out_data << scientific;
						if (mcho == 1)
						{
							out_data << setw(20) << tpci.CIoverlap20_0001();
						}
						if (mcho == 2)
						{
							out_data << setw(20) << tpci.CIoverlap20_0004();
						}
						if (mcho == 3)
						{
							out_data << setw(20) << tpci.CIoverlap20_0007();
						}
					}
					if (j == 0)
					{
						out_data << scientific;
						if (mcho == 1)
						{
							out_data << setw(20) << tpci.CIoverlap20_0002();
						}
						if (mcho == 2)
						{
							out_data << setw(20) << tpci.CIoverlap20_0005();
						}
						if (mcho == 3)
						{
							out_data << setw(20) << tpci.CIoverlap20_0008();
						}
					}
					if (i != 0 && j != 0)
					{
						out_data << scientific;
						if (mcho == 1)
						{
							//	cout << "0003" << endl;
							//	cout << setw(20) << tpci.CIoverlap20_0003() << endl;
							out_data << setw(20) << tpci.CIoverlap20_0003();
						}
						if (mcho == 2)
						{
							//	cout << "0006" << endl;
							//	cout << setw(20) << tpci.CIoverlap20_0006() << endl;
							out_data << setw(20) << tpci.CIoverlap20_0006();
						}
						if (mcho == 3)
						{
							//	cout << "0009" << endl;
							//	cout << setw(20) << tpci.CIoverlap20_0009() << endl;
							out_data << setw(20) << tpci.CIoverlap20_0009();
						}
					}
				}
				else
				{
					tpci.sbra = i;
					tpci.sket = j;
					tpci.CIoverlap20_set();

					out_data << scientific;
					if (i == 0)
					{
						out_data << setw(20) << tpci.CIoverlap20_0000();
					}
					else
					{
						if (mcho == 1)
						{
							out_data << setw(20) << tpci.CIoverlap20_0003();
						}
						if (mcho == 2)
						{
							out_data << setw(20) << tpci.CIoverlap20_0006();
						}
						if (mcho == 3)
						{
							out_data << setw(20) << tpci.CIoverlap20_0009();
						}
					}
				}
			}
			out_data << "\n";
		}
		out_data.close();
		// output cioverlap.
		tmppath = "step.in";
		in_data.open(tmppath.c_str());
		in_data >> istep;
		in_data.close();

		in_data.open(cipath.c_str());
		for (i = 0; i <= nstates; i++)
		{
			for (j = 0; j <= nstates; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(tmpmt, i, j, getsome);
			}
		}
		in_data.close();
		// output
		cioutpath = "gpv_cioverlap.txt";
		cout << "write " << cioutpath << endl;
		out_data.open(cioutpath.c_str(), ios::app);
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << setw(5) << istep << endl;
		for (i = 0; i <= nstates; i++)
		{
			for (j = 0; j <= nstates; j++)
			{
				out_data << setw(20) << gsl_matrix_get(tmpmt, i, j);
			}
			out_data << endl;
		}
		out_data.close();
		// output
		cioutpath = "gpv_cioverlap_plot.txt";
		cout << "write " << cioutpath << endl;
		out_data.open(cioutpath.c_str(), ios::app);
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		out_data << setw(5) << istep;
		for (i = 0; i <= nstates; i++)
		{
			for (j = 0; j <= nstates; j++)
			{
				out_data << setw(20) << gsl_matrix_get(tmpmt, i, j);
			}
		}
		out_data << endl;
		out_data.close();

		gsl_matrix_free(tmpmt);
	}

	gsl_matrix_free(ss);
	gsl_matrix_free(mtSS);
	gsl_matrix_free(morabra);
	gsl_matrix_free(moraket);
}

#endif
