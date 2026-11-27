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
#include "cislater.h"
#include "slatoverlap19.h"
#include "CIoverlap20.h"

using namespace std;
/******************************************************************************
setup
by Tian
******************************************************************************/
void CIoverlap20::CIoverlap20_set()
{
	Xabrapathfile = path;
	Xabrapathfile.append("/Xacta");
	Xabrapathfile.append(inttostring(sbra));
	Xabrapathfile.append("-old.txt");

	Xbbrapathfile = path;
	Xbbrapathfile.append("/Xactb");
	Xbbrapathfile.append(inttostring(sbra));
	Xbbrapathfile.append("-old.txt");

	Xaketpathfile = path;
	Xaketpathfile.append("/Xacta");
	Xaketpathfile.append(inttostring(sket));
	Xaketpathfile.append("-new.txt");

	Xbketpathfile = path;
	Xbketpathfile.append("/Xactb");
	Xbketpathfile.append(inttostring(sket));
	Xbketpathfile.append("-new.txt");
}

/******************************************************************************
calculate the nonadiabatic coupling terms.
between the ground state and excited state.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0000()
{
	double nacsnum;
	// do the CI overlaps
	{
		int num1, num2, num4, num5;
		double getsome, calsome, num3, num6;
		vector<int> slatbra;
		vector<int> slatket;
		cislater wfbra;
		cislater wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;
		wfbra.maxorb = nfc + noa;
		wfket.maxorb = nfc + noa;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<g|g>
		num1 = nfc + noa;
		num2 = nfc + noa;
		num3 = 1.0;
		num4 = nfc + noa;
		num5 = nfc + noa;
		num6 = 1.0;

		calsome = 0.0;
		if (abs(num3*num6) >= negstd)
		{
			wfbra.cislater_0001(slatbra, num1, num2, 1);
			wfket.cislater_0001(slatket, num4, num5, 1);
			calsome = tmpoverlap.slatoverlap19_0001(slatbra, slatket);
			calsome = num3 * num6 * calsome;
		}
		getsome += calsome;

		nacsnum = getsome;

		slatket.clear();
		slatbra.clear();
	}

	return nacsnum;
}

/******************************************************************************
calculate the nonadiabatic coupling terms.
between the ground state and excited state.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0001()
{

	ifstream in_data;
	ofstream out_data;

	double nacsnum;
	//	read CI coefficients
	gsl_matrix * Xaket = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbket = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);

	gsl_matrix_set_zero(Xaket);
	gsl_matrix_set_zero(Xbket);
	{
		int i, j;
		int dim1;
		double getsome;

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xaketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xaket, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbket, i, j, getsome);
			}
		}
		in_data.close();
	}
	// do the CI overlaps
	{
		int j, n;
		int num1, num2, num4, num5;
		int dimket, spinket;
		double getsome, calsome, num3, num6;
		vector<int> slatbra;
		vector<int> slatket;
		gsl_matrix * mtket;
		cislater wfbra;
		cislater wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<g|alpha>+<g|beta>
		wfbra.maxorb = nfc + noa;
		for (n = 0; n <= 1; n++)
		{
			if (n == 0)
			{
				wfket.maxorb = nfc + noa;
				dimket = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
				mtket = Xaket;
				spinket = 1;
			}
			else
			{
				wfket.maxorb = nfc + nob;
				dimket = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
				mtket = Xbket;
				spinket = -1;
			}
			for (j = 0; j <= dimket - 1; j++)
			{
				num1 = nfc + noa;
				num2 = nfc + noa;
				num3 = 1.0;
				num4 = doubletoint(gsl_matrix_get(mtket, j, 0));
				num5 = doubletoint(gsl_matrix_get(mtket, j, 1));
				num6 = gsl_matrix_get(mtket, j, 2);
				calsome = 0.0;
				if (abs(num3*num6) >= negstd)
				{
					wfbra.cislater_0001(slatbra, num1, num2, 1);
					wfket.cislater_0001(slatket, num4, num5, spinket);
					calsome = tmpoverlap.slatoverlap19_0001(slatbra, slatket);
					calsome = num3 * num6 * calsome;
				}
				getsome += calsome;
				slatket.clear();
				slatbra.clear();
			}
		}
		nacsnum = getsome;
	}

	nacsnum /= sqrt(2.0);

	gsl_matrix_free(Xaket);
	gsl_matrix_free(Xbket);

	return nacsnum;
error:cout << "error CIoverlap20_0001\n";
}

/******************************************************************************
calculate the nonadiabatic coupling terms between excited states and ground state.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0002()
{
	ifstream in_data;
	ofstream out_data;

	double nacsnum;
	//	read CI coefficients
	gsl_matrix * Xabra = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbbra = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);

	gsl_matrix_set_zero(Xabra);
	gsl_matrix_set_zero(Xbbra);
	{
		int i, j;
		int dim1;
		double getsome;

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xabrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xabra, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbbrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbbra, i, j, getsome);
			}
		}
		in_data.close();
	}
	// do the CI overlaps
	{
		int i, m;
		int spinbra, dimbra;
		int num1, num2, num4, num5;
		double getsome, calsome, num3, num6;
		vector<int> slatbra;
		vector<int> slatket;
		gsl_matrix * mtbra;
		cislater wfbra;
		cislater wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<alpha|g>+<beta|g>
		for (m = 0; m <= 1; m++)
		{
			if (m == 0)
			{
				wfbra.maxorb = nfc + noa;
				dimbra = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
				mtbra = Xabra;
				spinbra = 1;
			}
			else
			{
				wfbra.maxorb = nfc + nob;
				dimbra = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
				mtbra = Xbbra;
				spinbra = -1;
			}
			wfket.maxorb = nfc + noa;
			for (i = 0; i <= dimbra - 1; i++)
			{
				num1 = doubletoint(gsl_matrix_get(mtbra, i, 0));
				num2 = doubletoint(gsl_matrix_get(mtbra, i, 1));
				num3 = gsl_matrix_get(mtbra, i, 2);
				num4 = nfc + noa;
				num5 = nfc + noa;
				num6 = 1.0;
				calsome = 0.0;
				if (abs(num3*num6) >= negstd)
				{
					wfbra.cislater_0001(slatbra, num1, num2, spinbra);
					wfket.cislater_0001(slatket, num4, num5, 1);
					calsome = tmpoverlap.slatoverlap19_0001(slatbra, slatket);
					calsome = num3 * num6 * calsome;
				}
				getsome += calsome;
				slatket.clear();
				slatbra.clear();
			}
		}
		nacsnum = getsome;
	}

	nacsnum /= sqrt(2.0);

	gsl_matrix_free(Xabra);
	gsl_matrix_free(Xbbra);

	return nacsnum;
error:cout << "error CIoverlap20_0002\n";
}

/******************************************************************************
calculate the nonadiabatic coupling terms between different excited states.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0003()
{
	ifstream in_data;
	ofstream out_data;

	double nacsnum;
	//	read CI coefficients
	gsl_matrix * Xabra = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbbra = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);
	gsl_matrix * Xaket = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbket = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);

	gsl_matrix_set_zero(Xabra);
	gsl_matrix_set_zero(Xbbra);
	gsl_matrix_set_zero(Xaket);
	gsl_matrix_set_zero(Xbket);
	{
		int i, j;
		int dim1;
		double getsome;

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xabrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xabra, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbbrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbbra, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xaketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xaket, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbket, i, j, getsome);
			}
		}
		in_data.close();
	}
	// do CI overlaps
	{
		int i, j, m, n, dimbra, dimket;
		int spinbra, spinket;
		int num1, num2, num4, num5;
		double getsome, calsome, num3, num6;
		vector<int> slatbra;
		vector<int> slatket;
		gsl_matrix * mtbra;
		gsl_matrix * mtket;
		cislater wfbra, wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<alpha|alpha>+<alpha|beta>+<beta|alpha>+<beta|beta>
		for (m = 0; m <= 1; m++)
		{
			if (m == 0)
			{
				wfbra.maxorb = nfc + noa;
				dimbra = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
				mtbra = Xabra;
				spinbra = 1;
			}
			else
			{
				wfbra.maxorb = nfc + nob;
				dimbra = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
				mtbra = Xbbra;
				spinbra = -1;
			}
			for (n = 0; n <= 1; n++)
			{
				if (n == 0)
				{
					wfket.maxorb = nfc + noa;
					dimket = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
					mtket = Xaket;
					spinket = 1;
				}
				else
				{
					wfket.maxorb = nfc + nob;
					dimket = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
					mtket = Xbket;
					spinket = -1;
				}
				for (i = 0; i <= dimbra - 1; i++)
				{
					for (j = 0; j <= dimket - 1; j++)
					{
						num1 = doubletoint(gsl_matrix_get(mtbra, i, 0));
						num2 = doubletoint(gsl_matrix_get(mtbra, i, 1));
						num3 = gsl_matrix_get(mtbra, i, 2);
						num4 = doubletoint(gsl_matrix_get(mtket, j, 0));
						num5 = doubletoint(gsl_matrix_get(mtket, j, 1));
						num6 = gsl_matrix_get(mtket, j, 2);
						calsome = 0.0;
						if (abs(num3*num6) >= negstd)
						{
							wfbra.cislater_0001(slatbra, num1, num2, spinbra);
							wfket.cislater_0001(slatket, num4, num5, spinket);
							calsome = tmpoverlap.slatoverlap19_0001(slatbra, slatket);
							calsome = num3 * num6 * calsome;
						}
						getsome += calsome;
						slatket.clear();
						slatbra.clear();
					}
				}
			}
		}
		nacsnum = getsome;
	}
	// psi = 1/sqrt(2) ( psi_alpha + psi_beta )
	nacsnum /= 2.0;

	gsl_matrix_free(Xabra);
	gsl_matrix_free(Xbbra);
	gsl_matrix_free(Xaket);
	gsl_matrix_free(Xbket);

	return nacsnum;
error:cout << "error CIoverlap20_0003\n";
}

/******************************************************************************
calculate the nonadiabatic coupling terms.
between the ground state and excited state.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0004()
{

	ifstream in_data;
	ofstream out_data;

	double nacsnum;
	//	read CI coefficients
	gsl_matrix * Xaket = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbket = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);

	gsl_matrix_set_zero(Xaket);
	gsl_matrix_set_zero(Xbket);
	{
		int i, j;
		int dim1;
		double getsome;

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xaketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xaket, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbket, i, j, getsome);
			}
		}
		in_data.close();
	}
	// do the CI overlaps
	{
		int j;
		int num1, num2, num4, num5;
		int dimket;
		double getsome, calsome, calsome1, calsome2, num3, num6;
		vector<int> slatbra1, slatbra2;
		vector<int> slatket1, slatket2;
		gsl_matrix * mtket;
		cislater wfbra;
		cislater wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<g|e>
		{
			wfbra.maxorb = nfc + noa;

			wfket.maxorb = nfc + noa;
			dimket = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
			mtket = Xaket;

			for (j = 0; j <= dimket - 1; j++)
			{
				num1 = nfc + noa;
				num2 = nfc + noa;
				num3 = 1.0;
				num4 = doubletoint(gsl_matrix_get(mtket, j, 0));
				num5 = doubletoint(gsl_matrix_get(mtket, j, 1));
				num6 = gsl_matrix_get(mtket, j, 2);
				calsome = 0.0;
				if (abs(num3*num6) >= negstd)
				{
					wfbra.cislater_0002(slatbra1, num1, num1);
					wfket.cislater_0002(slatket1, num4, num4);
					calsome1 = tmpoverlap.slatoverlap19_0001(slatbra1, slatket1);
					wfbra.cislater_0002(slatbra2, num1, num2);
					wfket.cislater_0002(slatket2, num4, num5);
					calsome2 = tmpoverlap.slatoverlap19_0001(slatbra2, slatket2);
					calsome = num3 * num6 * calsome1 * calsome2;
				}
				getsome += calsome;
				slatbra1.clear();
				slatket1.clear();
				slatbra2.clear();
				slatket2.clear();
			}
		}
		nacsnum = getsome;
	}

	nacsnum *= sqrt(2.0);

	gsl_matrix_free(Xaket);
	gsl_matrix_free(Xbket);

	return nacsnum;
error:cout << "error CIoverlap20_0004\n";
}

/******************************************************************************
calculate the nonadiabatic coupling terms between excited states and ground state.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0005()
{
	ifstream in_data;
	ofstream out_data;

	double nacsnum;
	//	read CI coefficients
	gsl_matrix * Xabra = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbbra = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);

	gsl_matrix_set_zero(Xabra);
	gsl_matrix_set_zero(Xbbra);
	{
		int i, j;
		int dim1;
		double getsome;

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xabrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xabra, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbbrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbbra, i, j, getsome);
			}
		}
		in_data.close();
	}
	// do the CI overlaps
	{
		int i;
		int dimbra;
		int num1, num2, num4, num5;
		double getsome, calsome1, calsome2, calsome, num3, num6;
		vector<int> slatbra1, slatbra2;
		vector<int> slatket1, slatket2;
		gsl_matrix * mtbra;
		cislater wfbra;
		cislater wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<e|g>
		{
			wfbra.maxorb = nfc + noa;
			dimbra = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
			mtbra = Xabra;

			wfket.maxorb = nfc + noa;
			for (i = 0; i <= dimbra - 1; i++)
			{
				num1 = doubletoint(gsl_matrix_get(mtbra, i, 0));
				num2 = doubletoint(gsl_matrix_get(mtbra, i, 1));
				num3 = gsl_matrix_get(mtbra, i, 2);
				num4 = nfc + noa;
				num5 = nfc + noa;
				num6 = 1.0;
				calsome = 0.0;
				if (abs(num3*num6) >= negstd)
				{
					wfbra.cislater_0002(slatbra1, num1, num1);
					wfket.cislater_0002(slatket1, num4, num4);
					calsome1 = tmpoverlap.slatoverlap19_0001(slatbra1, slatket1);
					wfbra.cislater_0002(slatbra2, num1, num2);
					wfket.cislater_0002(slatket2, num4, num5);
					calsome2 = tmpoverlap.slatoverlap19_0001(slatbra2, slatket2);
					calsome = num3 * num6 * calsome1 * calsome2;
				}
				getsome += calsome;
				slatket1.clear();
				slatket2.clear();
				slatbra1.clear();
				slatbra2.clear();
			}
		}
		nacsnum = getsome;
	}

	nacsnum *= sqrt(2.0);

	gsl_matrix_free(Xabra);
	gsl_matrix_free(Xbbra);

	return nacsnum;
error:cout << "error CIoverlap20_0005\n";
}

/******************************************************************************
calculate the nonadiabatic coupling terms between different excited states.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0006()
{
	ifstream in_data;
	ofstream out_data;

	double nacsnum;
	//	read CI coefficients
	gsl_matrix * Xabra = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbbra = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);
	gsl_matrix * Xaket = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbket = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);

	gsl_matrix_set_zero(Xabra);
	gsl_matrix_set_zero(Xbbra);
	gsl_matrix_set_zero(Xaket);
	gsl_matrix_set_zero(Xbket);
	{
		int i, j;
		int dim1;
		double getsome;

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xabrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xabra, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbbrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbbra, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xaketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xaket, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbket, i, j, getsome);
			}
		}
		in_data.close();
	}
	// do CI overlaps
	{
		int i, j, dimbra, dimket;
		int num1, num2, num4, num5;
		double getsome, calsome, calsome1, calsome2, num3, num6, calsome3, calsome4;
		vector<int> slatbra1, slatbra2, slatbra3, slatbra4;
		vector<int> slatket1, slatket2, slatket3, slatket4;
		gsl_matrix * mtbra;
		gsl_matrix * mtket;
		cislater wfbra, wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<e|e>
		{
			wfbra.maxorb = nfc + noa;
			dimbra = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
			mtbra = Xabra;

			wfket.maxorb = nfc + noa;
			dimket = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
			mtket = Xaket;

			for (i = 0; i <= dimbra - 1; i++)
			{
				for (j = 0; j <= dimket - 1; j++)
				{
					num1 = doubletoint(gsl_matrix_get(mtbra, i, 0));
					num2 = doubletoint(gsl_matrix_get(mtbra, i, 1));
					num3 = gsl_matrix_get(mtbra, i, 2);
					num4 = doubletoint(gsl_matrix_get(mtket, j, 0));
					num5 = doubletoint(gsl_matrix_get(mtket, j, 1));
					num6 = gsl_matrix_get(mtket, j, 2);
					calsome = 0.0;
					if (abs(num3*num6) >= negstd)
					{
						wfbra.cislater_0002(slatbra1, num1, num1);
						wfket.cislater_0002(slatket1, num4, num5);
						calsome1 = tmpoverlap.slatoverlap19_0001(slatbra1, slatket1);

						wfbra.cislater_0002(slatbra2, num1, num2);
						wfket.cislater_0002(slatket2, num4, num4);
						calsome2 = tmpoverlap.slatoverlap19_0001(slatbra2, slatket2);

						wfbra.cislater_0002(slatbra3, num1, num1);
						wfket.cislater_0002(slatket3, num4, num4);
						calsome3 = tmpoverlap.slatoverlap19_0001(slatbra3, slatket3);

						wfbra.cislater_0002(slatbra4, num1, num2);
						wfket.cislater_0002(slatket4, num4, num5);
						calsome4 = tmpoverlap.slatoverlap19_0001(slatbra4, slatket4);

						calsome = num3*num6*(calsome1*calsome2 + calsome3*calsome4);
					}
					getsome += calsome;
					slatket1.clear();
					slatket2.clear();
					slatbra1.clear();
					slatbra2.clear();
					slatket3.clear();
					slatket4.clear();
					slatbra3.clear();
					slatbra4.clear();
				}
			}
		}
		nacsnum = getsome;
	}

	gsl_matrix_free(Xabra);
	gsl_matrix_free(Xbbra);
	gsl_matrix_free(Xaket);
	gsl_matrix_free(Xbket);

	return nacsnum;
error:cout << "error CIoverlap20_0006\n";
}

/******************************************************************************
calculate the nonadiabatic coupling terms.
between the ground state and excited state.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0007()
{

	ifstream in_data;
	ofstream out_data;

	double nacsnum;
	//	read CI coefficients
	gsl_matrix * Xaket = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix_set_zero(Xaket);
	{
		int i, j;
		int dim1;
		double getsome;

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xaketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xaket, i, j, getsome);
			}
		}
		in_data.close();
	}
	// do the CI overlaps
	{
		int j, n;
		int num1, num2, num4, num5;
		int dimket, spinket;
		double getsome, calsome, num3, num6;
		vector<int> slatbra;
		vector<int> slatket;
		gsl_matrix * mtket;
		cislater wfbra;
		cislater wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<g|alpha>
		wfbra.maxorb = nfc + noa;
		wfket.maxorb = nfc + noa;
		dimket = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		mtket = Xaket;
		spinket = 1;
		for (j = 0; j <= dimket - 1; j++)
		{
			num1 = nfc + noa;
			num2 = nfc + noa;
			num3 = 1.0;
			num4 = doubletoint(gsl_matrix_get(mtket, j, 0));
			num5 = doubletoint(gsl_matrix_get(mtket, j, 1));
			num6 = gsl_matrix_get(mtket, j, 2);
			calsome = 0.0;
			if (abs(num3*num6) >= negstd)
			{
				wfbra.cislater_0001(slatbra, num1, num2, 1);
				wfket.cislater_0001(slatket, num4, num5, spinket);
				calsome = tmpoverlap.slatoverlap19_0001(slatbra, slatket);
				calsome = num3 * num6 * calsome;
			}
			getsome += calsome;
			slatket.clear();
			slatbra.clear();
		}
		nacsnum = getsome;
	}

	nacsnum *= sqrt(2.0);

	gsl_matrix_free(Xaket);

	return nacsnum;
error:cout << "error CIoverlap20_0007\n";
}

/******************************************************************************
calculate the nonadiabatic coupling terms between excited states and ground state.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0008()
{
	ifstream in_data;
	ofstream out_data;

	double nacsnum;
	//	read CI coefficients
	gsl_matrix * Xabra = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix_set_zero(Xabra);
	{
		int i, j;
		int dim1;
		double getsome;

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xabrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xabra, i, j, getsome);
			}
		}
		in_data.close();
	}
	// do the CI overlaps
	{
		int i, m;
		int spinbra, dimbra;
		int num1, num2, num4, num5;
		double getsome, calsome, num3, num6;
		vector<int> slatbra;
		vector<int> slatket;
		gsl_matrix * mtbra;
		cislater wfbra;
		cislater wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<alpha|g>
		wfbra.maxorb = nfc + noa;
		dimbra = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		mtbra = Xabra;
		spinbra = 1;
		wfket.maxorb = nfc + noa;
		for (i = 0; i <= dimbra - 1; i++)
		{
			num1 = doubletoint(gsl_matrix_get(mtbra, i, 0));
			num2 = doubletoint(gsl_matrix_get(mtbra, i, 1));
			num3 = gsl_matrix_get(mtbra, i, 2);
			num4 = nfc + noa;
			num5 = nfc + noa;
			num6 = 1.0;
			calsome = 0.0;
			if (abs(num3*num6) >= negstd)
			{
				wfbra.cislater_0001(slatbra, num1, num2, spinbra);
				wfket.cislater_0001(slatket, num4, num5, 1);
				calsome = tmpoverlap.slatoverlap19_0001(slatbra, slatket);
				calsome = num3 * num6 * calsome;
			}
			getsome += calsome;
			slatket.clear();
			slatbra.clear();
		}
		nacsnum = getsome;
	}

	nacsnum *= sqrt(2.0);

	gsl_matrix_free(Xabra);

	return nacsnum;
error:cout << "error CIoverlap20_0008\n";
}

/******************************************************************************
calculate the nonadiabatic coupling terms between different excited states.
by Tian
******************************************************************************/
double CIoverlap20::CIoverlap20_0009()
{
	ifstream in_data;
	ofstream out_data;

	double nacsnum;
	//	read CI coefficients
	gsl_matrix * Xabra = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbbra = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);
	gsl_matrix * Xaket = gsl_matrix_alloc((nfc + noa - orbmin + 1)*(orbmax - nfc - noa), 3);
	gsl_matrix * Xbket = gsl_matrix_alloc((nfc + nob - orbmin + 1)*(orbmax - nfc - nob), 3);

	gsl_matrix_set_zero(Xabra);
	gsl_matrix_set_zero(Xbbra);
	gsl_matrix_set_zero(Xaket);
	gsl_matrix_set_zero(Xbket);
	{
		int i, j;
		int dim1;
		double getsome;

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xabrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xabra, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbbrapathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbbra, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		in_data.open(Xaketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xaket, i, j, getsome);
			}
		}
		in_data.close();

		dim1 = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
		in_data.open(Xbketpathfile.c_str());
		if (!in_data.is_open())
		{
			goto error;
		}
		for (i = 0; i <= dim1 - 1; i++)
		{
			for (j = 0; j <= 2; j++)
			{
				in_data >> getsome;
				gsl_matrix_set(Xbket, i, j, getsome);
			}
		}
		in_data.close();

	}
	// do CI overlaps
	{
		int i, j, n, dimbra, dimket;
		int spinbra, spinket;
		int num1, num2, num4, num5;
		double getsome, calsome, num3, num6;
		vector<int> slatbra;
		vector<int> slatket;
		gsl_matrix * mtbra;
		gsl_matrix * mtket;
		cislater wfbra, wfket;
		slatoverlap19 tmpoverlap;

		wfbra.minorb = 1;
		wfket.minorb = 1;

		tmpoverlap.nbasis = nbasis;
		tmpoverlap.mtSS = mtSS;

		getsome = 0.0;
		// <CSF|CSF>=<alpha|alpha>+<alpha|beta>
		wfbra.maxorb = nfc + noa;
		dimbra = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
		mtbra = Xabra;
		spinbra = 1;
		for (n = 0; n <= 1; n++)
		{
			if (n == 0)
			{
				wfket.maxorb = nfc + noa;
				dimket = (nfc + noa - orbmin + 1)*(orbmax - nfc - noa);
				mtket = Xaket;
				spinket = 1;
			}
			else
			{
				wfket.maxorb = nfc + nob;
				dimket = (nfc + nob - orbmin + 1)*(orbmax - nfc - nob);
				mtket = Xbket;
				spinket = -1;
			}
			for (i = 0; i <= dimbra - 1; i++)
			{
				for (j = 0; j <= dimket - 1; j++)
				{
					num1 = doubletoint(gsl_matrix_get(mtbra, i, 0));
					num2 = doubletoint(gsl_matrix_get(mtbra, i, 1));
					num3 = gsl_matrix_get(mtbra, i, 2);
					num4 = doubletoint(gsl_matrix_get(mtket, j, 0));
					num5 = doubletoint(gsl_matrix_get(mtket, j, 1));
					num6 = gsl_matrix_get(mtket, j, 2);
					calsome = 0.0;
					if (abs(num3*num6) >= negstd)
					{
						wfbra.cislater_0001(slatbra, num1, num2, spinbra);
						wfket.cislater_0001(slatket, num4, num5, spinket);
						calsome = tmpoverlap.slatoverlap19_0001(slatbra, slatket);
						calsome = num3 * num6 * calsome;
					}
					getsome += calsome;
					slatket.clear();
					slatbra.clear();
				}
			}
		}
		nacsnum = getsome;
	}

	gsl_matrix_free(Xabra);
	gsl_matrix_free(Xbbra);
	gsl_matrix_free(Xaket);
	gsl_matrix_free(Xbket);

	return nacsnum;
error:cout << "error CIoverlap20_0009\n";
}
#endif
