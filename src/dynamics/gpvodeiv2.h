/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#ifndef _gpvodeiv2_h_
#define _gpvodeiv2_h_
#include "header.h"

using namespace std;
/******************************************************************************
solver for ODE.
by Tian
******************************************************************************/
class gpvodeiv2
{

private:
	const gsl_odeiv2_step_type* Tstep; // type of step function.
public:
	// must assign value
	int odedim; // the dimension.
	int stepcho; // the choice of type.
	double eps_abs; // the absolute error requested;
	double eps_rel; // the relative error requested;
	double t_min; // min time
	double t_max; // max time
	double delta_t; // step size for output.
	double hh; // the initial step size;
	gsl_matrix * odeparams; // parameters pass to rhs and jacobian. 
	void setup();
	// functions
	void SolveODE01(vector<double>& ini_y);
	void gpvodeiv2_0001(vector<double> &ini_y, vector<double> &rr, vector<double> &phiphi);
	void gpvodeiv2_0002(vector<double> &ini_y, vector<double> &xrl, vector<double> &ximg);
	void gpvodeiv2_0003(vector<double> &ini_y, vector<double> &rr, vector<double> &phiphi);
	void gpvodeiv2_0004(vector<double> &ini_y, vector<double> &rr, vector<double> &phiphi);
	// call back function
	// TDSE
	// sergei's paper
	static int gpv_ode_rhs(double t, const double y[], double dydt[], void * params);
	static int gpv_ode_jacobian(double t, const double y[], double * dfdy, double dfdt[], void * params);
	// regular
	static int gpv_ode_rhs_1(double t, const double y[], double dydt[], void * params);
	static int gpv_ode_jacobian_1(double t, const double y[], double * dfdy, double dfdt[], void * params);
};
#endif
#endif
