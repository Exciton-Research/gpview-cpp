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
#include "anaCIcoe.h"

using namespace std;
/******************************************************************************
setup
by Tian

pxpy -- plus x plus y, i.e. +x+y
pxny -- x-y
******************************************************************************/
void anaCIcoe::anacicoe_set()
{
	pxpypathfile = path;
	pxpypathfile.append("/pxpy-rt");
	pxpypathfile.append(inttostring(state));
	pxpypathfile.append("-");
	pxpypathfile.append(abcho);
	pxpypathfile.append(".txt");

	pxnypathfile = path;
	pxnypathfile.append("/pxny-rt");
	pxnypathfile.append(inttostring(state));
	pxnypathfile.append("-");
	pxnypathfile.append(abcho);
	pxnypathfile.append(".txt");

	Xnewpathfile = path;
	Xnewpathfile.append("/X");
	Xnewpathfile.append(abcho);
	Xnewpathfile.append(inttostring(state));
	Xnewpathfile.append("-new.txt");

	Xoldpathfile = path;
	Xoldpathfile.append("/X");
	Xoldpathfile.append(abcho);
	Xoldpathfile.append(inttostring(state));
	Xoldpathfile.append("-old.txt");

	Xactnewpathfile = path;
	Xactnewpathfile.append("/Xact");
	Xactnewpathfile.append(abcho);
	Xactnewpathfile.append(inttostring(state));
	Xactnewpathfile.append("-new.txt");

	Xactoldpathfile = path;
	Xactoldpathfile.append("/Xact");
	Xactoldpathfile.append(abcho);
	Xactoldpathfile.append(inttostring(state));
	Xactoldpathfile.append("-old.txt");
}
/******************************************************************************
Calculate and output the CI coefficient for X.
by Tian
******************************************************************************/
void anaCIcoe::anacicoe_0001(vector<double> &orben, double enen, string casidacho, string xpycho)
{
	ifstream in_data;
	ofstream out_data;

	{
		int i, j;
		int dimx, dimy;
		double getsome, num1, num2, num3, num4;
		double orbenocc, orbenvirt;

		dimx = 0;
		dimy = 0;
		if (abcho == "a")
		{
			dimx = noa;
			dimy = nva;
		}
		if (abcho == "b")
		{
			dimx = nob;
			dimy = nvb;
		}
		gsl_matrix * xpy = gsl_matrix_alloc(dimx, dimy);
		gsl_matrix * xny = gsl_matrix_alloc(dimx, dimy);
		gsl_matrix * xxx = gsl_matrix_alloc(dimx, dimy);
		// read X+Y
		cout << "read " << pxpypathfile << "\n";
		in_data.open(pxpypathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dimx - 1; i++)
		{
			for (j = 0; j <= dimy - 1; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(xpy, i, j, getsome);
			}
		}
		in_data.close();
		// read X-Y		
		cout << "read " << pxnypathfile << "\n";
		in_data.open(pxnypathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dimx - 1; i++)
		{
			for (j = 0; j <= dimy - 1; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(xny, i, j, getsome);
			}
		}
		in_data.close();
		// compute X.
		for (i = 0; i <= dimx - 1; i++)
		{
			for (j = 0; j <= dimy - 1; j++)
			{
				num1 = gsl_matrix_get(xpy, i, j);
				num2 = gsl_matrix_get(xny, i, j);
				if (xpycho == "XPY" || xpycho == "X+Y" || xpycho == "x+y" || xpycho == "true" || xpycho == "TRUE" || xpycho == "yes" || xpycho == "YES")
				{
					num3 = num1;
				}
				else
				{
					num3 = 0.5*(num1 + num2);
				}
				orbenocc = orben.at(nfc + i);
				orbenvirt = orben.at(nfc + dimx + j);
				if (casidacho == "Casida" || casidacho == "casida" || casidacho == "CASIDA" || casidacho == "true" || casidacho == "TRUE" || casidacho == "YES" || casidacho == "yes" || casidacho == "default")
				{
					num4 = sqrt((orbenvirt - orbenocc) / enen)*num3;//casida anxatz;
				}
				else
				{
					num4 = num3; // regular;
				}
				gsl_matrix_set(xxx, i, j, num4);
				// The coefficients will be normalized in the following function.
			}
		}
		// output the coefficient for X.
		cout << "write " << Xnewpathfile << "\n";
		out_data.open(Xnewpathfile.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << scientific;
		for (i = 0; i <= dimx - 1; i++)
		{
			for (j = 0; j <= dimy - 1; j++)
			{
				num1 = gsl_matrix_get(xxx, i, j);
				out_data << setw(5) << nfc + i + 1;
				out_data << setw(5) << nfc + dimx + j + 1;
				out_data << setw(20) << num1;
				out_data << "\n";
			}
		}
		out_data.close();

		gsl_matrix_free(xpy);
		gsl_matrix_free(xny);
		gsl_matrix_free(xxx);
	}

	return;
error:cout << "anacicoe_0001 error!\n";
}
/******************************************************************************
We use the threshhold to negelect the wavefunctions (slater determinant)
with very small CI coefficient.
by Tian

orbocc -- occupied orbital
orbvirt -- virtual orbital
******************************************************************************/
void anaCIcoe::anacicoe_0002(vector<int> & orbocc, vector<int> & orbvirt)
{
	ifstream in_data;
	ofstream out_data;

	{
		int i, j;
		int dimx, dimy;
		int num1, num2;
		string outpath;
		double num3;

		dimx = 0;
		dimy = 0;
		if (abcho == "a")
		{
			dimx = noa;
			dimy = nva;
		}
		if (abcho == "b")
		{
			dimx = nob;
			dimy = nvb;
		}
		// find CI coe satisfies some threshhold.
		cout << "read " << Xnewpathfile << "\n";
		in_data.open(Xnewpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 1; i <= dimx; i++)
		{
			for (j = 1; j <= dimy; j++)
			{
				in_data >> num1 >> num2 >> num3;
				if (pow(num3, 2.0) >= negstd)
				{
					orbocc.push_back(num1);
					orbvirt.push_back(num2);
				}
			}
		}
		in_data.close();

		cout << "read " << Xoldpathfile << "\n";
		in_data.open(Xoldpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 1; i <= dimx; i++)
		{
			for (j = 1; j <= dimy; j++)
			{
				in_data >> num1 >> num2 >> num3;
				if (pow(num3, 2.0) >= negstd)
				{
					orbocc.push_back(num1);
					orbvirt.push_back(num2);
				}
			}
		}
		in_data.close();
	}

	return;
error:cout << "anacicoe_0002 error!\n";
}
/******************************************************************************
Read data from the full space and output data in active space.
by Tian

orbmax, orbmin -- the label of highest virtual orbital and lowest occupied orbital
that will be considered in active space.
******************************************************************************/
void anaCIcoe::anacicoe_0003(int orbmax, int orbmin)
{
	ifstream in_data;
	ofstream out_data;

	{
		int i, j;
		int dimx, dimy;
		double getsome, num1;
		int num2, num3;
		double normnew, normold;

		dimx = 0;
		dimy = 0;
		if (abcho == "a")
		{
			dimx = noa;
			dimy = nva;
		}
		if (abcho == "b")
		{
			dimx = nob;
			dimy = nvb;
		}

		gsl_matrix * xold = gsl_matrix_alloc(dimx * dimy, 3);
		gsl_matrix * xnew = gsl_matrix_alloc(dimx * dimy, 3);
		// read Xold
		cout << "read " << Xoldpathfile << "\n";
		in_data.open(Xoldpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dimx*dimy - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(xold, i, j, getsome);
			}
		}
		in_data.close();
		// read Xnew
		cout << "read " << Xnewpathfile << "\n";
		in_data.open(Xnewpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dimx*dimy - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(xnew, i, j, getsome);
			}
		}
		in_data.close();
		// compute normalization constants.
		normold = 0.0;
		for (i = 0; i <= dimx*dimy - 1; i++)
		{
			num2 = doubletoint(gsl_matrix_get(xold, i, 0));
			num3 = doubletoint(gsl_matrix_get(xold, i, 1));
			if (num2 >= orbmin && num3 <= orbmax)
			{
				num1 = gsl_matrix_get(xold, i, 2);
				normold = normold + num1*num1;
			}
		}
		normnew = 0.0;
		for (i = 0; i <= dimx*dimy - 1; i++)
		{
			num2 = doubletoint(gsl_matrix_get(xnew, i, 0));
			num3 = doubletoint(gsl_matrix_get(xnew, i, 1));
			if (num2 >= orbmin && num3 <= orbmax)
			{
				num1 = gsl_matrix_get(xnew, i, 2);
				normnew = normnew + num1*num1;
			}
		}
		// output the Xactold
		cout << "write " << Xactoldpathfile << "\n";
		out_data.open(Xactoldpathfile.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << scientific;
		for (i = 0; i <= dimx*dimy - 1; i++)
		{
			num2 = doubletoint(gsl_matrix_get(xold, i, 0));
			num3 = doubletoint(gsl_matrix_get(xold, i, 1));
			if (num2 >= orbmin && num3 <= orbmax)
			{
				num1 = gsl_matrix_get(xold, i, 2);
				out_data << setw(5) << num2;
				out_data << setw(5) << num3;
				//	out_data << setw(20) << num1/sqrt(normold*2.0); //normalize to 0.5.
				out_data << setw(20) << num1 / sqrt(normold); //normalize to 1.
				out_data << "\n";
			}
		}
		out_data.close();
		// output the Xactnew
		cout << "write " << Xactnewpathfile << "\n";
		out_data.open(Xactnewpathfile.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		out_data << scientific;
		for (i = 0; i <= dimx*dimy - 1; i++)
		{
			num2 = doubletoint(gsl_matrix_get(xnew, i, 0));
			num3 = doubletoint(gsl_matrix_get(xnew, i, 1));
			if (num2 >= orbmin && num3 <= orbmax)
			{
				num1 = gsl_matrix_get(xnew, i, 2);
				out_data << setw(5) << num2;
				out_data << setw(5) << num3;
				//	out_data << setw(20) << num1/sqrt(normnew*2.0); // normalize to 0.5
				out_data << setw(20) << num1 / sqrt(normnew); // normalize to 1.
				// It depends on how we compute the overlap. 
				// If we divide the ci overlap by 1/sqrt(2), here we only need to normalize the coefficient to 1. 
				// Otherwise, normalize to 0.5.
				out_data << "\n";
			}
		}
		out_data.close();

		gsl_matrix_free(xnew);
		gsl_matrix_free(xold);
	}

	return;
error:cout << "anacicoe_0003 error!\n";
}

#endif
