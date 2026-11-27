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
#include "gpvodeiv2.h"

using namespace std;
/******************************************************************************
setup
by Tian
******************************************************************************/
void gpvodeiv2::setup()
{
	//define the type of routine for making steps:
	switch (stepcho)
	{
	case 0:
	{
		Tstep = gsl_odeiv2_step_rk2;
		break;
	}
	case 1:
	{
		Tstep = gsl_odeiv2_step_rk4;
		break;
	}
	case 2:
	{
		Tstep = gsl_odeiv2_step_rkf45;
		break;
	}
	case 3:
	{
		Tstep = gsl_odeiv2_step_rkck;
		break;
	}
	case 4:
	{
		Tstep = gsl_odeiv2_step_rk8pd;
		break;
	}
	case 5:
	{
		Tstep = gsl_odeiv2_step_rk1imp;
		break;
	}
	case 6:
	{
		Tstep = gsl_odeiv2_step_rk2imp;
		break;
	}
	default:
	{
		Tstep = gsl_odeiv2_step_rkf45;
		break;
	}
	}
}
/******************************************************************************
solving ODE.
Method: The C_j=a_j+b_j*i
call:
gpv_ode_rhs_1
gpv_ode_jacobian_1
by Tian
******************************************************************************/
void gpvodeiv2::SolveODE01(vector<double>& ini_y)
{
	double t, t_next;
	double y[odedim];
	// the initial condition.
	for (int i = 0; i <= odedim - 1; i++)
	{
		y[i] = ini_y.at(i);
	}
	// ODE system.
	gsl_odeiv2_system mysystem;

	mysystem.function = gpv_ode_rhs_1;
	mysystem.jacobian = gpv_ode_jacobian_1;
	mysystem.dimension = odedim;
	mysystem.params = odeparams; // parameters to pass to rhs and jacobian.
	// setup solver.
	gsl_odeiv2_step* odestep = gsl_odeiv2_step_alloc(Tstep, odedim);
	gsl_odeiv2_control* odecontrol = gsl_odeiv2_control_y_new(eps_abs, eps_rel);
	gsl_odeiv2_evolve* odeevolve = gsl_odeiv2_evolve_alloc(odedim);
	// initialize t;
	// step from t_min to t_max;
	t = t_min;
	t_next = t_max;
	// evolve from t to t_next.
	while (t < t_next)
	{
		gsl_odeiv2_evolve_apply(odeevolve, odecontrol, odestep, &mysystem, &t, t_next, &hh, y);
	}
	// return the final y.
	ini_y.clear();
	{
		int i;
		for (i = 0; i <= odedim - 1; i++)
		{
			ini_y.push_back(y[i]);
		}
	}
	// all done. free all gsl_odeiv2 stuffs.
	gsl_odeiv2_evolve_free(odeevolve);
	gsl_odeiv2_control_free(odecontrol);
	gsl_odeiv2_step_free(odestep);
}
/******************************************************************************
solving ODE. method 1.
gpv_ode_rhs
gpv_ode_jacobian
by Tian
******************************************************************************/
void gpvodeiv2::gpvodeiv2_0001(vector<double> &ini_y, vector<double> &rr, vector<double> &phiphi)
{
	double t, t_next;
	double y[odedim];
	// the initial condition.
	{
		int i;

		for (i = 0; i <= odedim - 1; i++)
		{
			y[i] = ini_y.at(i);
		}
	}

	rr.clear();
	phiphi.clear();
	// ODE system.
	gsl_odeiv2_system mysystem;

	mysystem.function = gpv_ode_rhs;
	mysystem.jacobian = gpv_ode_jacobian;
	mysystem.dimension = odedim;
	mysystem.params = odeparams; // parameters to pass to rhs and jacobian.
	ofstream out_data;
	out_data.open("para.txt");
	out_data << showpoint << fixed;
	out_data << setprecision(8);
	for (int i = 0; i <= odedim / 2 - 1; i++)
	{
		for (int j = 0; j <= odedim / 2 - 1; j++)
		{
			out_data << setw(20) << gsl_matrix_get(odeparams, i, j);
		}
		out_data << endl;
	}
	out_data.close();
	// setup solver.
	gsl_odeiv2_step * odestep = gsl_odeiv2_step_alloc(Tstep, odedim);
	gsl_odeiv2_control * odecontrol = gsl_odeiv2_control_y_new(eps_abs, eps_rel);
	gsl_odeiv2_evolve * odeevolve = gsl_odeiv2_evolve_alloc(odedim);
	// initialize t;
	t = t_min;
	// step from t_min to t_max;
	for (t_next = t_min + delta_t; t_next <= t_max; t_next += delta_t)
	{
		// evolve from t to t_next.
		while (t < t_next)
		{
			gsl_odeiv2_evolve_apply(odeevolve, odecontrol, odestep, &mysystem, &t, t_next, &hh, y);
		}
		for (int i = 0; i <= odedim / 2 - 1; i++)
		{
			rr.push_back(y[i]);
		}
		for (int i = odedim / 2; i <= odedim - 1; i++)
		{
			phiphi.push_back(y[i]);
		}
	}
	// return the final y.
	ini_y.clear();
	{
		int i;
		for (i = 0; i <= odedim - 1; i++)
		{
			ini_y.push_back(y[i]);
		}
	}
	// all done. free all gsl_odeiv2 stuffs.
	gsl_odeiv2_evolve_free(odeevolve);
	gsl_odeiv2_control_free(odecontrol);
	gsl_odeiv2_step_free(odestep);

	return;
}
/******************************************************************************
solving ODE. method 2
call:
gpv_ode_rhs_1
gpv_ode_jacobian_1
by Tian
******************************************************************************/
void gpvodeiv2::gpvodeiv2_0002(vector<double>& ini_y, vector<double>& xrl, vector<double>& ximg)
{
	double t, t_next;
	double y[odedim];
	// the initial condition.
	{
		int i;

		for (i = 0; i <= odedim - 1; i++)
		{
			y[i] = ini_y.at(i);
		}
	}
	xrl.clear();
	ximg.clear();
	// ODE system.
	gsl_odeiv2_system mysystem;

	mysystem.function = gpv_ode_rhs_1;
	mysystem.jacobian = gpv_ode_jacobian_1;
	mysystem.dimension = odedim;
	mysystem.params = odeparams; // parameters to pass to rhs and jacobian.
	// setup solver.
	gsl_odeiv2_step* odestep = gsl_odeiv2_step_alloc(Tstep, odedim);
	gsl_odeiv2_control* odecontrol = gsl_odeiv2_control_y_new(eps_abs, eps_rel);
	gsl_odeiv2_evolve* odeevolve = gsl_odeiv2_evolve_alloc(odedim);
	// initialize t;
	t = t_min;
	// step from t_min to t_max;
	for (t_next = t_min + delta_t; t_next <= t_max; t_next += delta_t)
	{
		// evolve from t to t_next.
		while (t < t_next)
		{
			gsl_odeiv2_evolve_apply(odeevolve, odecontrol, odestep, &mysystem, &t, t_next, &hh, y);
		}
		for (int i = 0; i <= odedim / 2 - 1; i++)
		{
			xrl.push_back(y[i]);
		}
		for (int i = odedim / 2; i <= odedim - 1; i++)
		{
			ximg.push_back(y[i]);
		}
	}
	// return the final y.
	ini_y.clear();
	{
		int i;
		for (i = 0; i <= odedim - 1; i++)
		{
			ini_y.push_back(y[i]);
		}
	}
	// all done. free all gsl_odeiv2 stuffs.
	gsl_odeiv2_evolve_free(odeevolve);
	gsl_odeiv2_control_free(odecontrol);
	gsl_odeiv2_step_free(odestep);

	return;
}
/******************************************************************************
solving ODE. method 3.
gpv_ode_rhs
gpv_ode_jacobian
by Tian
******************************************************************************/
void gpvodeiv2::gpvodeiv2_0003(vector<double> &ini_y, vector<double> &rr, vector<double> &phiphi)
{
	double t, t_next;
	double y[odedim];
	// the initial condition.
	{
		int i;

		for (i = 0; i <= odedim - 1; i++)
		{
			y[i] = ini_y.at(i);
		}
	}

	rr.clear();
	phiphi.clear();
	// ODE system.
	gsl_odeiv2_system mysystem;

	mysystem.function = gpv_ode_rhs;
	mysystem.jacobian = gpv_ode_jacobian;
	mysystem.dimension = odedim;
	mysystem.params = odeparams; // parameters to pass to rhs and jacobian.
	// setup solver.
	gsl_odeiv2_step * odestep = gsl_odeiv2_step_alloc(Tstep, odedim);
	gsl_odeiv2_control * odecontrol = gsl_odeiv2_control_y_new(eps_abs, eps_rel);
	gsl_odeiv2_evolve * odeevolve = gsl_odeiv2_evolve_alloc(odedim);
	// initialize t;
	t = t_min;
	// step from t_min to t_max;
	// evolve from t to t_next.
	while (t < t_max)
	{
		gsl_odeiv2_evolve_apply(odeevolve, odecontrol, odestep, &mysystem, &t, t_max, &hh, y);
		for (int i = 0; i <= odedim / 2 - 1; i++)
		{
			rr.push_back(y[i]);
		}
		for (int i = odedim / 2; i <= odedim - 1; i++)
		{
			phiphi.push_back(y[i]);
		}
	}
	// return the final y.
	ini_y.clear();
	{
		int i;
		for (i = 0; i <= odedim - 1; i++)
		{
			ini_y.push_back(y[i]);
		}
	}
	// all done. free all gsl_odeiv2 stuffs.
	gsl_odeiv2_evolve_free(odeevolve);
	gsl_odeiv2_control_free(odecontrol);
	gsl_odeiv2_step_free(odestep);

	return;
}
/******************************************************************************
solving ODE. method 4
gpv_ode_rhs
gpv_ode_jacobian
by Tian
******************************************************************************/
void gpvodeiv2::gpvodeiv2_0004(vector<double> &ini_y, vector<double> &rr, vector<double> &phiphi)
{
	double t, t_next;
	double y[odedim];
	// the initial condition.
	{
		int i;

		for (i = 0; i <= odedim - 1; i++)
		{
			y[i] = ini_y.at(i);
		}
	}

	rr.clear();
	phiphi.clear();
	// ODE system.
	gsl_odeiv2_system mysystem;

	mysystem.function = gpv_ode_rhs;
	mysystem.jacobian = gpv_ode_jacobian;
	mysystem.dimension = odedim;
	mysystem.params = odeparams; // parameters to pass to rhs and jacobian.
	// setup solver.
	gsl_odeiv2_driver *d = gsl_odeiv2_driver_alloc_y_new(&mysystem, Tstep, delta_t, eps_abs, eps_rel);
	// initialize t;
	t = t_min;
	// step from t_min to t_max;
	// evolve from t to t_next.
	int nsteps = doubletoint(t_max / delta_t);
	for (int mm = 1; mm <= nsteps; mm++)
	{
		gsl_odeiv2_driver_apply_fixed_step(d, &t, delta_t, 1, y);
		for (int i = 0; i <= odedim / 2 - 1; i++)
		{
			rr.push_back(y[i]);
		}
		for (int i = odedim / 2; i <= odedim - 1; i++)
		{
			phiphi.push_back(y[i]);
		}
	}
	// return the final y.
	ini_y.clear();
	{
		int i;
		for (i = 0; i <= odedim - 1; i++)
		{
			ini_y.push_back(y[i]);
		}
	}
	// all done. free all gsl_odeiv2 stuffs.
	gsl_odeiv2_driver_free(d);

	return;
}
/******************************************************************************
The function which the equations.
It will be a callback function for solving ODE.
Refer the gsl websites.
by Tian
******************************************************************************/
int gpvodeiv2::gpv_ode_rhs(double t, const double y[], double dydt[], void* params)
{
	// get the parameters.
	int odedimnum;
	gsl_matrix * myparams;
	myparams = (gsl_matrix *)params;
	odedimnum = myparams->size1 * 2;
	// evaluate the functions.
	{
		int i, j;
		double num1;

		for (i = 0; i <= odedimnum / 2 - 1; i++)
		{
			dydt[i] = 0.0;
			for (j = odedimnum / 2; j <= odedimnum - 1; j++)
			{
				if (i != j - odedimnum / 2)
				{
					num1 = gsl_matrix_get(myparams, i, j - odedimnum / 2);
					dydt[i] += -num1*y[j - odedimnum / 2] * cos(y[j] - y[i + odedimnum / 2]);
				}
			}
		}
		for (i = odedimnum / 2; i <= odedimnum - 1; i++)
		{
			dydt[i] = 0.0;
			for (j = 0; j <= odedimnum / 2 - 1; j++)
			{
				if (i - odedimnum / 2 == j)
				{
					num1 = gsl_matrix_get(myparams, i - odedimnum / 2, i - odedimnum / 2);
					dydt[i] += -num1;
				}
			}
			for (j = odedimnum / 2; j <= odedimnum - 1; j++)
			{
				if (i != j)
				{
					num1 = gsl_matrix_get(myparams, i - odedimnum / 2, j - odedimnum / 2);
					dydt[i] += -num1*(y[j - odedimnum / 2] / y[i - odedimnum / 2])*sin(y[j] - y[i]);
				}
			}
		}
	}

	return GSL_SUCCESS;
}
/******************************************************************************
The function which stores jacobins.
It will be a callback function for solving ODE.
Refer the gsl websites.
by Tian
******************************************************************************/
int gpvodeiv2::gpv_ode_jacobian(double t, const double y[], double* dfdy, double dfdt[], void* params)
{
	// get the parameters.
	int odedimnum;
	gsl_matrix* myparams;
	myparams = (gsl_matrix*)params;
	odedimnum = myparams->size1 * 2;
	// fill matrix.
	gsl_matrix_view dfdy_mt = gsl_matrix_view_array(dfdy, odedimnum, odedimnum);
	gsl_matrix * mymt = &dfdy_mt.matrix;

	{
		int i, j, m;
		double num1, num2, num3;

		for (i = 0; i <= odedimnum / 2 - 1; i++)
		{
			for (j = 0; j <= odedimnum / 2 - 1; j++)
			{
				if (j == i)
				{
					num3 = 0.0;
				}
				else
				{
					num1 = gsl_matrix_get(myparams, i, j);
					num2 = cos(y[j + odedimnum / 2] - y[i + odedimnum / 2]);
					num3 = -num1 * num2;
				}
				gsl_matrix_set(mymt, i, j, num3);
			}
			for (j = odedimnum / 2; j <= odedimnum - 1; j++)
			{
				num3 = 0.0;
				if (j - odedimnum / 2 == i)
				{
					for (m = odedimnum / 2; m <= odedimnum - 1; m++)
					{
						if (m - odedimnum / 2 != i)
						{
							num1 = gsl_matrix_get(myparams, i, m - odedimnum / 2);
							num2 = y[m - odedimnum / 2] * sin(y[m] - y[i + odedimnum / 2]);
							num3 += -num1 * num2;
						}
					}
				}
				else
				{
					num1 = gsl_matrix_get(myparams, i, j - odedimnum / 2);
					num2 = -y[j - odedimnum / 2] * sin(y[j] - y[i + odedimnum / 2]);
					num3 = -num1*num2;
				}
				gsl_matrix_set(mymt, i, j, num3);
			}
		}
		for (i = odedimnum / 2; i <= odedimnum - 1; i++)
		{
			for (j = 0; j <= odedimnum / 2 - 1; j++)
			{
				num3 = 0.0;
				if (j == i - odedimnum / 2)
				{
					for (m = 0; m <= odedimnum / 2 - 1; m++)
					{
						if (m != i - odedimnum / 2)
						{
							num1 = gsl_matrix_get(myparams, i - odedimnum / 2, m);
							num2 = -(y[m] / y[i - odedimnum / 2] / y[i - odedimnum / 2])*sin(y[m + odedimnum / 2] - y[i]);
							num3 += -num1*num2;
						}
					}
				}
				else
				{
					num1 = gsl_matrix_get(myparams, i - odedimnum / 2, j);
					num2 = sin(y[j + odedimnum / 2] - y[i]) / y[i - odedimnum / 2];
					num3 = -num1*num2;
				}
				gsl_matrix_set(mymt, i, j, num3);
			}
			for (j = odedimnum / 2; j <= odedimnum - 1; j++)
			{
				num3 = 0.0;
				if (j == i)
				{
					for (m = odedimnum / 2; m <= odedimnum - 1; m++)
					{
						if (m != i)
						{
							num1 = gsl_matrix_get(myparams, i - odedimnum / 2, m - odedimnum / 2);
							num2 = -(y[m - odedimnum / 2] / y[i - odedimnum / 2])*cos(y[m] - y[i]);
							num3 += -num1*num2;
						}
					}
				}
				else
				{
					num1 = gsl_matrix_get(myparams, i - odedimnum / 2, j - odedimnum / 2);
					num2 = (y[j - odedimnum / 2] / y[i - odedimnum / 2])*cos(y[j] - y[i]);
					num3 = -num1*num2;
				}
				gsl_matrix_set(mymt, i, j, num3);
			}
		}
	}
	// set dfdt
	{
		for (int i = 0; i <= odedimnum - 1; i++)
		{
			dfdt[i] = 0.0;
		}
	}

	return GSL_SUCCESS;
}
/******************************************************************************
The function which the equations.
It will be a callback function for solving ODE.
Refer the gsl websites.
by Tian
******************************************************************************/
int gpvodeiv2::gpv_ode_rhs_1(double t, const double y[], double dydt[], void* params)
{
	// get the parameters.
	int odedimnum;
	gsl_matrix * myparams;
	myparams = (gsl_matrix *)params;
	odedimnum = myparams->size1 * 2;
	// evaluate the functions.
	{
		int i, j;
		double num1;

		for (i = 0; i <= odedimnum / 2 - 1; i++)
		{
			dydt[i] = 0.0;
			for (j = 0; j <= odedimnum / 2 - 1; j++)
			{
				if (i == j)
				{
					num1 = gsl_matrix_get(myparams, i, i);
					dydt[i] += num1 * y[j + odedimnum / 2];
				}
				else
				{
					num1 = gsl_matrix_get(myparams, i, j);
					dydt[i] += -num1*y[j];
				}
			}
		}
		for (i = odedimnum / 2; i <= odedimnum - 1; i++)
		{
			dydt[i] = 0.0;
			for (j = odedimnum / 2; j <= odedimnum - 1; j++)
			{
				if (i == j)
				{
					num1 = gsl_matrix_get(myparams, i - odedimnum / 2, i - odedimnum / 2);
					dydt[i] += -num1*y[j - odedimnum / 2];
				}
				else
				{
					num1 = gsl_matrix_get(myparams, i - odedimnum / 2, j - odedimnum / 2);
					dydt[i] += -num1*y[j];
				}
			}
		}
	}

	return GSL_SUCCESS;
}
/******************************************************************************
The function which stores jacobins.
It will be a callback function for solving ODE.
Refer the gsl websites.
by Tian
******************************************************************************/
int gpvodeiv2::gpv_ode_jacobian_1(double t, const double y[], double * dfdy, double dfdt[], void * params)
{
	// get the parameters.
	int odedimnum;
	gsl_matrix * myparams;
	myparams = (gsl_matrix *)params;
	odedimnum = myparams->size1 * 2;
	// fill matrix.
	gsl_matrix_view dfdy_mt = gsl_matrix_view_array(dfdy, odedimnum, odedimnum);
	gsl_matrix * mymt = &dfdy_mt.matrix;

	{
		int i, j, m;
		double num1, num2, num3;

		for (i = 0; i <= odedimnum / 2 - 1; i++)
		{
			for (j = 0; j <= odedimnum / 2 - 1; j++)
			{
				if (j == i)
				{
					num3 = 0.0;
				}
				else
				{
					num1 = gsl_matrix_get(myparams, i, j);
					num3 = -num1;
				}
				gsl_matrix_set(mymt, i, j, num3);
			}
			for (j = odedimnum / 2; j <= odedimnum - 1; j++)
			{
				if (j - odedimnum / 2 == i)
				{
					num1 = gsl_matrix_get(myparams, i, j - odedimnum / 2);
					num3 = num1;
				}
				else
				{
					num3 = 0.0;
				}
				gsl_matrix_set(mymt, i, j, num3);
			}
		}
		for (i = odedimnum / 2; i <= odedimnum - 1; i++)
		{
			for (j = 0; j <= odedimnum / 2 - 1; j++)
			{
				if (j == i - odedimnum / 2)
				{
					num1 = gsl_matrix_get(myparams, j, j);
					num3 = -num1;
				}
				else
				{
					num3 = 0.0;
				}
				gsl_matrix_set(mymt, i, j, num3);
			}
			for (j = odedimnum / 2; j <= odedimnum - 1; j++)
			{
				if (j == i)
				{
					num3 = 0.0;
				}
				else
				{
					num1 = gsl_matrix_get(myparams, i - odedimnum / 2, j - odedimnum / 2);
					num3 = -num1;
				}
				gsl_matrix_set(mymt, i, j, num3);
			}
		}
	}
	// set dfdt;
	{
		int i;

		for (i = 0; i <= odedimnum - 1; i++)
		{
			dfdt[i] = 0.0;
		}
	}

	return GSL_SUCCESS;
}

#endif
