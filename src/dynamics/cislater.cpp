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

using namespace std;
/******************************************************************************
build slater detminant used for the CI overlap.
by Tian

slat -- the label of slater determinant.
forb -- electron excited from orbital
torb -- electron excited to orbital
spin -- alpha or beta. 1 for alpha, -1 for beta.
******************************************************************************/
void cislater::cislater_0001(vector<int> & slat, int forb, int torb, int spin)
{
	// builds the slater determinant 
	{
		int i, j;

		for (i = minorb; i <= maxorb; i++)
		{
			for (j = 0; j <= 1; j++)
			{
				if (j == 0)
				{
					if (i == forb && spin == 1)
					{
						slat.push_back(torb);
					}
					else
					{
						slat.push_back(i);
					}
				}
				else
				{
					if (i == forb && spin == -1)
					{
						slat.push_back(-torb);
					}
					else
					{
						slat.push_back(-i);
					}
				}
			}
		}
		//	cout << "Slater determinant: \n";
		for (i = 0; i <= slat.size() - 1; i++)
		{
			//		cout << setw(5) << slat.at(i);
		}
		//	cout << "\n";
	}

	return;
}
/******************************************************************************
build detminant used with spatial orbitals.
by Tian

slat -- the label of slater determinant.
forb -- electron excited from orbital
torb -- electron excited to orbital
******************************************************************************/
void cislater::cislater_0002(vector<int> & slat, int forb, int torb)
{
	// build the element for determinant.
	{
		int i;

		for (i = minorb; i <= maxorb; i++)
		{
			if (i == forb)
			{
				slat.push_back(torb);
			}
			else
			{
				slat.push_back(i);
			}
		}
		//	cout << "Determinant: \n";
		for (i = 0; i <= slat.size() - 1; i++)
		{
			//	cout << setw(5) << slat.at(i);
		}
		//	cout << "\n";
	}

	return;
}

#endif
