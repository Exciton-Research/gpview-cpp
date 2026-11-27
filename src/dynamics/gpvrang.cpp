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
#include "gpvrang.h"

using namespace std;
/******************************************************************************
setup
by Tian
******************************************************************************/
void gpvrang::gpvrang_set()
{
	switch (rangenv)
	{
	case 0:
	{
		Tenv = gsl_rng_mt19937;
		break;
	}
	case 1:
	{
		Tenv = gsl_rng_ranlxs0;
		break;
	}
	case 2:
	{
		Tenv = gsl_rng_ranlxd1;
		break;
	}
	case 3:
	{
		Tenv = gsl_rng_ranlux;
		break;
	}
	case 4:
	{
		Tenv = gsl_rng_cmrg;
		break;
	}
	case 5:
	{
		Tenv = gsl_rng_mrg;
		break;
	}
	case 6:
	{
		Tenv = gsl_rng_taus;
		break;
	}
	case 7:
	{
		Tenv = gsl_rng_gfsr4;
		break;
	}
	default:
	{
		Tenv = gsl_rng_default;
		break;
	}
	}
	// the kind of uniform random number generator.
	gsl_rng_env_setup();
	rbase = gsl_rng_alloc(Tenv);
	// seed the rbase use randSeed
	gsl_rng_set(rbase, seed);
}
/******************************************************************************
Free the base
by Tian
******************************************************************************/
void gpvrang::gpvrang_free()
{
	gsl_rng_free(rbase);
}
/******************************************************************************
Gaussian distribution with mean value 0.
by Tian
******************************************************************************/
void gpvrang::gpvrang_0001(vector<double>& randnum, int n, double sigma)
{
	double num;
	int i;

	randnum.clear();
	// generate the random number.
	for (i = 1; i <= n; i++)
	{
		num = gsl_ran_gaussian(rbase, sigma);
		randnum.push_back(num);
	}

	return;
}
/******************************************************************************
Uniform distribution [0,1)
by Tian
******************************************************************************/
void gpvrang::gpvrang_0002(vector<double>& randnum, int n)
{
	double num;
	int i;

	randnum.clear();
	// the kind of uniform random number generator.
	//	gsl_rng_env_setup();
	//	gsl_rng * rbase; 
	//	rbase = gsl_rng_alloc( Tenv );
	// seed the rbase 
	//	gsl_rng_set( rbase, seed );
	// generate the random number.
	for (i = 1; i <= n; i++)
	{
		num = gsl_rng_uniform(rbase);
		randnum.push_back(num);
	}

	return;
}
/******************************************************************************
Uniform distribution (0,1)
by Tian
******************************************************************************/
void gpvrang::gpvrang_0003(vector<double>& randnum, int n)
{
	double num;
	int i;

	randnum.clear();
	for (i = 1; i <= n; i++)
	{
		num = gsl_rng_uniform_pos(rbase);
		randnum.push_back(num);
	}

	return;
}

#endif
