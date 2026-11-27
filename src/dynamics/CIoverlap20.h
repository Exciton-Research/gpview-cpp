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
#ifndef _CIoverlap20_h_
#define _CIoverlap20_h_
#include "header.h"

using namespace std;
/******************************************************************************
Compute the overlap of wave functions of different states.
This class is similar to 0014.h, but use different method.
It may be more efficient and more reliable.
We calculate the C(t)S(t,t+deltat)C^T(t+deltat) first.
by Tian
******************************************************************************/
class CIoverlap20
{

private:
	string Xabrapathfile; // the one store the CI coefficients. alpha
	string Xbbrapathfile; // the one store the CI coefficients. beta
	string Xaketpathfile; // the one store the CI coefficients. alpha
	string Xbketpathfile; // the one store the CI coefficients. beta
public:
	// must assign value
	string path;
	int nbasis; // the dim of basis set.
	//Note: sbra != sket;
	int sbra; // the state in bra.
	int sket; // the state in ket.
	int nae, nbe, noa, nob, nva, nvb, nfc, nfv; // constants from Gaussian.
	int orbmax, orbmin; // the highest MO and the lowest MO in the active space.
	double negstd; // neglect the overlap with small coefficient.
	gsl_matrix * mtSS; // C(t)S(t,t+deltat)C^T(t+deltat)
	void CIoverlap20_set();
	// functions
	// method1
	double CIoverlap20_0000(); // sbra == 0 and sket = 0
	double CIoverlap20_0001(); // sbra == 0
	double CIoverlap20_0002(); // sket == 0
	double CIoverlap20_0003(); // sbra != 0 && sket != 0
	// method2
	double CIoverlap20_0004(); // sbra == 0
	double CIoverlap20_0005(); // sket == 0
	double CIoverlap20_0006(); // sbra != 0 && sket != 0
	// method1 but twice faster
	double CIoverlap20_0007(); // sbra == 0
	double CIoverlap20_0008(); // sket == 0
	double CIoverlap20_0009(); // sbra != 0 && sket != 0
};
#endif

#endif
