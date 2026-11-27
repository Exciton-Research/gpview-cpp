/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "GenFunc.h"
#include "slatoverlap19.h"

using namespace std;
/******************************************************************************
calculate the determinant of two slater determinant.
by Tian
******************************************************************************/
double slatoverlap19::slatoverlap19_0001(vector<int> & slatbra, vector<int> & slatket)
{
	double mtdet;
	//	cout << "slater determinant dim: " << slatbra.size() << " " << slatket.size() << "\n";
	//	cout << "Basis dim: " << nbasis << "\n";
	if (slatbra.size() != slatket.size())
	{
		goto error;
	}

	{
		int i, j;
		int num1, num2;
		double getsome;
		gsl_matrix * overlapmt = gsl_matrix_alloc(slatbra.size(), slatket.size());
		gsl_matrix_set_zero(overlapmt);

		for (i = 0; i <= slatbra.size() - 1; i++)
		{
			for (j = 0; j <= slatket.size() - 1; j++)
			{
				num1 = slatbra.at(i);
				num2 = slatket.at(j);
				getsome = 0.0;
				if (num1*num2 > 0)
				{
					getsome = gsl_matrix_get(mtSS, abs(num1) - 1, abs(num2) - 1);
				}
				gsl_matrix_set(overlapmt, i, j, getsome);
			}
		}

		mtdet = getmtdet(overlapmt);
		//	cout << "Overlap two slater det: " << mtdet << "\n";
		gsl_matrix_free(overlapmt);
	}

	return mtdet;
error:cout << "error slateroverlap19_0001\n";
}

#endif
