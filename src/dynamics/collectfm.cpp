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
#include "collectfm.h"

using namespace std;
/******************************************************************************
setup
by Tian
******************************************************************************/
void collectfm::collfm_set()
{
	return;
}
/******************************************************************************
Check if a molecule is linear.
by Tian
09/24/2014
dx1   dy1   dz1
--- = --- = --- = constant
dx2   dy2   dz2
******************************************************************************/
double collectfm::collfm_0001(gsl_matrix * rr)
{
	int linear;

	linear = 0;
	if (natoms < 2)
	{
		cout << "Not enough atom\n";
		goto error;
	}
	if (natoms == 2)
	{
		linear = 1;
	}
	if (natoms > 2)
	{
		int i;
		double eps = 0.000001;
		double x1, y1, z1;
		double x2, y2, z2;
		double dx1, dy1, dz1;
		double dx2, dy2, dz2;
		double dc1, dc2, dc3;
		double dc;

		x1 = gsl_matrix_get(rr, 0, 0);
		y1 = gsl_matrix_get(rr, 0, 1);
		z1 = gsl_matrix_get(rr, 0, 2);
		x2 = gsl_matrix_get(rr, 1, 0);
		y2 = gsl_matrix_get(rr, 1, 1);
		z2 = gsl_matrix_get(rr, 1, 2);
		dx1 = x1 - x2;
		dy1 = y1 - y2;
		dz1 = z1 - z2;
		for (i = 2; i <= natoms - 1; i++)
		{
			x2 = gsl_matrix_get(rr, i, 0);
			y2 = gsl_matrix_get(rr, i, 1);
			z2 = gsl_matrix_get(rr, i, 2);
			dx2 = x1 - x2;
			dy2 = y1 - y2;
			dz2 = z1 - z2;
			dc1 = dy1 * dx2 - dy2 * dx1;
			dc2 = dz1 * dy2 - dz2 * dy1;
			dc3 = dx1 * dz2 - dx2 * dz1;
			dc = dc1 * dc1 + dc2 * dc2 + dc3 * dc3;
			if (dc >= eps)
			{
				linear = 0;
				break;
			}
			else
			{
				linear = 1; // linear molecule.
			}
		}
	}

	return linear;
error:cout << "error collfm_0001 \n";
}
/******************************************************************************
move molecule to center of mass.
by Tian
******************************************************************************/
void collectfm::collfm_0002(gsl_matrix * rr, vector<double> & rrcm)
{
	int i, j;
	double num1;

	for (i = 0; i <= natoms - 1; i++)
	{
		for (j = 0; j <= 2; j++)
		{
			num1 = gsl_matrix_get(rr, i, j);
			num1 = num1 - rrcm.at(j);
			gsl_matrix_set(rr, i, j, num1);
		}

	}

	return;
}
/******************************************************************************
get rid of center of mass momentum.
by Tian
******************************************************************************/
void collectfm::collfm_0003(gsl_matrix * vv, vector<double> & vvcm)
{
	int i, j;
	double num1;

	for (i = 0; i <= natoms - 1; i++)
	{
		for (j = 0; j <= 2; j++)
		{
			num1 = gsl_matrix_get(vv, i, j);
			num1 = num1 - vvcm.at(j);
			gsl_matrix_set(vv, i, j, num1);
		}
	}

	return;

}
/******************************************************************************
get rid of center of mass angular momentum.
by Tian
******************************************************************************/
void collectfm::collfm_0004(gsl_matrix * vv, gsl_matrix * vvrot)
{
	int i, j;
	double num1, num2;

	for (i = 0; i <= natoms - 1; i++)
	{
		for (j = 0; j <= 2; j++)
		{
			num1 = gsl_matrix_get(vv, i, j);
			num2 = gsl_matrix_get(vvrot, i, j);
			num1 = num1 - num2;
			gsl_matrix_set(vv, i, j, num1);
		}
	}

	return;

}
/******************************************************************************
rescale the velocity.
by Tian
******************************************************************************/
void collectfm::collfm_0005(gsl_matrix * vv, vector<double> &mass, double enen)
{
	int i, j;
	double num1, num2, num3;
	// calculate the energy.
	num1 = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		num2 = 0.0;
		for (j = 0; j <= 2; j++)
		{
			num3 = gsl_matrix_get(vv, i, j);
			num2 = num2 + num3*num3;
		}
		num1 = num1 + mass.at(i)*num2;
	}
	num1 = 0.5*num1;
	// rescale the velocity.
	for (i = 0; i <= natoms - 1; i++)
	{
		for (j = 0; j <= 2; j++)
		{
			num3 = gsl_matrix_get(vv, i, j);
			num3 = sqrt(enen / num1)*num3;
			gsl_matrix_set(vv, i, j, num3);
		}
	}

	return;
}
/******************************************************************************
calculate the total energy
by Tian
******************************************************************************/
double collectfm::collfm_0006(gsl_matrix * vv, vector<double> &mass)
{
	int i, j;
	double num1, num2, num3;
	double enen;

	num1 = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		num2 = 0.0;
		for (j = 0; j <= 2; j++)
		{
			num3 = gsl_matrix_get(vv, i, j);
			num2 = num2 + num3 * num3;
		}
		num1 = num1 + mass.at(i) * num2;
	}
	enen = num1 / 2.0;

	return enen;
}
/******************************************************************************
calculate the enegy of center of mass translational motions.
by Tian
******************************************************************************/
double collectfm::collfm_0007(vector<double> &vvcm, vector<double> &mass)
{
	int i;
	double enen;
	double mtotal;

	// calculate the total mass
	mtotal = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		mtotal = mtotal + mass.at(i);
	}
	// calculate the energy.
	enen = 0.0;
	for (i = 0; i <= 2; i++)
	{
		enen = enen + mtotal * vvcm.at(i) * vvcm.at(i) / 2.0;
	}

	return enen;
}
/******************************************************************************
calculate the enegy of center of mass rotational motions.
by Tian
******************************************************************************/
double collectfm::collfm_0008(gsl_matrix *vvrot, vector<double> &mass)
{
	int i, j;
	double num1;
	double enen;

	enen = 0.0;
	for (i = 0; i <= natoms - 1; i++)
	{
		for (j = 0; j <= 2; j++)
		{
			num1 = gsl_matrix_get(vvrot, i, j);
			enen = enen + mass.at(i) * num1 * num1 / 2.0;
		}
	}

	return enen;
}

#endif
