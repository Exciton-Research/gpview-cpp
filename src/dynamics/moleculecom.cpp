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
#include "moleculecom.h"

using namespace std;
/******************************************************************************
setup
by Tian
******************************************************************************/
void moleculecom::mocom_set()
{
	return;
}
/******************************************************************************
Calculate the linear velocity of rotation.
Note: it is different from the anglar velocity.
by Tian
******************************************************************************/
void moleculecom::mocom_0001(gsl_matrix * vv, gsl_matrix * rr, gsl_matrix * vvrot)
{
	int i, j;
	double mtotal, num1, num2, num3, numx, numy, numz, numxy, numyz, numxz;
	double tensordet, numlx, numly, numlz;
	gsl_matrix * itensor = gsl_matrix_alloc(3, 3);
	gsl_matrix * invitensor = gsl_matrix_alloc(3, 3);
	gsl_matrix * checkmt = gsl_matrix_alloc(3, 3);
	vector<double> mmvv, tmprr, ll, ww, angmom, rotv;
	// calculate the total mass
	mtotal = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		mtotal = mtotal + mass.at(i);
	}
	// calculate the moment of inertia tensor.
	gsl_matrix_set_zero(itensor);
	gsl_matrix_set_zero(invitensor);
	gsl_matrix_set_zero(checkmt);
	num1 = 0.0;
	num2 = 0.0;
	num3 = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		numx = gsl_matrix_get(rr, i, 0);
		numy = gsl_matrix_get(rr, i, 1);
		numz = gsl_matrix_get(rr, i, 2);
		num1 = num1 + mass.at(i) * (numy*numy + numz*numz);
		num2 = num2 + mass.at(i) * (numx*numx + numz*numz);
		num3 = num3 + mass.at(i) * (numx*numx + numy*numy);
	}
	gsl_matrix_set(itensor, 0, 0, num1);
	gsl_matrix_set(itensor, 1, 1, num2);
	gsl_matrix_set(itensor, 2, 2, num3);

	numxy = 0.0;
	numyz = 0.0;
	numxz = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		numx = gsl_matrix_get(rr, i, 0);
		numy = gsl_matrix_get(rr, i, 1);
		numz = gsl_matrix_get(rr, i, 2);
		numxy = numxy - mass.at(i) * numx * numy;
		numyz = numyz - mass.at(i) * numy * numz;
		numxz = numxz - mass.at(i) * numx * numz;
	}
	gsl_matrix_set(itensor, 0, 1, numxy);
	gsl_matrix_set(itensor, 0, 2, numxz);
	gsl_matrix_set(itensor, 1, 2, numyz);
	gsl_matrix_set(itensor, 1, 0, numxy);
	gsl_matrix_set(itensor, 2, 0, numxz);
	gsl_matrix_set(itensor, 2, 1, numyz);
	// test the itensor
	/*
	for( i = 0; i <= 2; i++ )
	{
	for( j = 0; j <= 2; j++ )
	{
	cout << showpoint << fixed;
	cout << setprecision(8);
	cout << setw(20) << gsl_matrix_get( itensor, i, j );
	}
	cout << "\n";
	}
	*/
	// calculate the determinant of the tensor.
	// examine whether we get the right inverse.
	tensordet = getmtdet(itensor);
	cout << "The determinant of the matrix for moment of inertia tensor: " << tensordet << "\n";
	inversemt(itensor, invitensor);
	gsl_blas_dgemm(CblasNoTrans, CblasNoTrans, 1.0, itensor, invitensor, 0.0, checkmt);
	/*
	cout << "The off diagonal elements in the following matrix should be close to 0.\n";
	cout << fixed << showpoint;
	cout << setprecision(8);
	cout << scientific;
	for( i = 0; i <= 2; i++ )
	{
	for( j = 0; j <= 2; j++ )
	{
	cout << setw(20) << gsl_matrix_get( checkmt, i, j );
	}
	cout << "\n";
	}
	*/
	num1 = 0.0;
	for (i = 0; i <= 2; i++)
	{
		for (j = 0; j <= 2; j++)
		{
			if (i == j)
			{
				num2 = gsl_matrix_get(checkmt, i, j) - 1.0;
			}
			else
			{
				num2 = gsl_matrix_get(checkmt, i, j);
			}
			num1 += num2;
		}
	}
	cout << "The A*A^-1 - I = " << num1 << "\n";
	if (num1 >= 0.000001)
	{
		cout << "error mocom_0001\n";
	}
	// calculate the angular momentum.
	tmprr.clear();
	mmvv.clear();
	ll.clear();
	angmom.clear();
	numlx = 0.0;
	numly = 0.0;
	numlz = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		for (j = 0; j <= 2; j++)
		{
			num1 = gsl_matrix_get(vv, i, j);
			num2 = mass.at(i) * num1;
			mmvv.push_back(num2);
			num3 = gsl_matrix_get(rr, i, j);
			tmprr.push_back(num3);
		}
		crossprod(tmprr, mmvv, ll);
		numlx = numlx + ll.at(0);
		numly = numly + ll.at(1);
		numlz = numlz + ll.at(2);

		tmprr.clear();
		mmvv.clear();
		ll.clear();
	}
	angmom.push_back(numlx);
	angmom.push_back(numly);
	angmom.push_back(numlz);
	// calculate the angular velocity.
	// omega = I^-1 L
	ww.clear();
	linmapping(invitensor, angmom, ww, 3);
	angmom.clear();
	// calculate the linear velocity and energy.
	gsl_matrix_set_zero(vvrot);
	rotv.clear();
	tmprr.clear();
	for (i = 0; i <= natoms - 1; i++)
	{
		for (j = 0; j <= 2; j++)
		{
			num1 = gsl_matrix_get(rr, i, j);
			tmprr.push_back(num1);
		}
		crossprod(ww, tmprr, rotv);
		for (j = 0; j <= 2; j++)
		{
			gsl_matrix_set(vvrot, i, j, rotv.at(j));
		}
		tmprr.clear();
		rotv.clear();
	}

	mmvv.clear();
	tmprr.clear();
	ll.clear();
	ww.clear();
	angmom.clear();
	rotv.clear();
	gsl_matrix_free(checkmt);
	gsl_matrix_free(itensor);
	gsl_matrix_free(invitensor);

	return;
}
/******************************************************************************
Calculate the center of mass momentum.
by Tian
******************************************************************************/
void moleculecom::mocom_0002(gsl_matrix * vv, vector<double> &vvcm)
{
	int i, j;
	double mtotal, num1, num2;
	// calculate the total mass
	mtotal = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		mtotal = mtotal + mass.at(i);
	}
	// calculate the velocity center of mass.
	vvcm.clear();
	for (i = 0; i <= 2; i++)
	{
		num1 = 0.0;
		for (j = 0; j <= natoms - 1; j++)
		{
			num2 = gsl_matrix_get(vv, j, i);
			num1 = num1 + mass.at(j) * num2;
		}
		num1 = num1 / mtotal;
		vvcm.push_back(num1);
	}

	return;
}
/******************************************************************************
Calculate the center of mass position.
by Tian
******************************************************************************/
void moleculecom::mocom_0003(gsl_matrix * rr, vector<double> &rrcm)
{
	int i, j;
	double mtotal, num1, num2;
	// calculate the total mass
	mtotal = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		mtotal = mtotal + mass.at(i);
	}
	// rrcm center of mass
	rrcm.clear();
	for (i = 0; i <= 2; i++)
	{
		num1 = 0.0;
		for (j = 0; j <= natoms - 1; j++)
		{
			num2 = gsl_matrix_get(rr, j, i);
			num1 = num1 + mass.at(j) * num2;
		}
		num1 = num1 / mtotal;
		rrcm.push_back(num1);
	}

	return;
}

#endif
