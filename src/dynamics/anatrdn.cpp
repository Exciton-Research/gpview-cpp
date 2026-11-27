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
#include "anatrdn.h"

using namespace std;
/******************************************************************************
setup
by Tian
******************************************************************************/
void anatrdn::setup()
{
	trdnpathfile = path;
	trdnpathfile.append("/");
	trdnpathfile.append("praAO");
	trdnpathfile.append(inttostring(state));
	trdnpathfile.append("-00.txt");

	sspathfile = path;
	sspathfile.append("/");
	sspathfile.append("ss.txt");

	ctrdnpathfile = path;
	ctrdnpathfile.append("/");
	ctrdnpathfile.append("pra");
	ctrdnpathfile.append(inttostring(state));
	ctrdnpathfile.append("-00.txt");

	diagtrdnpathfile = path;
	diagtrdnpathfile.append("/");
	diagtrdnpathfile.append("pra");
	diagtrdnpathfile.append(inttostring(state));
	diagtrdnpathfile.append("-00.txt");

	ctctpathfile = path;
	ctctpathfile.append("/");
	ctctpathfile.append("pctn");
	ctctpathfile.append(inttostring(state));
	ctctpathfile.append("-00.txt");
}
/******************************************************************************
transform the transition density matrix in atomic orbital space to transition
density matrix in atomic space.
by Tian

atbasis -- the number of basis functions for each atom.
cho -- method used to calculate the transition density matrix in atomic space.
Note: In this part, the transition density matrix is transposed.
******************************************************************************/
void anatrdn::matrix2contourplot(vector<int> &atbasis, int cho)
{
	ifstream in_data;
	ofstream out_data;

	// read the transition density matrix
	gsl_matrix * trdn = gsl_matrix_alloc(nbasis, nbasis);
	gsl_matrix * ctrdn = gsl_matrix_alloc(natoms, natoms);

	{
		int m, n;
		double getsome;

		cout << "read " << trdnpathfile << "\n";
		in_data.open(trdnpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (m = 0; m <= nbasis - 1; m++)
		{
			for (n = 0; n <= nbasis - 1; n++)
			{
				in_data >> getsome;
				gsl_matrix_set(trdn, m, n, getsome);
			}
		}
		in_data.close();
	}
	// produce the matrix.
	// method 1, same with Sergei's method.
	// sum of absolute value diagonal elements.
	// sum of the square of the off diagonal elements.
	if (cho == 1)
	{
		int i, j, m, n, a, b;
		double calsome;

		for (m = 0, i = 0; m <= natoms - 1; i += atbasis.at(m), m++)
		{
			for (n = 0, j = 0; n <= natoms - 1; j += atbasis.at(n), n++)
			{
				calsome = 0.0;
				if (m == n)
				{
					for (a = 0; a <= atbasis.at(m) - 1; a++)
					{
						calsome += abs(gsl_matrix_get(trdn, i + a, j + a));
					}
					gsl_matrix_set(ctrdn, m, n, calsome);
				}
				else
				{
					for (a = 0; a <= atbasis.at(m) - 1; a++)
					{
						for (b = 0; b <= atbasis.at(n) - 1; b++)
						{
							calsome += pow(gsl_matrix_get(trdn, i + a, j + b), 2.0);
						}
					}
					gsl_matrix_set(ctrdn, m, n, sqrt(calsome));
				}
			}

		}
	}
	// method2
	// sum of all the square of elements.
	// then take the sqrt
	if (cho == 2)
	{
		int i, j, m, n, a, b;
		double calsome;

		for (m = 0, i = 0; m <= natoms - 1; i += atbasis.at(m), m++)
		{
			for (n = 0, j = 0; n <= natoms - 1; j += atbasis.at(n), n++)
			{
				calsome = 0.0;
				for (a = 0; a <= atbasis.at(m) - 1; a++)
				{
					for (b = 0; b <= atbasis.at(n) - 1; b++)
					{
						calsome += pow(gsl_matrix_get(trdn, i + a, j + b), 2.0);
					}
				}
				gsl_matrix_set(ctrdn, m, n, sqrt(calsome));
			}

		}
	}
	// method3
	// sum all the square of elements.
	// the same as the charge transfer number matrices, where each atom is treated as one part.
	if (cho == 3)
	{
		int i, j, m, n, a, b;
		double calsome;

		for (m = 0, i = 0; m <= natoms - 1; i += atbasis.at(m), m++)
		{
			for (n = 0, j = 0; n <= natoms - 1; j += atbasis.at(n), n++)
			{
				calsome = 0.0;
				for (a = 0; a <= atbasis.at(m) - 1; a++)
				{
					for (b = 0; b <= atbasis.at(n) - 1; b++)
					{
						calsome += pow(gsl_matrix_get(trdn, i + a, j + b), 2.0);
					}
				}
				gsl_matrix_set(ctrdn, m, n, calsome);
			}

		}
	}
	// method 4
	// sum the absolute value of elements.
	if (cho == 4)
	{
		int i, j, m, n, a, b;
		double calsome;

		for (m = 0, i = 0; m <= natoms - 1; i += atbasis.at(m), m++)
		{
			for (n = 0, j = 0; n <= natoms - 1; j += atbasis.at(n), n++)
			{
				calsome = 0.0;
				for (a = 0; a <= atbasis.at(m) - 1; a++)
				{
					for (b = 0; b <= atbasis.at(n) - 1; b++)
					{
						calsome += abs(gsl_matrix_get(trdn, i + a, j + b));
					}
				}
				gsl_matrix_set(ctrdn, m, n, calsome);
			}

		}
	}
	// write the transition density matrix in atomic space.
	{
		int m, n;

		cout << "write " << ctrdnpathfile << "\n";
		out_data.open(ctrdnpathfile.c_str());
		for (m = 0; m <= natoms - 1; m++)
		{
			for (n = 0; n <= natoms - 1; n++)
			{
				out_data << showpoint << fixed;
				out_data << setprecision(8);
				out_data << scientific;
				// matrix from gaussian. x --> electron y --> hole
				out_data << setw(20) << gsl_matrix_get(ctrdn, m, n);
				//	transpose of the matrix. x --> hole y --> electron
				//	out_data << setw(20) << gsl_matrix_get( ctrdn, n, m); 
			}
			out_data << "\n";
		}
		out_data.close();
	}

	gsl_matrix_free(trdn);
	gsl_matrix_free(ctrdn);

	return;
error:cout << "anatrdn::anatrdn_9999 error!\n";
}
/******************************************************************************
get the diagonal elements of trdn
by Tian

diagtrdn -- the diagonal elements of transition density matrix in atomic orbital
space.
******************************************************************************/
void anatrdn::matrixDiag(vector<double> &diagtrdn)
{
	ifstream in_data;
	ofstream out_data;
	gsl_matrix * trdn = gsl_matrix_alloc(nbasis, nbasis);

	{
		int m, n;
		double getsome;
		// read data		
		cout << "read " << trdnpathfile << "\n";
		in_data.open(trdnpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (m = 0; m <= nbasis - 1; m++)
		{
			for (n = 0; n <= nbasis - 1; n++)
			{
				in_data >> getsome;
				gsl_matrix_set(trdn, m, n, getsome);
			}
		}
		in_data.close();
		// write data
		for (m = 0; m <= nbasis - 1; m++)
		{
			getsome = gsl_matrix_get(trdn, m, m);
			diagtrdn.push_back(getsome);
		}
		cout << "The number of diagonal elements: " << diagtrdn.size();
	}

	gsl_matrix_free(trdn);

	return;
error: cout << "anatrdn 9998 error\n";
}
/******************************************************************************
calculate the charge transfer property.
Each atom is treated as one part.
See reference:
Felix Plasser, Hans Lischka, Analysis of Excitonic and Charge Transfer Interactions
from Quantum Chemical Calculations, JCTC 2013, 8, 2777-2789.
by Tian

atbasis -- the number of basis functions for each atom.
******************************************************************************/
void anatrdn::chargetransfermatrix(vector<int> &atbasis)
{
	ifstream in_data;
	ofstream out_data;

	gsl_matrix * trdn = gsl_matrix_alloc(nbasis, nbasis);
	gsl_matrix * ctct = gsl_matrix_alloc(natoms, natoms);
	gsl_matrix * ss = gsl_matrix_alloc(nbasis, nbasis);
	gsl_matrix * pd1 = gsl_matrix_alloc(nbasis, nbasis);
	gsl_matrix * pd2 = gsl_matrix_alloc(nbasis, nbasis);

	gsl_matrix_set_zero(trdn);
	gsl_matrix_set_zero(ctct);
	gsl_matrix_set_zero(ss);
	gsl_matrix_set_zero(pd1);
	gsl_matrix_set_zero(pd2);
	// read the transition density matrix
	{
		int m, n;
		double getsome;

		cout << "read " << trdnpathfile << "\n";
		in_data.open(trdnpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (m = 0; m <= nbasis - 1; m++)
		{
			for (n = 0; n <= nbasis - 1; n++)
			{
				in_data >> getsome;
				gsl_matrix_set(trdn, m, n, getsome);
			}
		}
		in_data.close();
	}
	// read overlap matrix.
	{
		int m, n;
		double getsome;

		cout << "read " << sspathfile << "\n";
		in_data.open(sspathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (m = 0; m <= nbasis - 1; m++)
		{
			for (n = 0; n <= m; n++)
			{
				in_data >> getsome;
				gsl_matrix_set(ss, m, n, getsome);
				gsl_matrix_set(ss, n, m, getsome);
			}
		}
		in_data.close();
	}
	// calculate the ct matrix
	gsl_blas_dgemm(CblasNoTrans, CblasNoTrans, 1.0, trdn, ss, 0.0, pd1);
	gsl_blas_dgemm(CblasNoTrans, CblasNoTrans, 1.0, ss, trdn, 0.0, pd2);
	gsl_matrix_mul_elements(pd1, pd2);
	{
		int i, j, m, n, a, b;
		double calsome;

		for (m = 0, i = 0; m <= natoms - 1; i += atbasis.at(m), m++)
		{
			for (n = 0, j = 0; n <= natoms - 1; j += atbasis.at(n), n++)
			{
				calsome = 0.0;
				for (a = 0; a <= atbasis.at(m) - 1; a++)
				{
					for (b = 0; b <= atbasis.at(n) - 1; b++)
					{
						calsome += gsl_matrix_get(pd1, i + a, j + b);
					}
				}
				gsl_matrix_set(ctct, m, n, calsome);
			}

		}
	}
	// write the ct matrix.
	{
		int m, n;

		cout << "write " << ctctpathfile << "\n";
		out_data.open(ctctpathfile.c_str());
		for (m = 0; m <= natoms - 1; m++)
		{
			for (n = 0; n <= natoms - 1; n++)
			{
				out_data << showpoint << fixed;
				out_data << setprecision(8);
				out_data << scientific;
				// 	output the wave function.
				out_data << setw(20) << sqrt(gsl_matrix_get(ctct, m, n));
				//	output the probability.
				//	out_data << setw(20) << gsl_matrix_get( ctct, m, n);
				//	charge transfer number matrix is transposed.
				//	out_data << setw(20) << gsl_matrix_get( ctct, n, m);
			}
			out_data << "\n";
		}
		out_data.close();
	}
	// calculate the total charge transfer number.
	{
		int i, j;
		double tmpnum = 0.0;

		for (i = 0; i <= natoms - 1; i++)
		{
			for (j = 0; j <= natoms - 1; j++)
			{
				tmpnum += gsl_matrix_get(ctct, i, j);
			}
		}

		cout << "The following number should be close to 1.0.\n";
		cout << "Sum of charge transfer number: " << tmpnum << "\n";
	}
	// sum of off diagonal elements.
	// calculate the charge transfer character.
	/*	{
	int i, j;
	double tmpnum = 0.0;

	for( i = 0; i <= natoms-1; i++ )
	{
	for( j = 0; j <= natoms-1; j++ )
	{
	if( i != j )
	{
	tmpnum += gsl_matrix_get( ctct, i, j );
	}
	}
	}
	cout << "Charge transfer character is not well defined.\n";
	cout << "Charge transfer character: " << tmpnum << "\n";
	}
	*/

	gsl_matrix_free(trdn);
	gsl_matrix_free(ctct);
	gsl_matrix_free(ss);
	gsl_matrix_free(pd1);
	gsl_matrix_free(pd2);

	return;
error:cout << "anatrdn::anatrdn_9997 error!\n";
}
/******************************************************************************
Note: This function is not used so far.
calculate the charge transfer properties.
by Tian

nparts -- the number of parts
atpartlabel -- label each atom, belong to which part.
******************************************************************************/
void anatrdn::chargetransferproperty(int nparts, vector<int> &atpartlabel)
{
	cout << "This is state " << state << "\n";

	ifstream in_data;
	ofstream out_data;

	gsl_matrix * ctct = gsl_matrix_alloc(natoms, natoms);
	gsl_matrix * ctpart = gsl_matrix_alloc(nparts, nparts);
	gsl_matrix_set_zero(ctct);
	gsl_matrix_set_zero(ctpart);
	// read the charge transfer number matrix.
	{
		int m, n;
		double getsome;

		cout << "read " << ctctpathfile << "\n";
		in_data.open(ctctpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (m = 0; m <= natoms - 1; m++)
		{
			for (n = 0; n <= natoms - 1; n++)
			{
				in_data >> getsome;
				gsl_matrix_set(ctct, m, n, getsome);
			}
		}
		in_data.close();
	}
	// calculate the total charge transfer number.
	double totalctnum;
	{
		int i, j;
		double tmpnum = 0.0;

		for (i = 0; i <= natoms - 1; i++)
		{
			for (j = 0; j <= natoms - 1; j++)
			{
				tmpnum += gsl_matrix_get(ctct, i, j);
			}
		}

		totalctnum = tmpnum;
		cout << "The following number should be close to 1.0.\n";
		cout << "Sum of charge transfer number: " << tmpnum << "\n";
	}
	// calculate the matrix of charge transfer number
	{
		int m, n, i, j;
		double tmpnum;

		for (i = 0; i <= nparts - 1; i++)
		{
			for (j = 0; j <= nparts - 1; j++)
			{
				tmpnum = 0.0;
				for (m = 0; m <= natoms - 1; m++)
				{
					for (n = 0; n <= natoms - 1; n++)
					{
						if (atpartlabel.at(m) == i && atpartlabel.at(n) == j)
						{
							tmpnum += gsl_matrix_get(ctct, m, n);
						}
					}
				}
				gsl_matrix_set(ctpart, i, j, tmpnum);
			}
		}
		cout << "Matrix (Charge Transfer Numbers)\n";
		cout << showpoint << fixed;
		cout << setprecision(8);
		out_data << scientific;
		for (m = 0; m <= nparts - 1; m++)
		{
			for (n = 0; n <= nparts - 1; n++)
			{
				cout << setw(20) << gsl_matrix_get(ctpart, m, n);
			}
			cout << "\n";
		}
	}
	// calculate the charge transfer character.
	{
		int i, j;
		double tmpnum1;
		double tmpnum2;

		tmpnum1 = 0.0;
		for (i = 0; i <= nparts - 1; i++)
		{
			for (j = 0; j <= nparts - 1; j++)
			{
				if (i != j)
				{
					tmpnum1 += gsl_matrix_get(ctpart, i, j);
				}
			}
		}
		tmpnum2 = tmpnum1 / totalctnum;
		cout << "Charge Transfer Character (CT) = " << tmpnum2 << "\n";
	}
	// calculate the participation ratio.
	double prpr;
	{
		int i, j;
		double tmpnum1;
		double tmpnum2;
		double tmppri = 0.0;
		double tmpprf = 0.0;
		double tmppr = 0.0;

		tmpnum1 = 0.0;
		tmpnum2 = 0.0;
		for (i = 0; i <= nparts - 1; i++)
		{
			tmpnum1 = 0.0;
			for (j = 0; j <= nparts - 1; j++)
			{
				tmpnum1 += gsl_matrix_get(ctpart, i, j);
			}
			tmpnum2 += pow(tmpnum1, 2.0);
		}
		tmppri = totalctnum * totalctnum / tmpnum2;
		tmpnum1 = 0.0;
		tmpnum2 = 0.0;
		for (i = 0; i <= nparts - 1; i++)
		{
			tmpnum1 = 0.0;
			for (j = 0; j <= nparts - 1; j++)
			{
				tmpnum1 += gsl_matrix_get(ctpart, j, i);
			}
			tmpnum2 += pow(tmpnum1, 2.0);
		}
		tmpprf = totalctnum * totalctnum / tmpnum2;
		tmppr = (tmppri + tmpprf) / 2.0;
		prpr = tmppr;
		cout << "Participation Ratio = " << tmppr << "\n";
	}
	// calculate the participation ratio only consider the diagonal elements.
	{
		int i;
		double tmpnum1;
		double tmpct1;
		double tmpct2;
		double tmppr = 0.0;

		tmpnum1 = 0.0;
		for (i = 0; i <= nparts - 1; i++)
		{
			tmpnum1 += gsl_matrix_get(ctpart, i, i);
		}
		tmpct1 = pow(tmpnum1, 2.0);

		tmpnum1 = 0.0;
		for (i = 0; i <= nparts - 1; i++)
		{
			tmpnum1 += pow(gsl_matrix_get(ctpart, i, i), 2.0);
		}
		tmpct2 = tmpnum1;
		tmppr = tmpct1 / tmpct2;
		cout << "Participation Ratio ( diagonal only ) = " << tmppr << "\n";
	}
	// calculate the coherence length of excited state.
	{
		int i, j;
		double tmpnum1;
		double tmpnum2;

		tmpnum1 = 0.0;
		for (i = 0; i <= nparts - 1; i++)
		{
			for (j = 0; j <= nparts - 1; j++)
			{
				tmpnum1 += pow(gsl_matrix_get(ctpart, i, j), 2.0);
			}
		}
		tmpnum2 = totalctnum * totalctnum / (prpr * tmpnum1);
		cout << "Coherence length = " << tmpnum2 << "\n";
	}

	gsl_matrix_free(ctpart);
	gsl_matrix_free(ctct);

	return;
error:cout << "anatrdn::anatrdn_9996 error!\n";
}

#endif
