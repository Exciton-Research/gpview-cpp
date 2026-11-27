/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "ReadG09wfx.h"
#include "GenFunc.h"

//using namespace std;
using namespace arma;
/*****************************************************************************
Constructor
******************************************************************************/
readg09wfx::readg09wfx()
{
}
/*****************************************************************************
Destructor
******************************************************************************/
readg09wfx::~readg09wfx()
{

}
/*****************************************************************************
functions
******************************************************************************/
void readg09wfx::anglp0(int npris, vector<int> pritypes, vec x1, vec y1, vec z1, vec& lp0)
{
	for (int m = 0; m <= npris - 1; m++)
	{
		switch (pritypes.at(m))
		{
		case 1:
			lp0(m) = 1.0;
			break;
		case 2:
			lp0(m) = x1(m);
			break;
		case 3:
			lp0(m) = y1(m);
			break;
		case 4:
			lp0(m) = z1(m);
			break;
		case 5:
			lp0(m) = x1(m)*x1(m);
			break;
		case 6:
			lp0(m) = y1(m)*y1(m);
			break;
		case 7:
			lp0(m) = z1(m)*z1(m);
			break;
		case 8:
			lp0(m) = x1(m)*y1(m);
			break;
		case 9:
			lp0(m) = x1(m)*z1(m);
			break;
		case 10:
			lp0(m) = y1(m)*z1(m);
			break;
		case 11:
			lp0(m) = x1(m)*x1(m)*x1(m);
			break;
		case 12:
			lp0(m) = y1(m)*y1(m)*y1(m);
			break;
		case 13:
			lp0(m) = z1(m)*z1(m)*z1(m);
			break;
		case 14:
			lp0(m) = x1(m)*x1(m)*y1(m);
			break;
		case 15:
			lp0(m) = x1(m)*x1(m)*z1(m);
			break;
		case 16:
			lp0(m) = y1(m)*y1(m)*z1(m);
			break;
		case 17:
			lp0(m) = x1(m)*y1(m)*y1(m);
			break;
		case 18:
			lp0(m) = x1(m)*z1(m)*z1(m);
			break;
		case 19:
			lp0(m) = y1(m)*z1(m)*z1(m);
			break;
		case 20:
			lp0(m) = x1(m)*y1(m)*z1(m);
			break;
		default:
			lp0(m) = 1.0;
			break;
		}
	}
}
/*****************************************************************************
functions
double checked in 03/23/2016
******************************************************************************/
void readg09wfx::anglpdx(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdx)
{
	for (int m = 0; m <= npris - 1; m++)
	{
		switch (pritypes.at(m))
		{
		case 1:
			lpdx(m) = 2.0*priexp(m)*x1(m);
			break;
		case 2:
			lpdx(m) = 1.0 + 2.0*priexp(m)*x1(m)*x1(m);
			break;
		case 3:
			lpdx(m) = 2.0*priexp(m)*x1(m)*y1(m);
			break;
		case 4:
			lpdx(m) = 2.0*priexp(m)*x1(m)*z1(m);
			break;
		case 5:
			lpdx(m) = 2.0*x1(m) + 2.0*priexp(m)*x1(m)*x1(m)*x1(m);
			break;
		case 6:
			lpdx(m) = 2.0*priexp(m)*x1(m)*y1(m)*y1(m);
			break;
		case 7:
			lpdx(m) = 2.0*priexp(m)*x1(m)*z1(m)*z1(m);
			break;
		case 8:
			lpdx(m) = y1(m) + 2.0*priexp(m)*x1(m)*x1(m)*y1(m);
			break;
		case 9:
			lpdx(m) = z1(m) + 2.0*priexp(m)*x1(m)*x1(m)*z1(m);
			break;
		case 10:
			lpdx(m) = 2.0*priexp(m)*x1(m)*y1(m)*z1(m);
			break;
		case 11:
			lpdx(m) = 3.0*x1(m)*x1(m) + 2.0*priexp(m)*x1(m)*x1(m)*x1(m)*x1(m);
			break;
		case 12:
			lpdx(m) = 2.0*priexp(m)*x1(m)*y1(m)*y1(m)*y1(m);
			break;
		case 13:
			lpdx(m) = 2.0*priexp(m)*x1(m)*z1(m)*z1(m)*z1(m);
			break;
		case 14:
			lpdx(m) = 2.0*x1(m)*y1(m) + 2.0*priexp(m)*x1(m)*x1(m)*x1(m)*y1(m);
			break;
		case 15:
			lpdx(m) = 2.0*x1(m)*z1(m) + 2.0*priexp(m)*x1(m)*x1(m)*x1(m)*z1(m);
			break;
		case 16:
			lpdx(m) = 2.0*priexp(m)*x1(m)*y1(m)*y1(m)*z1(m);
			break;
		case 17:
			lpdx(m) = y1(m)*y1(m) + 2.0*priexp(m)*x1(m)*x1(m)*y1(m)*y1(m);
			break;
		case 18:
			lpdx(m) = z1(m)*z1(m) + 2.0*priexp(m)*x1(m)*x1(m)*z1(m)*z1(m);
			break;
		case 19:
			lpdx(m) = 2.0*priexp(m)*x1(m)*y1(m)*z1(m)*z1(m);
			break;
		case 20:
			lpdx(m) = y1(m)*z1(m) + 2.0*priexp(m)*x1(m)*x1(m)*y1(m)*z1(m);
			break;
		default:
			lpdx(m) = 1.0;
			break;
		}
	}
}
/*****************************************************************************
functions
double checked in 03/23/2016
******************************************************************************/
void readg09wfx::anglpdy(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdy)
{
	for (int m = 0; m <= npris - 1; m++)
	{
		switch (pritypes.at(m))
		{
		case 1:
			lpdy(m) = 2.0*priexp(m)*y1(m);
			break;
		case 2:
			lpdy(m) = 2.0*priexp(m)*y1(m)*x1(m);
			break;
		case 3:
			lpdy(m) = 1.0 + 2.0*priexp(m)*y1(m)*y1(m);
			break;
		case 4:
			lpdy(m) = 2.0*priexp(m)*y1(m)*z1(m);
			break;
		case 5:
			lpdy(m) = 2.0*priexp(m)*y1(m)*x1(m)*x1(m);
			break;
		case 6:
			lpdy(m) = 2.0*y1(m) + 2.0*priexp(m)*y1(m)*y1(m)*y1(m);
			break;
		case 7:
			lpdy(m) = 2.0*priexp(m)*y1(m)*z1(m)*z1(m);
			break;
		case 8:
			lpdy(m) = x1(m) + 2.0*priexp(m)*y1(m)*x1(m)*y1(m);
			break;
		case 9:
			lpdy(m) = 2.0*priexp(m)*y1(m)*x1(m)*z1(m);
			break;
		case 10:
			lpdy(m) = z1(m) + 2.0*priexp(m)*y1(m)*y1(m)*z1(m);
			break;
		case 11:
			lpdy(m) = 2.0*priexp(m)*y1(m)*x1(m)*x1(m)*x1(m);
			break;
		case 12:
			lpdy(m) = 3.0*y1(m)*y1(m) + 2.0*priexp(m)*y1(m)*y1(m)*y1(m)*y1(m);
			break;
		case 13:
			lpdy(m) = 2.0*priexp(m)*y1(m)*z1(m)*z1(m)*z1(m);
			break;
		case 14:
			lpdy(m) = x1(m)*x1(m) + 2.0*priexp(m)*y1(m)*x1(m)*x1(m)*y1(m);
			break;
		case 15:
			lpdy(m) = 2.0*priexp(m)*y1(m)*x1(m)*x1(m)*z1(m);
			break;
		case 16:
			lpdy(m) = 2.0*y1(m)*z1(m) + 2.0*priexp(m)*y1(m)*y1(m)*y1(m)*z1(m);
			break;
		case 17:
			lpdy(m) = 2.0*x1(m)*y1(m) + 2.0*priexp(m)*y1(m)*x1(m)*y1(m)*y1(m);
			break;
		case 18:
			lpdy(m) = 2.0*priexp(m)*y1(m)*x1(m)*z1(m)*z1(m);
			break;
		case 19:
			lpdy(m) = z1(m)*z1(m) + 2.0*priexp(m)*y1(m)*y1(m)*z1(m)*z1(m);
			break;
		case 20:
			lpdy(m) = x1(m)*z1(m) + 2.0*priexp(m)*y1(m)*x1(m)*y1(m)*z1(m);
			break;
		default:
			lpdy(m) = 1.0;
			break;
		}
	}
}
/*****************************************************************************
functions
double checked in 03/23/2016
******************************************************************************/
void readg09wfx::anglpdz(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdz)
{
	for (int m = 0; m <= npris - 1; m++)
	{
		switch (pritypes.at(m))
		{
		case 1:
			lpdz(m) = 2.0*priexp(m)*z1(m);
			break;
		case 2:
			lpdz(m) = 2.0*priexp(m)*z1(m)*x1(m);
			break;
		case 3:
			lpdz(m) = 2.0*priexp(m)*z1(m)*y1(m);
			break;
		case 4:
			lpdz(m) = 1.0 + 2.0*priexp(m)*z1(m)*z1(m);
			break;
		case 5:
			lpdz(m) = 2.0*priexp(m)*z1(m)*x1(m)*x1(m);
			break;
		case 6:
			lpdz(m) = 2.0*priexp(m)*z1(m)*y1(m)*y1(m);
			break;
		case 7:
			lpdz(m) = 2.0*z1(m) + 2.0*priexp(m)*z1(m)*z1(m)*z1(m);
			break;
		case 8:
			lpdz(m) = 2.0*priexp(m)*z1(m)*x1(m)*y1(m);
			break;
		case 9:
			lpdz(m) = x1(m) + 2.0*priexp(m)*z1(m)*x1(m)*z1(m);
			break;
		case 10:
			lpdz(m) = y1(m) + 2.0*priexp(m)*z1(m)*y1(m)*z1(m);
			break;
		case 11:
			lpdz(m) = 2.0*priexp(m)*z1(m)*x1(m)*x1(m)*x1(m);
			break;
		case 12:
			lpdz(m) = 2.0*priexp(m)*z1(m)*y1(m)*y1(m)*y1(m);
			break;
		case 13:
			lpdz(m) = 3.0*z1(m)*z1(m) + 2.0*priexp(m)*z1(m)*z1(m)*z1(m)*z1(m);
			break;
		case 14:
			lpdz(m) = 2.0*priexp(m)*z1(m)*x1(m)*x1(m)*y1(m);
			break;
		case 15:
			lpdz(m) = x1(m)*x1(m) + 2.0*priexp(m)*z1(m)*x1(m)*x1(m)*z1(m);
			break;
		case 16:
			lpdz(m) = y1(m)*y1(m) + 2.0*priexp(m)*z1(m)*y1(m)*y1(m)*z1(m);
			break;
		case 17:
			lpdz(m) = 2.0*priexp(m)*z1(m)*x1(m)*y1(m)*y1(m);
			break;
		case 18:
			lpdz(m) = x1(m)*z1(m)*2.0 + 2.0*priexp(m)*z1(m)*x1(m)*z1(m)*z1(m);
			break;
		case 19:
			lpdz(m) = y1(m)*z1(m)*2.0 + 2.0*priexp(m)*z1(m)*y1(m)*z1(m)*z1(m);
			break;
		case 20:
			lpdz(m) = x1(m)*y1(m) + 2.0*priexp(m)*z1(m)*x1(m)*y1(m)*z1(m);
			break;
		default:
			lpdz(m) = 1.0;
			break;
		}
	}
}
/*****************************************************************************
functions
******************************************************************************/
void readg09wfx::anglpdxdx(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdxdx)
{
	for (int m = 0; m <= npris - 1; m++)
	{
		switch (pritypes.at(m))
		{
		case 1:
			lpdxdx(m) = 2.0*priexp(m) + (2.0*priexp(m)*x1(m))*2.0*priexp(m)*x1(m);
			break;
		case 2:
			lpdxdx(m) = 2.0*priexp(m)*2.0*x1(m) + (1.0 + 2.0*priexp(m)*x1(m)*x1(m))*2.0*priexp(m)*x1(m);
			break;
		case 3:
			lpdxdx(m) = 2.0*priexp(m)*y1(m) + (2.0*priexp(m)*x1(m)*y1(m))*2.0*priexp(m)*x1(m);
			break;
		case 4:
			lpdxdx(m) = 2.0*priexp(m)*z1(m) + (2.0*priexp(m)*x1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		case 5:
			lpdxdx(m) = 2.0 + 2.0*priexp(m)*3.0*x1(m)*x1(m) + (2.0*x1(m) + 2.0*priexp(m)*x1(m)*x1(m)*x1(m))*2.0*priexp(m)*x1(m);
			break;
		case 6:
			lpdxdx(m) = 2.0*priexp(m)*y1(m)*y1(m) + (2.0*priexp(m)*x1(m)*y1(m)*y1(m))*2.0*priexp(m)*x1(m);
			break;
		case 7:
			lpdxdx(m) = 2.0*priexp(m)*z1(m)*z1(m) + (2.0*priexp(m)*x1(m)*z1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		case 8:
			lpdxdx(m) = 2.0*priexp(m)*2.0*x1(m)*y1(m) + (y1(m) + 2.0*priexp(m)*x1(m)*x1(m)*y1(m))*2.0*priexp(m)*x1(m);
			break;
		case 9:
			lpdxdx(m) = 2.0*priexp(m)*2.0*x1(m)*z1(m) + (z1(m) + 2.0*priexp(m)*x1(m)*x1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		case 10:
			lpdxdx(m) = 2.0*priexp(m)*y1(m)*z1(m) + (2.0*priexp(m)*x1(m)*y1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		case 11:
			lpdxdx(m) = 3.0*2.0*x1(m) + 2.0*priexp(m)*4.0*x1(m)*x1(m)*x1(m) + (3.0*x1(m)*x1(m) + 2.0*priexp(m)*x1(m)*x1(m)*x1(m)*x1(m))*2.0*priexp(m)*x1(m);
			break;
		case 12:
			lpdxdx(m) = 2.0*priexp(m)*y1(m)*y1(m)*y1(m) + (2.0*priexp(m)*x1(m)*y1(m)*y1(m)*y1(m))*2.0*priexp(m)*x1(m);
			break;
		case 13:
			lpdxdx(m) = 2.0*priexp(m)*z1(m)*z1(m)*z1(m) + (2.0*priexp(m)*x1(m)*z1(m)*z1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		case 14:
			lpdxdx(m) = 2.0*y1(m) + 2.0*priexp(m)*3.0*x1(m)*x1(m)*y1(m) + (2.0*x1(m)*y1(m) + 2.0*priexp(m)*x1(m)*x1(m)*x1(m)*y1(m))*2.0*priexp(m)*x1(m);
			break;
		case 15:
			lpdxdx(m) = 2.0*z1(m) + 2.0*priexp(m)*3.0*x1(m)*x1(m)*z1(m) + (2.0*x1(m)*z1(m) + 2.0*priexp(m)*x1(m)*x1(m)*x1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		case 16:
			lpdxdx(m) = 2.0*priexp(m)*y1(m)*y1(m)*z1(m) + (2.0*priexp(m)*x1(m)*y1(m)*y1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		case 17:
			lpdxdx(m) = 2.0*priexp(m)*2.0*x1(m)*y1(m)*y1(m) + (y1(m)*y1(m) + 2.0*priexp(m)*x1(m)*x1(m)*y1(m)*y1(m))*2.0*priexp(m)*x1(m);
			break;
		case 18:
			lpdxdx(m) = 2.0*priexp(m)*2.0*x1(m)*z1(m)*z1(m) + (z1(m)*z1(m) + 2.0*priexp(m)*x1(m)*x1(m)*z1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		case 19:
			lpdxdx(m) = 2.0*priexp(m)*y1(m)*z1(m)*z1(m) + (2.0*priexp(m)*x1(m)*y1(m)*z1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		case 20:
			lpdxdx(m) = 2.0*priexp(m)*2.0*x1(m)*y1(m)*z1(m) + (y1(m)*z1(m) + 2.0*priexp(m)*x1(m)*x1(m)*y1(m)*z1(m))*2.0*priexp(m)*x1(m);
			break;
		default:
			lpdxdx(m) = 2.0*priexp(m) + (2.0*priexp(m)*x1(m))*2.0*priexp(m)*x1(m);
			break;
		}
	}
}
/*****************************************************************************
functions
******************************************************************************/
void readg09wfx::anglpdydy(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdydy)
{
	for (int m = 0; m <= npris - 1; m++)
	{
		switch (pritypes.at(m))
		{
		case 1:
			lpdydy(m) = 2.0*priexp(m) + (2.0*priexp(m)*y1(m))*2.0*priexp(m)*y1(m);
			break;
		case 2:
			lpdydy(m) = 2.0*priexp(m)*x1(m) + (2.0*priexp(m)*y1(m)*x1(m))*2.0*priexp(m)*y1(m);
			break;
		case 3:
			lpdydy(m) = 2.0*priexp(m)*2.0*y1(m) + (1.0 + 2.0*priexp(m)*y1(m)*y1(m))*2.0*priexp(m)*y1(m);
			break;
		case 4:
			lpdydy(m) = 2.0*priexp(m)*z1(m) + (2.0*priexp(m)*y1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		case 5:
			lpdydy(m) = 2.0*priexp(m)*x1(m)*x1(m) + (2.0*priexp(m)*y1(m)*x1(m)*x1(m))*2.0*priexp(m)*y1(m);
			break;
		case 6:
			lpdydy(m) = 2.0 + 2.0*priexp(m)*3.0*y1(m)*y1(m) + (2.0*y1(m) + 2.0*priexp(m)*y1(m)*y1(m)*y1(m))*2.0*priexp(m)*y1(m);
			break;
		case 7:
			lpdydy(m) = 2.0*priexp(m)*z1(m)*z1(m) + (2.0*priexp(m)*y1(m)*z1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		case 8:
			lpdydy(m) = 2.0*priexp(m)*2.0*x1(m)*y1(m) + (x1(m) + 2.0*priexp(m)*y1(m)*x1(m)*y1(m))*2.0*priexp(m)*y1(m);
			break;
		case 9:
			lpdydy(m) = 2.0*priexp(m)*x1(m)*z1(m) + (2.0*priexp(m)*y1(m)*x1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		case 10:
			lpdydy(m) = 2.0*priexp(m)*2.0*y1(m)*z1(m) + (z1(m) + 2.0*priexp(m)*y1(m)*y1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		case 11:
			lpdydy(m) = 2.0*priexp(m)*x1(m)*x1(m)*x1(m) + (2.0*priexp(m)*y1(m)*x1(m)*x1(m)*x1(m))*2.0*priexp(m)*y1(m);
			break;
		case 12:
			lpdydy(m) = 3.0*2.0*y1(m) + 2.0*priexp(m)*4.0*y1(m)*y1(m)*y1(m) + (3.0*y1(m)*y1(m) + 2.0*priexp(m)*y1(m)*y1(m)*y1(m)*y1(m))*2.0*priexp(m)*y1(m);
			break;
		case 13:
			lpdydy(m) = 2.0*priexp(m)*z1(m)*z1(m)*z1(m) + (2.0*priexp(m)*y1(m)*z1(m)*z1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		case 14:
			lpdydy(m) = 2.0*priexp(m)*2.0*x1(m)*x1(m)*y1(m) + (x1(m)*x1(m) + 2.0*priexp(m)*y1(m)*x1(m)*x1(m)*y1(m))*2.0*priexp(m)*y1(m);
			break;
		case 15:
			lpdydy(m) = 2.0*priexp(m)*x1(m)*x1(m)*z1(m) + (2.0*priexp(m)*y1(m)*x1(m)*x1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		case 16:
			lpdydy(m) = 2.0*z1(m) + 2.0*priexp(m)*3.0*y1(m)*y1(m)*z1(m) + (2.0*y1(m)*z1(m) + 2.0*priexp(m)*y1(m)*y1(m)*y1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		case 17:
			lpdydy(m) = 2.0*x1(m) + 2.0*priexp(m)*3.0*x1(m)*y1(m)*y1(m) + (2.0*x1(m)*y1(m) + 2.0*priexp(m)*y1(m)*x1(m)*y1(m)*y1(m))*2.0*priexp(m)*y1(m);
			break;
		case 18:
			lpdydy(m) = 2.0*priexp(m)*x1(m)*z1(m)*z1(m) + (2.0*priexp(m)*y1(m)*x1(m)*z1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		case 19:
			lpdydy(m) = 2.0*priexp(m)*2.0*y1(m)*z1(m)*z1(m) + (z1(m)*z1(m) + 2.0*priexp(m)*y1(m)*y1(m)*z1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		case 20:
			lpdydy(m) = 2.0*priexp(m)*2.0*x1(m)*y1(m)*z1(m) + (x1(m)*z1(m) + 2.0*priexp(m)*y1(m)*x1(m)*y1(m)*z1(m))*2.0*priexp(m)*y1(m);
			break;
		default:
			lpdydy(m) = 2.0*priexp(m) + (2.0*priexp(m)*y1(m))*2.0*priexp(m)*y1(m);
			break;
		}
	}
}
/*****************************************************************************
functions
******************************************************************************/
void readg09wfx::anglpdzdz(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdzdz)
{
	for (int m = 0; m <= npris - 1; m++)
	{
		switch (pritypes.at(m))
		{
		case 1:
			lpdzdz(m) = 2.0*priexp(m) + (2.0*priexp(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 2:
			lpdzdz(m) = 2.0*priexp(m)*x1(m) + (2.0*priexp(m)*z1(m)*x1(m))*2.0*priexp(m)*z1(m);
			break;
		case 3:
			lpdzdz(m) = 2.0*priexp(m)*y1(m) + (2.0*priexp(m)*z1(m)*y1(m))*2.0*priexp(m)*z1(m);
			break;
		case 4:
			lpdzdz(m) = 2.0*priexp(m)*2.0*z1(m) + (1.0 + 2.0*priexp(m)*z1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 5:
			lpdzdz(m) = 2.0*priexp(m)*x1(m)*x1(m) + (2.0*priexp(m)*z1(m)*x1(m)*x1(m))*2.0*priexp(m)*z1(m);
			break;
		case 6:
			lpdzdz(m) = 2.0*priexp(m)*y1(m)*y1(m) + (2.0*priexp(m)*z1(m)*y1(m)*y1(m))*2.0*priexp(m)*z1(m);
			break;
		case 7:
			lpdzdz(m) = 2.0 + 2.0*priexp(m)*3.0*z1(m)*z1(m) + (2.0*z1(m) + 2.0*priexp(m)*z1(m)*z1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 8:
			lpdzdz(m) = 2.0*priexp(m)*x1(m)*y1(m) + (2.0*priexp(m)*z1(m)*x1(m)*y1(m))*2.0*priexp(m)*z1(m);
			break;
		case 9:
			lpdzdz(m) = 2.0*priexp(m)*2.0*x1(m)*z1(m) + (x1(m) + 2.0*priexp(m)*z1(m)*x1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 10:
			lpdzdz(m) = 2.0*priexp(m)*2.0*y1(m)*z1(m) + (y1(m) + 2.0*priexp(m)*z1(m)*y1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 11:
			lpdzdz(m) = 2.0*priexp(m)*x1(m)*x1(m)*x1(m) + (2.0*priexp(m)*z1(m)*x1(m)*x1(m)*x1(m))*2.0*priexp(m)*z1(m);
			break;
		case 12:
			lpdzdz(m) = 2.0*priexp(m)*y1(m)*y1(m)*y1(m) + (2.0*priexp(m)*z1(m)*y1(m)*y1(m)*y1(m))*2.0*priexp(m)*z1(m);
			break;
		case 13:
			lpdzdz(m) = 3.0*2.0*z1(m) + 2.0*priexp(m)*4.0*z1(m)*z1(m)*z1(m) + (3.0*z1(m)*z1(m) + 2.0*priexp(m)*z1(m)*z1(m)*z1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 14:
			lpdzdz(m) = 2.0*priexp(m)*x1(m)*x1(m)*y1(m) + (2.0*priexp(m)*z1(m)*x1(m)*x1(m)*y1(m))*2.0*priexp(m)*z1(m);
			break;
		case 15:
			lpdzdz(m) = 2.0*priexp(m)*2.0*x1(m)*x1(m)*z1(m) + (x1(m)*x1(m) + 2.0*priexp(m)*z1(m)*x1(m)*x1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 16:
			lpdzdz(m) = 2.0*priexp(m)*2.0*y1(m)*y1(m)*z1(m) + (y1(m)*y1(m) + 2.0*priexp(m)*z1(m)*y1(m)*y1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 17:
			lpdzdz(m) = 2.0*priexp(m)*x1(m)*y1(m)*y1(m) + (2.0*priexp(m)*z1(m)*x1(m)*y1(m)*y1(m))*2.0*priexp(m)*z1(m);
			break;
		case 18:
			lpdzdz(m) = x1(m)*2.0 + 2.0*priexp(m)*3.0*x1(m)*z1(m)*z1(m) + (x1(m)*z1(m)*2.0 + 2.0*priexp(m)*z1(m)*x1(m)*z1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 19:
			lpdzdz(m) = y1(m)*2.0 + 2.0*priexp(m)*3.0*y1(m)*z1(m)*z1(m) + (y1(m)*z1(m)*2.0 + 2.0*priexp(m)*z1(m)*y1(m)*z1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		case 20:
			lpdzdz(m) = 2.0*priexp(m)*2.0*x1(m)*y1(m)*z1(m) + (x1(m)*y1(m) + 2.0*priexp(m)*z1(m)*x1(m)*y1(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		default:
			lpdzdz(m) = 2.0*priexp(m) + (2.0*priexp(m)*z1(m))*2.0*priexp(m)*z1(m);
			break;
		}
	}
}
/*****************************************************************************
get inform String
******************************************************************************/
string readg09wfx::getkeywords(string filename)
{
	ifstream in_data;
	vector<string> word;
	string kw;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Keywords>")
			{
				in_data >> kw;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return kw;
}
/*****************************************************************************
get inform I
******************************************************************************/
int readg09wfx::getNumber_of_Nuclei(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Number" && word.at(2) == "Nuclei>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
Note:
In GPView, the number of occupied MO is set to the number of basis functions.
So, nocc is the number of basis functions.
nfilled is the number of occupied orbitals.
******************************************************************************/
int readg09wfx::getNumber_of_Occupied_Molecular_Orbitals(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Number" && word.at(2) == "Occupied" && word.at(3) == "Molecular" && word.at(4) == "Orbitals>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
int readg09wfx::getNumber_of_Perturbations(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Number" && word.at(2) == "Perturbations>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
int readg09wfx::getNet_Charge(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Net" && word.at(2) == "Charge>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
int readg09wfx::getNumber_of_Electrons(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Number" && word.at(2) == "Electrons>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
int readg09wfx::getNumber_of_Alpha_Electrons(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Number" && word.at(2) == "Alpha" && word.at(3) == "Electrons>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
int readg09wfx::getNumber_of_Beta_Electrons(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Number" && word.at(2) == "Beta" && word.at(3) == "Electrons>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
int readg09wfx::getElectronic_Spin_Multiplicity(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Electronic" && word.at(1) == "Spin" && word.at(2) == "Multiplicity>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform I
******************************************************************************/
int readg09wfx::getNumber_of_Core_Electrons(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Number" && word.at(2) == "Core" && word.at(3) == "Electrons>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get info String
******************************************************************************/
void readg09wfx::getNuclear_Names(string filename, vector<string>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	num = getNumber_of_Nuclei(filename);
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Nuclear" && word.at(1) == "Names>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getsome;
		vec.push_back(getsome);
	}
	in_data.close();
}
/*****************************************************************************
get info I
******************************************************************************/
void readg09wfx::getAtomic_Numbers(string filename, vector<int>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;
	int getnum;

	num = getNumber_of_Nuclei(filename);
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Atomic" && word.at(1) == "Numbers>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info I
******************************************************************************/
void readg09wfx::getNuclear_Charges(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;
	double getnum;

	num = getNumber_of_Nuclei(filename);
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Nuclear" && word.at(1) == "Charges>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09wfx::getNuclear_Cartesian_Coordinates(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;
	double getnum;

	num = 3*getNumber_of_Nuclei(filename);
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Nuclear" && word.at(1) == "Cartesian" && word.at(2) == "Coordinates>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get inform I
******************************************************************************/
int readg09wfx::getNumber_of_Primitives(string filename)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Number" && word.at(2) == "Primitives>")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get info I
******************************************************************************/
void readg09wfx::getPrimitive_Centers(string filename, vector<int>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;
	int getnum;

	num = getNumber_of_Primitives(filename);
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Primitive" && word.at(1) == "Centers>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info I
******************************************************************************/
void readg09wfx::getPrimitive_Types(string filename, vector<int>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;
	int getnum;

	num = getNumber_of_Primitives(filename);
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Primitive" && word.at(1) == "Types>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09wfx::getPrimitive_Exponents(string filename, vector<double>& vec)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;
	double getnum;

	num = getNumber_of_Primitives(filename);
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Primitive" && word.at(1) == "Exponents>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09wfx::getMolecular_Orbital_Occupation_Numbers(string filename, vector<double>& vec, string methodoption)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;
	double getnum;

	if (methodoption == "RCS")
	{
		num = getNumber_of_Occupied_Molecular_Orbitals(filename);
	}
	if (methodoption == "URCS")
	{
		num = 2 * getNumber_of_Occupied_Molecular_Orbitals(filename);
	}
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Molecular" && word.at(1) == "Orbital" 
				&& word.at(2) == "Occupation" && word.at(3) == "Numbers>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09wfx::getMolecular_Orbital_Energies(string filename, vector<double>& vec, string methodoption)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	string getsome;
	double getnum;
	
	if (methodoption == "RCS")
	{
		num = getNumber_of_Occupied_Molecular_Orbitals(filename);
	}
	if (methodoption == "URCS")
	{
		num = 2 * getNumber_of_Occupied_Molecular_Orbitals(filename);
	}
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Molecular" && word.at(1) == "Orbital"
				&& word.at(2) == "Energies>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getnum;
		vec.push_back(getnum);
	}
	in_data.close();
}
/*****************************************************************************
get info R
******************************************************************************/
void readg09wfx::getMolecular_Orbital_Primitive_Coefficients(string filename, vector<double>& vec, int methodoption)
{
	ifstream in_data;
	vector<string> word;
	int num = 1;
	int num2 = 1;
	string getsome;
	double getnum;

	if (methodoption == 0)
	{
		num = getNumber_of_Occupied_Molecular_Orbitals(filename);
	}
	if (methodoption == 1)
	{
		num = 2 * getNumber_of_Occupied_Molecular_Orbitals(filename);
	}
	num2 = getNumber_of_Primitives(filename);
	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Molecular" && word.at(1) == "Orbital"
				&& word.at(2) == "Primitive" && word.at(3) == "Coefficients>")
			{
				break;
			}
		}
	} while (in_data.good());
	for (int i = 0; i <= num - 1; i++)
	{
		in_data >> getsome >> getsome >> getsome >> getsome >> getsome;
		for (int j = 0; j <= num2 - 1; j++)
		{
			in_data >> getnum;
			vec.push_back(getnum);
		}
	}
	in_data.close();
}
/*****************************************************************************
get inform R
******************************************************************************/
double readg09wfx::getTotalEnergy(string filename)
{
	ifstream in_data;
	vector<string> word;
	double num = 0.0;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Energy" && word.at(1) == "=")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}
/*****************************************************************************
get inform R
******************************************************************************/
double readg09wfx::getVirial_Ratio(string filename)
{
	ifstream in_data;
	vector<string> word;
	double num = 0.0;
	string getsome;

	in_data.open(filename.c_str());
	do
	{
		getline(in_data, getsome);
		splitsentence(getsome, word, " ");
		if (word.size() > 1)
		{
			if (word.at(0) == "<Virial" && word.at(1) == "Ratio")
			{
				in_data >> num;
				break;
			}
		}
	} while (in_data.good());
	in_data.close();

	word.clear();
	return num;
}

/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::Coordinates2xyz(string filename, string outdir)
{
	int natoms;
	vector<int> atn;
	vector<double> rr;
	ofstream out_data;
	string outfile;

	natoms = getNumber_of_Nuclei(filename);
	getAtomic_Numbers(filename, atn);
	getNuclear_Cartesian_Coordinates(filename, rr);

	outfile = outdir;
	outfile.append("/wfx2coord.xyz");
	cout << "Write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setw(4) << natoms << endl;
	out_data << "ANG   " << "0" << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << rr.at(3 * i) * CON_AU_LEN;
		out_data << setw(12) << rr.at(3 * i + 1) * CON_AU_LEN;
		out_data << setw(12) << rr.at(3 * i + 2) * CON_AU_LEN;
		out_data << endl;
	}
	out_data.close();

	atn.clear();
	rr.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::Coordinates2gjf(string filename, string outdir)
{
	int natoms;
	vector<int> atn;
	vector<double> rr;
	ofstream out_data;
	string outfile;

	natoms = getNumber_of_Nuclei(filename);
	getAtomic_Numbers(filename, atn);
	getNuclear_Cartesian_Coordinates(filename, rr);

	outfile = outdir;
	outfile.append("/wfx2coord.gjf");
	cout << "Write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << "%chk=wfx2coord.chk" << endl;
	out_data << "%rwf=wfx2coord.rwf" << endl;
	out_data << "%save" << endl;
	out_data << "#p hf sto-3g" << endl;
	out_data << endl;
	out_data << "wfx2coord" << endl;
	out_data << endl;
	out_data << " 0 1" << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << rr.at(3 * i) * CON_AU_LEN;
		out_data << setw(12) << rr.at(3 * i + 1) * CON_AU_LEN;
		out_data << setw(12) << rr.at(3 * i + 2) * CON_AU_LEN;
		out_data << endl;
	}
	out_data << endl;
	out_data.close();

	atn.clear();
	rr.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2orbcube(string filename, string outdir, int orboption, vector<double> veccoe)
{
	int natoms, npris, noccorb;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);
	
	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-");
	outfile.append(inttostring(orboption));
	outfile.append("-orb.cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=" << orboption << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	noccorb = getNumber_of_Occupied_Molecular_Orbitals(filename);

	vec priexp(npris);
	vec pricoe(npris);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec lp0(npris);
	vec norm(npris);

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = - vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);

		pricoe(i) = veccoe.at(npris*(orboption - 1) + i);
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0: 
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << orboption << endl;

	out_data << scientific;
	out_data << setprecision(5);
	for (int i = 0; i <= Nx - 1; i++)
	{
		for (int j = 0; j <= Ny - 1; j++)
		{
			n = 0;
			for (int k = 0; k <= Nz - 1; k++)
			{
				xx = cx + (double)i*ix;
				yy = cy + (double)j*iy;
				zz = cz + (double)k*iz;
				x1 = xx - x0;
				y1 = yy - y0;
				z1 = zz - z0;
				anglp0(npris, pritypes, x1, y1, z1, lp0);
				r0 = pricoe%(lp0%exp(priexp%(x1%x1+y1%y1+z1%z1)));
				out_data << setw(14) << accu(r0);
				if (n % 6 == 5) out_data << endl;
				n++;
			}
			out_data << endl;
		}
		out_data << endl;
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2totaldensitycube(string filename, string outdir, vector<double> veccoe, string methodoption)
{
	int natoms, npris;
	int nbasis, nfillorb;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double accsum;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, occnums;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-TotalDensity");
	outfile.append(".cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=0" << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	//cout << "Number of Atoms " << natoms << endl;
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	//cout << "Number of Primitives " << npris << endl;
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	nbasis = getNumber_of_Occupied_Molecular_Orbitals(filename);
	nfillorb = getNumber_of_Alpha_Electrons(filename);
	if (nfillorb == 0) nfillorb = getNumber_of_Electrons(filename) / 2;
	getMolecular_Orbital_Occupation_Numbers(filename, occnums, "RCS");
	//getMolecular_Orbital_Primitive_Coefficients(filename, veccoe);

	if (methodoption == "CI")
	{
		for (int i = 0; i <= nbasis - 1; i++)
		{
			if (occnums.at(i) >= 0.00001)
			{
				nfillorb = i + 1;
			}
		}
	}

	vec priexp(npris);
	mat pricoe(npris, nfillorb);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec lp0(npris);
	vec norm(npris);
	vec tmpexp;

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= nfillorb - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe(j, i) = veccoe.at(npris*i + j);
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	for (int i = 0; i <= Nx - 1; i++)
	{
		for (int j = 0; j <= Ny - 1; j++)
		{
			n = 0;
			for (int k = 0; k <= Nz - 1; k++)
			{
				xx = cx + (double)i*ix;
				yy = cy + (double)j*iy;
				zz = cz + (double)k*iz;
				x1 = xx - x0;
				y1 = yy - y0;
				z1 = zz - z0;
				anglp0(npris, pritypes, x1, y1, z1, lp0);
				accsum = 0.0;
				tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				for (int aa = 0; aa <= nfillorb - 1; aa++)
				{
					r0 = pricoe.col(aa) % tmpexp;
					accsum += occnums.at(aa)*accu(r0)*accu(r0);
				}
				out_data << setw(14) << accsum;
				if (n % 6 == 5) out_data << endl;
				n++;
			}
			out_data << endl;
		}
		out_data << endl;
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	occnums.clear();
}
/*****************************************************************************
convert info
choice 0 - alpha, 1 - beta, 2 - total, 3 - spin
******************************************************************************/
void readg09wfx::wfx2totaldensityalphabetacube(string filename, string outdir, 
	vector<double> veccoe, int choice, string methodoption)
{
	int natoms, npris;
	int nbasis, nfillorb_alpha, nfillorb_beta;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double accsum;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, occnums;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-");
	outfile.append(methodoption);
	if (choice == 0)
	{
		outfile.append("-TotalDensity-Alpha");
	}
	if (choice == 1)
	{
		outfile.append("-TotalDensity-Beta");
	}
	if (choice == 2)
	{
		outfile.append("-TotalDensity");
	}
	if (choice == 3)
	{
		outfile.append("-TotalDensity-Spin");
	}
	outfile.append(".cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=0" << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	getMolecular_Orbital_Occupation_Numbers(filename, occnums, "URCS");
	nbasis = getNumber_of_Occupied_Molecular_Orbitals(filename);
	nfillorb_alpha = getNumber_of_Alpha_Electrons(filename);
	nfillorb_beta = getNumber_of_Beta_Electrons(filename);
	if (nfillorb_alpha == 0) nfillorb_alpha = getNumber_of_Electrons(filename) / 2;
	if (nfillorb_beta == 0) nfillorb_beta = getNumber_of_Electrons(filename) / 2;

	vec occ_alpha(nbasis);
	vec occ_beta(nbasis);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		occ_alpha(i) = occnums.at(i);
	}
	if (choice == 1 || choice == 2 || choice == 3)
	{
		for (int i = 0; i <= nbasis - 1; i++)
		{
			occ_beta(i) = occnums.at(nbasis + i);
		}
	}
	// Output the CI density or rho CI density.
	// for Natural Orbitals
	if (methodoption == "CI")
	{
		for (int i = 0; i <= nbasis - 1; i++)
		{
			if (occ_alpha.at(i) >= 0.00001)
			{
				nfillorb_alpha = i + 1;
			}
			if (choice == 1 || choice == 2 || choice == 3)
			{
				if (occ_beta.at(i) >= 0.00001)
				{
					nfillorb_beta = i + 1;
				}
			}
		}
	}

	vec priexp(npris);
	mat pricoealpha(npris, nfillorb_alpha);
	mat pricoebeta(npris, nfillorb_beta);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec r0alpha(npris);
	vec r0beta(npris);
	vec lp0(npris);
	vec norm(npris);
	vec tmpexp;

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= nfillorb_alpha - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoealpha(j, i) = veccoe.at(npris*i + j);
		}
	}
	if (choice == 1 || choice == 2 || choice == 3)
	{
		for (int i = 0; i <= nfillorb_beta - 1; i++)
		{
			for (int j = 0; j <= npris - 1; j++)
			{
				pricoebeta(j, i) = veccoe.at(npris*(nbasis + i) + j);
			}
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	if (choice == 0) // alpha
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_alpha - 1; aa++)
					{
						r0 = pricoealpha.col(aa) % tmpexp;
						accsum += occ_alpha(aa)* accu(r0)*accu(r0);;
					}
					out_data << setw(14) << accsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	if (choice == 1)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_beta - 1; aa++)
					{
						r0 = pricoebeta.col(aa) % tmpexp;
						accsum += occ_beta(aa)*accu(r0)*accu(r0);
					}
					out_data << setw(14) << accsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	if (choice == 2)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_alpha - 1; aa++)
					{
						r0alpha = pricoealpha.col(aa) % tmpexp;
						accsum += occ_alpha(aa)*accu(r0alpha)*accu(r0alpha);
					}
					for (int aa = 0; aa <= nfillorb_beta - 1; aa++)
					{
						r0beta = pricoebeta.col(aa) % tmpexp;
						accsum += occ_beta(aa)*accu(r0beta)*accu(r0beta);
					}
					out_data << setw(14) << accsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	if (choice == 3)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_alpha - 1; aa++)
					{
						r0alpha = pricoealpha.col(aa) % tmpexp;
						accsum += occ_alpha(aa)*accu(r0alpha)*accu(r0alpha);
					}
					for (int aa = 0; aa <= nfillorb_beta - 1; aa++)
					{
						r0beta = pricoebeta.col(aa) % tmpexp;
						accsum -= occ_beta(aa)*accu(r0beta)*accu(r0beta);
					}
					out_data << setw(14) << accsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	occnums.clear();
	pricenters.clear();
	pritypes.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2NTOHoleParticledensitycube(string filename, string outdir, int orboption, vector<double> veccoe)
{
	int natoms, npris, noccorb, nfillorb;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double tmpsum;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, orben;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-");
	outfile.append(inttostring(orboption));
	outfile.append("-density.cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=" << orboption << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	//cout << "Number of Atoms " << natoms << endl;
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	//cout << "Number of Primitives " << npris << endl;
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	noccorb = getNumber_of_Occupied_Molecular_Orbitals(filename);
	nfillorb = getNumber_of_Alpha_Electrons(filename);
	//cout << "Number of Occupied Molecular Orbitals " << noccorb << endl;
	//getMolecular_Orbital_Primitive_Coefficients(filename, veccoe);
	getMolecular_Orbital_Energies(filename, orben, "RCS");

	vec priexp(npris);
	vec pricoe(npris);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec lp0(npris);
	vec norm(npris);

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);

		pricoe(i) = veccoe.at(npris*(orboption - 1) + i);
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << orboption << endl;

	out_data << scientific;
	out_data << setprecision(5);

	if (orboption <= nfillorb)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					r0 = pricoe % (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpsum = accu(r0);
					out_data << setw(14) << -orben.at(orboption - 1)*orben.at(orboption - 1)*tmpsum*tmpsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	else
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					r0 = pricoe % (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpsum = accu(r0);
					out_data << setw(14) << orben.at(orboption - 1)*orben.at(orboption - 1)*tmpsum*tmpsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	orben.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2NTOTransitiondensitycube(string filename, string outdir, int orboption, vector<double> veccoe)
{
	int natoms, npris, noccorb;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, orben;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-");
	outfile.append("Transition");
	outfile.append("-density.cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=" << orboption << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	//cout << "Number of Atoms " << natoms << endl;
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	//cout << "Number of Primitives " << npris << endl;
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	noccorb = getNumber_of_Occupied_Molecular_Orbitals(filename);
	//cout << "Number of Occupied Molecular Orbitals " << noccorb << endl;
	//getMolecular_Orbital_Primitive_Coefficients(filename, veccoe);
	getMolecular_Orbital_Energies(filename, orben, "RCS");

	vec priexp(npris);
	vec pricoe(npris);
	vec pricoe1(npris);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec r1(npris);
	vec tmpexp(npris);
	vec lp0(npris);
	vec norm(npris);

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);

		pricoe(i) = veccoe.at(npris*(orboption - 1) + i);
		pricoe1(i) = veccoe.at(npris*(orboption) + i);
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	for (int i = 0; i <= Nx - 1; i++)
	{
		for (int j = 0; j <= Ny - 1; j++)
		{
			n = 0;
			for (int k = 0; k <= Nz - 1; k++)
			{
				xx = cx + (double)i*ix;
				yy = cy + (double)j*iy;
				zz = cz + (double)k*iz;
				x1 = xx - x0;
				y1 = yy - y0;
				z1 = zz - z0;
				anglp0(npris, pritypes, x1, y1, z1, lp0);
				tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				r0 = pricoe % tmpexp;
				r1 = pricoe1 % tmpexp;
				out_data << setw(14) << orben.at(orboption - 1)*accu(r0)*accu(r1);
				if (n % 6 == 5) out_data << endl;
				n++;
			}
			out_data << endl;
		}
		out_data << endl;
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	orben.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2NTOHoleParticledensityFullcube(string filename, string outdir, int option, vector<double> veccoe)
{
	int natoms, npris, noccorb, nfillorb;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double tmpsum, tmpaccu;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, orben;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-");
	if (option == 0) outfile.append("Hole");
	if (option == 1) outfile.append("Particle");
	outfile.append("-density-full.cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=" << 0 << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	//cout << "Number of Atoms " << natoms << endl;
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	nfillorb = getNumber_of_Alpha_Electrons(filename);
	//cout << "Number of Primitives " << npris << endl;
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	noccorb = getNumber_of_Occupied_Molecular_Orbitals(filename);
	//cout << "Number of Occupied Molecular Orbitals " << noccorb << endl;
	//getMolecular_Orbital_Primitive_Coefficients(filename, veccoe);
	getMolecular_Orbital_Energies(filename, orben, "RCS");

	vec priexp(npris);
	mat pricoe(npris, 2*nfillorb);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec tmpexp(npris);
	vec lp0(npris);
	vec norm(npris);

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= 2*nfillorb - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe(j, i) = veccoe.at(i*npris + j);
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);

	if (option == 0)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					tmpsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb - 1; aa++)
					{
						if (orben.at(nfillorb - 1 - aa) > cutoffcoe)
						{
							r0 = pricoe.col(nfillorb - 1 - aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nfillorb - 1 - aa)*orben.at(nfillorb - 1 - aa)*tmpaccu*tmpaccu;
						}
					}
					out_data << setw(14) << -tmpsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	else
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					tmpsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb - 1; aa++)
					{
						if (orben.at(nfillorb - 1 - aa) > cutoffcoe)
						{
							r0 = pricoe.col(nfillorb + aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nfillorb - 1 - aa)*orben.at(nfillorb - 1 - aa)*tmpaccu*tmpaccu;
						}
					}
					out_data << setw(14) << tmpsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	orben.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2NTOTransitiondensityFullcube(string filename, string outdir, vector<double> veccoe)
{
	int natoms, npris, noccorb, nfillorb;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double tmpsum;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, orben;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-");
	outfile.append("Transition");
	outfile.append("-density-full.cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=" << 0 << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	//cout << "Number of Atoms " << natoms << endl;
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	nfillorb = getNumber_of_Alpha_Electrons(filename);
	//cout << "Number of Primitives " << npris << endl;
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	noccorb = getNumber_of_Occupied_Molecular_Orbitals(filename);
	//cout << "Number of Occupied Molecular Orbitals " << noccorb << endl;
	//getMolecular_Orbital_Primitive_Coefficients(filename, veccoe);
	getMolecular_Orbital_Energies(filename, orben, "RCS");

	vec priexp(npris);
	mat pricoe(npris, 2*nfillorb);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec r1(npris);
	vec tmpexp(npris);
	vec lp0(npris);
	vec norm(npris);

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= 2 * nfillorb - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe(j, i) = veccoe.at(i*npris + j);
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	for (int i = 0; i <= Nx - 1; i++)
	{
		for (int j = 0; j <= Ny - 1; j++)
		{
			n = 0;
			for (int k = 0; k <= Nz - 1; k++)
			{
				xx = cx + (double)i*ix;
				yy = cy + (double)j*iy;
				zz = cz + (double)k*iz;
				x1 = xx - x0;
				y1 = yy - y0;
				z1 = zz - z0;
				anglp0(npris, pritypes, x1, y1, z1, lp0);
				tmpsum = 0.0;
				tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				for (int aa = 0; aa <= nfillorb - 1; aa++)
				{
					if (orben.at(nfillorb - 1 - aa) > cutoffcoe)
					{
						r0 = pricoe.col(nfillorb - 1 - aa) % tmpexp;
						r1 = pricoe.col(nfillorb + aa) % tmpexp;
						tmpsum += orben.at(nfillorb - 1 - aa)*accu(r0)*accu(r1);
					}
				}
				out_data << setw(14) << tmpsum;
				if (n % 6 == 5) out_data << endl;
				n++;
			}
			out_data << endl;
		}
		out_data << endl;
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	orben.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2NDOAttDetdensitycube(string filename, string outdir, int option, vector<double> veccoe)
{
	int natoms, npris, noccorb;
	int Nx, Ny, Nz, n;
	int minorb, maxorb;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double tmpsum, tmpaccu;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, orben;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-");
	if (option == 1) outfile.append("Attachment");
	if (option == 0) outfile.append("Detachment");
	outfile.append("-density-full.cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=" << 0 << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	//cout << "Number of Atoms " << natoms << endl;
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	//cout << "Number of Primitives " << npris << endl;
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	noccorb = getNumber_of_Occupied_Molecular_Orbitals(filename);
	//cout << "Number of Occupied Molecular Orbitals " << noccorb << endl;
	//getMolecular_Orbital_Primitive_Coefficients(filename, veccoe);
	getMolecular_Orbital_Energies(filename, orben, "RCS");

	vec priexp(npris);
	mat pricoe(npris, noccorb);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec tmpexp(npris);
	vec lp0(npris);
	vec norm(npris);

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= noccorb - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe(j, i) = veccoe.at(i*npris + j);
		}
	}
	for (int i = 0; i <= noccorb - 1; i++)
	{
		if (orben.at(i) <= -0.000001)
		{
			minorb = i;
		}
		if (orben.at(i) >= 0.000001)
		{
			maxorb = i;
			break;
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	if (option == 0)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					tmpsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= minorb; aa++)
					{
						r0 = pricoe.col(aa) % tmpexp;
						tmpaccu = accu(r0);
						tmpsum += orben.at(aa)*tmpaccu*tmpaccu;
					}
					out_data << setw(14) << tmpsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	else
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					tmpsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = maxorb; aa <= noccorb - 1; aa++)
					{
						r0 = pricoe.col(aa) % tmpexp;
						tmpaccu = accu(r0);
						tmpsum += orben.at(aa)*tmpaccu*tmpaccu;
					}
					out_data << setw(14) << tmpsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	orben.clear();
}
/*****************************************************************************
convert info
spinoption 0 alpha 1 beta 2 total 3 spin
denoption 0 single 1 full
option 0 hole 1 particle 2 transition
******************************************************************************/
void readg09wfx::wfx2NTOHoleParticledensityalphabetatotalspin(string filename, 
	string outdir, string option, string spinoption, string denoption, vector<double> veccoe)
{
	int natoms, nbasis, npris, noccorb, nfillorbalpha, nfillorbbeta;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double tmpsum, tmpaccu;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, occnums, orben;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	if (option == "hole") outfile.append("-Hole");
	if (option == "particle") outfile.append("-Particle");
	if (option == "transition") outfile.append("-Transition");
	if (spinoption == "alpha") outfile.append("-alpha");
	if (spinoption == "beta") outfile.append("-beta");
	if (spinoption == "total") outfile.append("-total");
	if (spinoption == "spin") outfile.append("-spin");
	if (denoption == "single") outfile.append("-single");
	if (denoption == "full") outfile.append("-full");
	outfile.append("-density.cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=" << 0 << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	nfillorbalpha = getNumber_of_Alpha_Electrons(filename);
	nfillorbbeta = getNumber_of_Beta_Electrons(filename);
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	noccorb = getNumber_of_Occupied_Molecular_Orbitals(filename);
	getMolecular_Orbital_Occupation_Numbers(filename, occnums, "URCS");
	getMolecular_Orbital_Energies(filename, orben, "URCS");
	nbasis = getNumber_of_Occupied_Molecular_Orbitals(filename);

	vec priexp(npris);
	mat pricoe_alpha(npris, 2 * nfillorbalpha);
	mat pricoe_beta(npris, 2 * nfillorbbeta);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec r1(npris);
	vec tmpexp(npris);
	vec lp0(npris);
	vec norm(npris);

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= 2 * nfillorbalpha - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe_alpha(j, i) = veccoe.at(i*npris + j);
		}
	}
	for (int i = 0; i <= 2 * nfillorbbeta - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe_beta(j, i) = veccoe.at((nbasis + i)*npris + j);
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);

	if (spinoption == "alpha")
	{
		if (denoption == "single")
		{
			if (option == "hole")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_alpha.col(nfillorbalpha - 1) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nfillorbalpha - 1)*orben.at(nfillorbalpha - 1)*tmpaccu*tmpaccu;

							out_data << setw(14) << -tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "particle")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_alpha.col(nfillorbalpha) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nfillorbalpha - 1)*orben.at(nfillorbalpha - 1)*tmpaccu*tmpaccu;

							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "transition")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							r0 = pricoe_alpha.col(nfillorbalpha - 1) % tmpexp;
							r1 = pricoe_alpha.col(nfillorbalpha) % tmpexp;
							tmpsum += orben.at(nfillorbalpha - 1)*accu(r0)*accu(r1);
							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			} // option
		}
		if (denoption == "full")
		{
			if (option == "hole")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbalpha - 1; aa++)
							{
								if (orben.at(nfillorbalpha - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_alpha.col(nfillorbalpha - 1 - aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nfillorbalpha - 1 - aa)*orben.at(nfillorbalpha - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							out_data << setw(14) << -tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "particle")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbalpha - 1; aa++)
							{
								if (orben.at(nfillorbalpha - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_alpha.col(nfillorbalpha + aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nfillorbalpha - 1 - aa)*orben.at(nfillorbalpha - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "transition")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbalpha - 1; aa++)
							{
								if (orben.at(nfillorbalpha - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_alpha.col(nfillorbalpha - 1 - aa) % tmpexp;
									r1 = pricoe_alpha.col(nfillorbalpha + aa) % tmpexp;
									tmpsum += orben.at(nfillorbalpha - 1 - aa)*accu(r0)*accu(r1);
								}
							}
							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			} // option
		} // denoption
	}// spinoption
	if (spinoption == "beta")
	{
		if (denoption == "single")
		{
			if (option == "hole")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							r0 = pricoe_beta.col(nfillorbbeta - 1) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nbasis + nfillorbbeta - 1)*orben.at(nbasis + nfillorbbeta - 1)*tmpaccu*tmpaccu;

							out_data << setw(14) << -tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "particle")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_beta.col(nfillorbbeta) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nbasis + nfillorbbeta - 1)*orben.at(nbasis + nfillorbbeta - 1)*tmpaccu*tmpaccu;

							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "transition")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_beta.col(nfillorbbeta - 1) % tmpexp;
							r1 = pricoe_beta.col(nfillorbbeta) % tmpexp;
							tmpsum += orben.at(nbasis + nfillorbbeta - 1)*accu(r0)*accu(r1);

							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			} // option
		}
		if (denoption == "full")
		{
			if (option == "hole")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbbeta - 1; aa++)
							{
								if (orben.at(nbasis + nfillorbbeta - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_beta.col(nfillorbbeta - 1 - aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nbasis + nfillorbbeta - 1 - aa)*orben.at(nbasis + nfillorbbeta - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							out_data << setw(14) << -tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "particle")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbbeta - 1; aa++)
							{
								if (orben.at(nbasis + nfillorbbeta - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_beta.col(nfillorbbeta + aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nbasis + nfillorbbeta - 1 - aa)*orben.at(nbasis + nfillorbbeta - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "transition")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbbeta - 1; aa++)
							{
								if (orben.at(nbasis + nfillorbbeta - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_beta.col(nfillorbbeta - 1 - aa) % tmpexp;
									r1 = pricoe_beta.col(nfillorbbeta + aa) % tmpexp;
									tmpsum += orben.at(nbasis + nfillorbbeta - 1 - aa)*accu(r0)*accu(r1);
								}
							}
							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			} // option
		} // denoption
	}// spinoption
	if (spinoption == "total")
	{
		if (denoption == "single")
		{
			if (option == "hole")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_alpha.col(nfillorbalpha - 1) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nfillorbalpha - 1)*orben.at(nfillorbalpha - 1)*tmpaccu*tmpaccu;

							r0 = pricoe_beta.col(nfillorbbeta - 1) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nbasis + nfillorbbeta - 1)*orben.at(nbasis + nfillorbbeta - 1)*tmpaccu*tmpaccu;

							out_data << setw(14) << -tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "particle")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_alpha.col(nfillorbalpha) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nfillorbalpha - 1)*orben.at(nfillorbalpha - 1)*tmpaccu*tmpaccu;

							r0 = pricoe_beta.col(nfillorbbeta) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nbasis + nfillorbbeta - 1)*orben.at(nbasis + nfillorbbeta - 1)*tmpaccu*tmpaccu;

							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "transition")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_alpha.col(nfillorbalpha - 1) % tmpexp;
							r1 = pricoe_alpha.col(nfillorbalpha) % tmpexp;
							tmpsum += orben.at(nfillorbalpha - 1)*accu(r0)*accu(r1);

							r0 = pricoe_beta.col(nfillorbbeta - 1) % tmpexp;
							r1 = pricoe_beta.col(nfillorbbeta) % tmpexp;
							tmpsum += orben.at(nbasis + nfillorbbeta - 1)*accu(r0)*accu(r1);

							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
		}
		if (denoption == "full")
		{
			if (option == "hole")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbalpha - 1; aa++)
							{
								if (orben.at(nfillorbalpha - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_alpha.col(nfillorbalpha - 1 - aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nfillorbalpha - 1 - aa)*orben.at(nfillorbalpha - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							for (int aa = 0; aa <= nfillorbbeta - 1; aa++)
							{
								if (orben.at(nbasis + nfillorbbeta - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_beta.col(nfillorbbeta - 1 - aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nbasis + nfillorbbeta - 1 - aa)*orben.at(nbasis + nfillorbbeta - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							out_data << setw(14) << -tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "particle")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbalpha - 1; aa++)
							{
								if (orben.at(nfillorbalpha - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_alpha.col(nfillorbalpha + aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nfillorbalpha - 1 - aa)*orben.at(nfillorbalpha - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							for (int aa = 0; aa <= nfillorbbeta - 1; aa++)
							{
								if (orben.at(nbasis + nfillorbbeta - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_beta.col(nfillorbbeta + aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nbasis + nfillorbbeta - 1 - aa)*orben.at(nbasis + nfillorbbeta - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "transition")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbalpha - 1; aa++)
							{
								if (orben.at(nfillorbalpha - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_alpha.col(nfillorbalpha - 1 - aa) % tmpexp;
									r1 = pricoe_alpha.col(nfillorbalpha + aa) % tmpexp;
									tmpsum += orben.at(nfillorbalpha - 1 - aa)*accu(r0)*accu(r1);
								}
							}
							for (int aa = 0; aa <= nfillorbbeta - 1; aa++)
							{
								if (orben.at(nbasis + nfillorbbeta - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_beta.col(nfillorbbeta - 1 - aa) % tmpexp;
									r1 = pricoe_beta.col(nfillorbbeta + aa) % tmpexp;
									tmpsum += orben.at(nbasis + nfillorbbeta - 1 - aa)*accu(r0)*accu(r1);
								}
							}
							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
		}
	}
	if (spinoption == "spin")
	{
		if (denoption == "single")
		{
			if (option == "hole")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_alpha.col(nfillorbalpha - 1) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nfillorbalpha - 1)*orben.at(nfillorbalpha - 1)*tmpaccu*tmpaccu;

							r0 = pricoe_beta.col(nfillorbbeta - 1) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum -= orben.at(nbasis + nfillorbbeta - 1)*orben.at(nbasis + nfillorbbeta - 1)*tmpaccu*tmpaccu;

							out_data << setw(14) << -tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "particle")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_alpha.col(nfillorbalpha) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(nfillorbalpha - 1)*orben.at(nfillorbalpha - 1)*tmpaccu*tmpaccu;

							r0 = pricoe_beta.col(nfillorbbeta) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum -= orben.at(nbasis + nfillorbbeta - 1)*orben.at(nbasis + nfillorbbeta - 1)*tmpaccu*tmpaccu;

							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "transition")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));

							r0 = pricoe_alpha.col(nfillorbalpha - 1) % tmpexp;
							r1 = pricoe_alpha.col(nfillorbalpha) % tmpexp;
							tmpsum += orben.at(nfillorbalpha - 1)*accu(r0)*accu(r1);

							r0 = pricoe_beta.col(nfillorbbeta - 1) % tmpexp;
							r1 = pricoe_beta.col(nfillorbbeta) % tmpexp;
							tmpsum -= orben.at(nbasis + nfillorbbeta - 1)*accu(r0)*accu(r1);

							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
		}
		if (denoption == "full")
		{
			if (option == "hole")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbalpha - 1; aa++)
							{
								if (orben.at(nfillorbalpha - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_alpha.col(nfillorbalpha - 1 - aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nfillorbalpha - 1 - aa)*orben.at(nfillorbalpha - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							for (int aa = 0; aa <= nfillorbbeta - 1; aa++)
							{
								if (orben.at(nbasis + nfillorbbeta - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_beta.col(nfillorbbeta - 1 - aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum -= orben.at(nbasis + nfillorbbeta - 1 - aa)*orben.at(nbasis + nfillorbbeta - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							out_data << setw(14) << -tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "particle")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbalpha - 1; aa++)
							{
								if (orben.at(nfillorbalpha - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_alpha.col(nfillorbalpha + aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum += orben.at(nfillorbalpha - 1 - aa)*orben.at(nfillorbalpha - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							for (int aa = 0; aa <= nfillorbbeta - 1; aa++)
							{
								if (orben.at(nbasis + nfillorbbeta - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_beta.col(nfillorbbeta + aa) % tmpexp;
									tmpaccu = accu(r0);
									tmpsum -= orben.at(nbasis + nfillorbbeta - 1 - aa)*orben.at(nbasis + nfillorbbeta - 1 - aa)*tmpaccu*tmpaccu;
								}
							}
							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
			if (option == "transition")
			{
				for (int i = 0; i <= Nx - 1; i++)
				{
					for (int j = 0; j <= Ny - 1; j++)
					{
						n = 0;
						for (int k = 0; k <= Nz - 1; k++)
						{
							xx = cx + (double)i*ix;
							yy = cy + (double)j*iy;
							zz = cz + (double)k*iz;
							x1 = xx - x0;
							y1 = yy - y0;
							z1 = zz - z0;
							anglp0(npris, pritypes, x1, y1, z1, lp0);
							tmpsum = 0.0;
							tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
							for (int aa = 0; aa <= nfillorbalpha - 1; aa++)
							{
								if (orben.at(nfillorbalpha - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_alpha.col(nfillorbalpha - 1 - aa) % tmpexp;
									r1 = pricoe_alpha.col(nfillorbalpha + aa) % tmpexp;
									tmpsum += orben.at(nfillorbalpha - 1 - aa)*accu(r0)*accu(r1);
								}
							}
							for (int aa = 0; aa <= nfillorbbeta - 1; aa++)
							{
								if (orben.at(nbasis + nfillorbbeta - 1 - aa) > cutoffcoe)
								{
									r0 = pricoe_beta.col(nfillorbbeta - 1 - aa) % tmpexp;
									r1 = pricoe_beta.col(nfillorbbeta + aa) % tmpexp;
									tmpsum -= orben.at(nbasis + nfillorbbeta - 1 - aa)*accu(r0)*accu(r1);
								}
							}
							out_data << setw(14) << tmpsum;
							if (n % 6 == 5) out_data << endl;
							n++;
						}
						out_data << endl;
					}
					out_data << endl;
				}
			}
		}
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	occnums.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	orben.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2NDOAttDetdensitycubealphabetatotalspin(string filename, string outdir, string option,
	string spinoption, vector<double> veccoe)
{
	int natoms, npris, nbasis, noccorb;
	int Nx, Ny, Nz, n;
	int minorb_alpha, maxorb_alpha;
	int minorb_beta, maxorb_beta;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double tmpsum, tmpaccu;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, orben, occnums;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	if (option == "att") outfile.append("-Attachment");
	if (option == "det") outfile.append("-Detachment");
	if (spinoption == "alpha") outfile.append("-alpha");
	if (spinoption == "beta") outfile.append("-beta");
	if (spinoption == "total") outfile.append("-total");
	if (spinoption == "spin") outfile.append("-spin");
	outfile.append("-density.cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=" << 0 << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	//cout << "Number of Atoms " << natoms << endl;
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	//cout << "Number of Primitives " << npris << endl;
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	noccorb = getNumber_of_Occupied_Molecular_Orbitals(filename);
	nbasis = noccorb;
	getMolecular_Orbital_Energies(filename, orben, "URCS");
	getMolecular_Orbital_Occupation_Numbers(filename, occnums, "URCS");

	vec priexp(npris);
	mat pricoe_alpha(npris, noccorb);
	mat pricoe_beta(npris, noccorb);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec tmpexp(npris);
	vec lp0(npris);
	vec norm(npris);

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= noccorb - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe_alpha(j, i) = veccoe.at(i*npris + j);
		}
	}
	for (int i = 0; i <= noccorb - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe_beta(j, i) = veccoe.at((noccorb + i)*npris + j);
		}
	}
	// max min orb
	for (int i = 0; i <= noccorb - 1; i++)
	{
		if (orben.at(i) <= -0.000001)
		{
			minorb_alpha = i;
		}
		if (orben.at(i) >= 0.000001)
		{
			maxorb_alpha = i;
			break;
		}
	}
	for (int i = 0; i <= noccorb - 1; i++)
	{
		if (orben.at(noccorb + i) <= -0.000001)
		{
			minorb_beta = i;
		}
		if (orben.at(noccorb + i) >= 0.000001)
		{
			maxorb_beta = i;
			break;
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	if (spinoption == "alpha")
	{
		if (option == "det")
		{
			for (int i = 0; i <= Nx - 1; i++)
			{
				for (int j = 0; j <= Ny - 1; j++)
				{
					n = 0;
					for (int k = 0; k <= Nz - 1; k++)
					{
						xx = cx + (double)i*ix;
						yy = cy + (double)j*iy;
						zz = cz + (double)k*iz;
						x1 = xx - x0;
						y1 = yy - y0;
						z1 = zz - z0;
						anglp0(npris, pritypes, x1, y1, z1, lp0);
						tmpsum = 0.0;
						tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
						for (int aa = 0; aa <= minorb_alpha; aa++)
						{
							r0 = pricoe_alpha.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(aa)*tmpaccu*tmpaccu;
						}
						out_data << setw(14) << tmpsum;
						if (n % 6 == 5) out_data << endl;
						n++;
					}
					out_data << endl;
				}
				out_data << endl;
			}
		}
		if (option == "att")
		{
			for (int i = 0; i <= Nx - 1; i++)
			{
				for (int j = 0; j <= Ny - 1; j++)
				{
					n = 0;
					for (int k = 0; k <= Nz - 1; k++)
					{
						xx = cx + (double)i*ix;
						yy = cy + (double)j*iy;
						zz = cz + (double)k*iz;
						x1 = xx - x0;
						y1 = yy - y0;
						z1 = zz - z0;
						anglp0(npris, pritypes, x1, y1, z1, lp0);
						tmpsum = 0.0;
						tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
						for (int aa = maxorb_alpha; aa <= noccorb - 1; aa++)
						{
							r0 = pricoe_alpha.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(aa)*tmpaccu*tmpaccu;
						}
						out_data << setw(14) << tmpsum;
						if (n % 6 == 5) out_data << endl;
						n++;
					}
					out_data << endl;
				}
				out_data << endl;
			}
		}
	}
	if (spinoption == "beta")
	{
		if (option == "det")
		{
			for (int i = 0; i <= Nx - 1; i++)
			{
				for (int j = 0; j <= Ny - 1; j++)
				{
					n = 0;
					for (int k = 0; k <= Nz - 1; k++)
					{
						xx = cx + (double)i*ix;
						yy = cy + (double)j*iy;
						zz = cz + (double)k*iz;
						x1 = xx - x0;
						y1 = yy - y0;
						z1 = zz - z0;
						anglp0(npris, pritypes, x1, y1, z1, lp0);
						tmpsum = 0.0;
						tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
						for (int aa = 0; aa <= minorb_beta; aa++)
						{
							r0 = pricoe_beta.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(noccorb + aa)*tmpaccu*tmpaccu;
						}
						out_data << setw(14) << tmpsum;
						if (n % 6 == 5) out_data << endl;
						n++;
					}
					out_data << endl;
				}
				out_data << endl;
			}
		}
		if (option == "att")
		{
			for (int i = 0; i <= Nx - 1; i++)
			{
				for (int j = 0; j <= Ny - 1; j++)
				{
					n = 0;
					for (int k = 0; k <= Nz - 1; k++)
					{
						xx = cx + (double)i*ix;
						yy = cy + (double)j*iy;
						zz = cz + (double)k*iz;
						x1 = xx - x0;
						y1 = yy - y0;
						z1 = zz - z0;
						anglp0(npris, pritypes, x1, y1, z1, lp0);
						tmpsum = 0.0;
						tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
						for (int aa = maxorb_beta; aa <= noccorb - 1; aa++)
						{
							r0 = pricoe_beta.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(noccorb + aa)*tmpaccu*tmpaccu;
						}
						out_data << setw(14) << tmpsum;
						if (n % 6 == 5) out_data << endl;
						n++;
					}
					out_data << endl;
				}
				out_data << endl;
			}
		}
	}
	if (spinoption == "total")
	{
		if (option == "det")
		{
			for (int i = 0; i <= Nx - 1; i++)
			{
				for (int j = 0; j <= Ny - 1; j++)
				{
					n = 0;
					for (int k = 0; k <= Nz - 1; k++)
					{
						xx = cx + (double)i*ix;
						yy = cy + (double)j*iy;
						zz = cz + (double)k*iz;
						x1 = xx - x0;
						y1 = yy - y0;
						z1 = zz - z0;
						anglp0(npris, pritypes, x1, y1, z1, lp0);
						tmpsum = 0.0;
						tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
						for (int aa = 0; aa <= minorb_alpha; aa++)
						{
							r0 = pricoe_alpha.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(aa)*tmpaccu*tmpaccu;
						}
						for (int aa = 0; aa <= minorb_beta; aa++)
						{
							r0 = pricoe_beta.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(noccorb + aa)*tmpaccu*tmpaccu;
						}
						out_data << setw(14) << tmpsum;
						if (n % 6 == 5) out_data << endl;
						n++;
					}
					out_data << endl;
				}
				out_data << endl;
			}
		}
		if (option == "att")
		{
			for (int i = 0; i <= Nx - 1; i++)
			{
				for (int j = 0; j <= Ny - 1; j++)
				{
					n = 0;
					for (int k = 0; k <= Nz - 1; k++)
					{
						xx = cx + (double)i*ix;
						yy = cy + (double)j*iy;
						zz = cz + (double)k*iz;
						x1 = xx - x0;
						y1 = yy - y0;
						z1 = zz - z0;
						anglp0(npris, pritypes, x1, y1, z1, lp0);
						tmpsum = 0.0;
						tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
						for (int aa = maxorb_alpha; aa <= noccorb - 1; aa++)
						{
							r0 = pricoe_alpha.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(aa)*tmpaccu*tmpaccu;
						}
						for (int aa = maxorb_beta; aa <= noccorb - 1; aa++)
						{
							r0 = pricoe_beta.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(noccorb + aa)*tmpaccu*tmpaccu;
						}
						out_data << setw(14) << tmpsum;
						if (n % 6 == 5) out_data << endl;
						n++;
					}
					out_data << endl;
				}
				out_data << endl;
			}
		}
	}
	if (spinoption == "spin")
	{
		if (option == "det")
		{
			for (int i = 0; i <= Nx - 1; i++)
			{
				for (int j = 0; j <= Ny - 1; j++)
				{
					n = 0;
					for (int k = 0; k <= Nz - 1; k++)
					{
						xx = cx + (double)i*ix;
						yy = cy + (double)j*iy;
						zz = cz + (double)k*iz;
						x1 = xx - x0;
						y1 = yy - y0;
						z1 = zz - z0;
						anglp0(npris, pritypes, x1, y1, z1, lp0);
						tmpsum = 0.0;
						tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
						for (int aa = 0; aa <= minorb_alpha; aa++)
						{
							r0 = pricoe_alpha.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(aa)*tmpaccu*tmpaccu;
						}
						for (int aa = 0; aa <= minorb_beta; aa++)
						{
							r0 = pricoe_beta.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum -= orben.at(noccorb + aa)*tmpaccu*tmpaccu;
						}
						out_data << setw(14) << tmpsum;
						if (n % 6 == 5) out_data << endl;
						n++;
					}
					out_data << endl;
				}
				out_data << endl;
			}
		}
		if (option == "att")
		{
			for (int i = 0; i <= Nx - 1; i++)
			{
				for (int j = 0; j <= Ny - 1; j++)
				{
					n = 0;
					for (int k = 0; k <= Nz - 1; k++)
					{
						xx = cx + (double)i*ix;
						yy = cy + (double)j*iy;
						zz = cz + (double)k*iz;
						x1 = xx - x0;
						y1 = yy - y0;
						z1 = zz - z0;
						anglp0(npris, pritypes, x1, y1, z1, lp0);
						tmpsum = 0.0;
						tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
						for (int aa = maxorb_alpha; aa <= noccorb - 1; aa++)
						{
							r0 = pricoe_alpha.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum += orben.at(aa)*tmpaccu*tmpaccu;
						}
						for (int aa = maxorb_beta; aa <= noccorb - 1; aa++)
						{
							r0 = pricoe_beta.col(aa) % tmpexp;
							tmpaccu = accu(r0);
							tmpsum -= orben.at(noccorb + aa)*tmpaccu*tmpaccu;
						}
						out_data << setw(14) << tmpsum;
						if (n % 6 == 5) out_data << endl;
						n++;
					}
					out_data << endl;
				}
				out_data << endl;
			}
		}
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	orben.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2Gradientdensity(string filename, string outdir, vector<double> veccoe)
{
	int natoms, npris;
	int nbasis, nfillorb;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double accsum, xsum, ysum, zsum;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, occnums;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-GradientNormDensity");
	outfile.append(".cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=0" << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	//cout << "Number of Atoms " << natoms << endl;
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	//cout << "Number of Primitives " << npris << endl;
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	nbasis = getNumber_of_Occupied_Molecular_Orbitals(filename);
	nfillorb = getNumber_of_Alpha_Electrons(filename);
	if (nfillorb == 0) nfillorb = getNumber_of_Electrons(filename) / 2;
	getMolecular_Orbital_Occupation_Numbers(filename, occnums, "RCS");
	//getMolecular_Orbital_Primitive_Coefficients(filename, veccoe);

	vec priexp(npris);
	mat pricoe(npris, nfillorb);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec rdx(npris);
	vec rdy(npris);
	vec rdz(npris);
	vec lp0(npris);
	vec lpdx(npris);
	vec lpdy(npris);
	vec lpdz(npris);
	vec norm(npris);
	vec tmpexp;
	vec tmpexpdx;
	vec tmpexpdy;
	vec tmpexpdz;

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= nfillorb - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe(j, i) = veccoe.at(npris*i + j);
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	for (int i = 0; i <= Nx - 1; i++)
	{
		for (int j = 0; j <= Ny - 1; j++)
		{
			n = 0;
			for (int k = 0; k <= Nz - 1; k++)
			{
				xx = cx + (double)i*ix;
				yy = cy + (double)j*iy;
				zz = cz + (double)k*iz;
				x1 = xx - x0;
				y1 = yy - y0;
				z1 = zz - z0;
				anglp0(npris, pritypes, x1, y1, z1, lp0);
				anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
				anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
				anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
				accsum = 0.0;
				tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));				
				for (int aa = 0; aa <= nfillorb - 1; aa++)
				{
					r0 = pricoe.col(aa) % tmpexp;
					rdx = pricoe.col(aa) % tmpexpdx;
					rdy = pricoe.col(aa) % tmpexpdy;
					rdz = pricoe.col(aa) % tmpexpdz;
					xsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdx);
					ysum = 2.0*occnums.at(aa)*accu(r0)*accu(rdy);
					zsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdz);
					accsum += xsum*xsum + ysum*ysum + zsum*zsum;
				}
				out_data << setw(14) << sqrt(accsum);
				if (n % 6 == 5) out_data << endl;
				n++;
			}
			out_data << endl;
		}
		out_data << endl;
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	occnums.clear();
}
/*****************************************************************************
convert info
******************************************************************************/
void readg09wfx::wfx2Laplaciandensity(string filename, string outdir, vector<double> veccoe)
{
	int natoms, npris;
	int nbasis, nfillorb;
	int Nx, Ny, Nz, n;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double accsum, xsum, ysum, zsum;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, occnums;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-LaplacianDensity");
	outfile.append(".cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=0" << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	//cout << "Number of Atoms " << natoms << endl;
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	//cout << "Number of Primitives " << npris << endl;
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	nbasis = getNumber_of_Occupied_Molecular_Orbitals(filename);
	nfillorb = getNumber_of_Alpha_Electrons(filename);
	if (nfillorb == 0) nfillorb = getNumber_of_Electrons(filename) / 2;
	getMolecular_Orbital_Occupation_Numbers(filename, occnums, "RCS");
	//getMolecular_Orbital_Primitive_Coefficients(filename, veccoe);

	vec priexp(npris);
	mat pricoe(npris, nfillorb);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec rdx(npris);
	vec rdy(npris);
	vec rdz(npris);
	vec rdxdx(npris);
	vec rdydy(npris);
	vec rdzdz(npris);
	vec lp0(npris);
	vec lpdx(npris);
	vec lpdy(npris);
	vec lpdz(npris);
	vec lpdxdx(npris);
	vec lpdydy(npris);
	vec lpdzdz(npris);
	vec norm(npris);
	vec tmpexp;
	vec tmpexpdx;
	vec tmpexpdy;
	vec tmpexpdz;
	vec tmpexpdxdx;
	vec tmpexpdydy;
	vec tmpexpdzdz;

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= nfillorb - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoe(j, i) = veccoe.at(npris*i + j);
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	for (int i = 0; i <= Nx - 1; i++)
	{
		for (int j = 0; j <= Ny - 1; j++)
		{
			n = 0;
			for (int k = 0; k <= Nz - 1; k++)
			{
				xx = cx + (double)i*ix;
				yy = cy + (double)j*iy;
				zz = cz + (double)k*iz;
				x1 = xx - x0;
				y1 = yy - y0;
				z1 = zz - z0;
				anglp0(npris, pritypes, x1, y1, z1, lp0);
				anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
				anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
				anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
				anglpdxdx(npris, pritypes, priexp, x1, y1, z1, lpdxdx);
				anglpdydy(npris, pritypes, priexp, x1, y1, z1, lpdydy);
				anglpdzdz(npris, pritypes, priexp, x1, y1, z1, lpdzdz);
				accsum = 0.0;
				tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				tmpexpdxdx = (lpdxdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				tmpexpdydy = (lpdydy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				tmpexpdzdz = (lpdzdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
				for (int aa = 0; aa <= nfillorb - 1; aa++)
				{
					r0 = pricoe.col(aa) % tmpexp;
					rdx = pricoe.col(aa) % tmpexpdx;
					rdy = pricoe.col(aa) % tmpexpdy;
					rdz = pricoe.col(aa) % tmpexpdz;
					rdxdx = pricoe.col(aa) % tmpexpdxdx;
					rdydy = pricoe.col(aa) % tmpexpdydy;
					rdzdz = pricoe.col(aa) % tmpexpdzdz;
					xsum = (accu(rdx)*accu(rdx) + accu(r0)*accu(rdxdx));
					ysum = (accu(rdy)*accu(rdy) + accu(r0)*accu(rdydy));
					zsum = (accu(rdz)*accu(rdz) + accu(r0)*accu(rdzdz));
					accsum += 2.0*occnums.at(aa)*(xsum + ysum + zsum);
				}
				out_data << setw(14) << accsum;
				if (n % 6 == 5) out_data << endl;
				n++;
			}
			out_data << endl;
		}
		out_data << endl;
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	pricenters.clear();
	pritypes.clear();
	occnums.clear();
}
/*****************************************************************************
convert info
choice 0 - alpha, 1 - beta, 2 - total, 3 - spin
******************************************************************************/
void readg09wfx::wfx2Laplaciandensityalphabetacube(string filename, string outdir,
	vector<double> veccoe, int choice)
{
	int natoms, npris;
	int nbasis, nfillorb_alpha, nfillorb_beta;
	int Nx, Ny, Nz, n;
	double xsum, ysum, zsum;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double accsum;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, occnums;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	if (choice == 0)
	{
		outfile.append("-LaplacianDensity-Alpha");
	}
	if (choice == 1)
	{
		outfile.append("-LaplacianDensity-Beta");
	}
	if (choice == 2)
	{
		outfile.append("-LaplacianDensity");
	}
	if (choice == 3)
	{
		outfile.append("-LaplacianDensity-Spin");
	}
	outfile.append(".cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=0" << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	getMolecular_Orbital_Occupation_Numbers(filename, occnums, "URCS");
	nbasis = getNumber_of_Occupied_Molecular_Orbitals(filename);
	nfillorb_alpha = getNumber_of_Alpha_Electrons(filename);
	nfillorb_beta = getNumber_of_Beta_Electrons(filename);
	if (nfillorb_alpha == 0) nfillorb_alpha = getNumber_of_Electrons(filename) / 2;
	if (nfillorb_beta == 0) nfillorb_beta = getNumber_of_Electrons(filename) / 2;

	vec occ_alpha(nbasis);
	vec occ_beta(nbasis);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		occ_alpha(i) = occnums.at(i);
	}
	if (choice == 1 || choice == 2 || choice == 3)
	{
		for (int i = 0; i <= nbasis - 1; i++)
		{
			occ_beta(i) = occnums.at(nbasis + i);
		}
	}

	vec priexp(npris);
	mat pricoealpha(npris, nfillorb_alpha);
	mat pricoebeta(npris, nfillorb_beta);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec rdx(npris);
	vec rdy(npris);
	vec rdz(npris);
	vec rdxdx(npris);
	vec rdydy(npris);
	vec rdzdz(npris);
	vec r0alpha(npris);
	vec r0beta(npris);
	vec lp0(npris);
	vec lpdx(npris);
	vec lpdy(npris);
	vec lpdz(npris);
	vec lpdxdx(npris); 
	vec lpdydy(npris); 
	vec lpdzdz(npris); 
	vec norm(npris);
	vec tmpexp;
	mat tmpexpdx;
	mat tmpexpdy;
	mat tmpexpdz;
	mat tmpexpdxdx;
	mat tmpexpdydy;
	mat tmpexpdzdz;

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= nfillorb_alpha - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoealpha(j, i) = veccoe.at(npris*i + j);
		}
	}
	if (choice == 1 || choice == 2 || choice == 3)
	{
		for (int i = 0; i <= nfillorb_beta - 1; i++)
		{
			for (int j = 0; j <= npris - 1; j++)
			{
				pricoebeta(j, i) = veccoe.at(npris*(nbasis + i) + j);
			}
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	if (choice == 0) // alpha
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
					anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
					anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
					anglpdxdx(npris, pritypes, priexp, x1, y1, z1, lpdxdx);
					anglpdydy(npris, pritypes, priexp, x1, y1, z1, lpdydy);
					anglpdzdz(npris, pritypes, priexp, x1, y1, z1, lpdzdz);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdxdx = (lpdxdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdydy = (lpdydy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdzdz = (lpdzdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_alpha - 1; aa++)
					{
						r0 = pricoealpha.col(aa) % tmpexp;
						rdx = pricoealpha.col(aa) % tmpexpdx;
						rdy = pricoealpha.col(aa) % tmpexpdy;
						rdz = pricoealpha.col(aa) % tmpexpdz;
						rdxdx = pricoealpha.col(aa) % tmpexpdxdx;
						rdydy = pricoealpha.col(aa) % tmpexpdydy;
						rdzdz = pricoealpha.col(aa) % tmpexpdzdz;
						xsum = (accu(rdx)*accu(rdx) + accu(r0)*accu(rdxdx));
						ysum = (accu(rdy)*accu(rdy) + accu(r0)*accu(rdydy));
						zsum = (accu(rdz)*accu(rdz) + accu(r0)*accu(rdzdz));
						accsum += 2.0*occnums.at(aa)*(xsum + ysum + zsum);
					}
					out_data << setw(14) << accsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	if (choice == 1)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
					anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
					anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
					anglpdxdx(npris, pritypes, priexp, x1, y1, z1, lpdxdx);
					anglpdydy(npris, pritypes, priexp, x1, y1, z1, lpdydy);
					anglpdzdz(npris, pritypes, priexp, x1, y1, z1, lpdzdz);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdxdx = (lpdxdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdydy = (lpdydy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdzdz = (lpdzdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_beta - 1; aa++)
					{
						r0 = pricoebeta.col(aa) % tmpexp;
						rdx = pricoebeta.col(aa) % tmpexpdx;
						rdy = pricoebeta.col(aa) % tmpexpdy;
						rdz = pricoebeta.col(aa) % tmpexpdz;
						rdxdx = pricoebeta.col(aa) % tmpexpdxdx;
						rdydy = pricoebeta.col(aa) % tmpexpdydy;
						rdzdz = pricoebeta.col(aa) % tmpexpdzdz;
						xsum = (accu(rdx)*accu(rdx) + accu(r0)*accu(rdxdx));
						ysum = (accu(rdy)*accu(rdy) + accu(r0)*accu(rdydy));
						zsum = (accu(rdz)*accu(rdz) + accu(r0)*accu(rdzdz));
						accsum += 2.0*occnums.at(aa)*(xsum + ysum + zsum);
					}
					out_data << setw(14) << accsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	if (choice == 2)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
					anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
					anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
					anglpdxdx(npris, pritypes, priexp, x1, y1, z1, lpdxdx);
					anglpdydy(npris, pritypes, priexp, x1, y1, z1, lpdydy);
					anglpdzdz(npris, pritypes, priexp, x1, y1, z1, lpdzdz);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdxdx = (lpdxdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdydy = (lpdydy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdzdz = (lpdzdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_alpha - 1; aa++)
					{
						r0 = pricoealpha.col(aa) % tmpexp;
						rdx = pricoealpha.col(aa) % tmpexpdx;
						rdy = pricoealpha.col(aa) % tmpexpdy;
						rdz = pricoealpha.col(aa) % tmpexpdz;
						rdxdx = pricoealpha.col(aa) % tmpexpdxdx;
						rdydy = pricoealpha.col(aa) % tmpexpdydy;
						rdzdz = pricoealpha.col(aa) % tmpexpdzdz;
						xsum = (accu(rdx)*accu(rdx) + accu(r0)*accu(rdxdx));
						ysum = (accu(rdy)*accu(rdy) + accu(r0)*accu(rdydy));
						zsum = (accu(rdz)*accu(rdz) + accu(r0)*accu(rdzdz));
						accsum += 2.0*occnums.at(aa)*(xsum + ysum + zsum);
					}
					for (int aa = 0; aa <= nfillorb_beta - 1; aa++)
					{
						r0 = pricoebeta.col(aa) % tmpexp;
						rdx = pricoebeta.col(aa) % tmpexpdx;
						rdy = pricoebeta.col(aa) % tmpexpdy;
						rdz = pricoebeta.col(aa) % tmpexpdz;
						rdxdx = pricoebeta.col(aa) % tmpexpdxdx;
						rdydy = pricoebeta.col(aa) % tmpexpdydy;
						rdzdz = pricoebeta.col(aa) % tmpexpdzdz;
						xsum = (accu(rdx)*accu(rdx) + accu(r0)*accu(rdxdx));
						ysum = (accu(rdy)*accu(rdy) + accu(r0)*accu(rdydy));
						zsum = (accu(rdz)*accu(rdz) + accu(r0)*accu(rdzdz));
						accsum += 2.0*occnums.at(aa)*(xsum + ysum + zsum);
					}
					out_data << setw(14) << accsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	if (choice == 3)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
					anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
					anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
					anglpdxdx(npris, pritypes, priexp, x1, y1, z1, lpdxdx);
					anglpdydy(npris, pritypes, priexp, x1, y1, z1, lpdydy);
					anglpdzdz(npris, pritypes, priexp, x1, y1, z1, lpdzdz);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdxdx = (lpdxdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdydy = (lpdydy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdzdz = (lpdzdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_alpha - 1; aa++)
					{
						r0 = pricoealpha.col(aa) % tmpexp;
						rdx = pricoealpha.col(aa) % tmpexpdx;
						rdy = pricoealpha.col(aa) % tmpexpdy;
						rdz = pricoealpha.col(aa) % tmpexpdz;
						rdxdx = pricoealpha.col(aa) % tmpexpdxdx;
						rdydy = pricoealpha.col(aa) % tmpexpdydy;
						rdzdz = pricoealpha.col(aa) % tmpexpdzdz;
						xsum = (accu(rdx)*accu(rdx) + accu(r0)*accu(rdxdx));
						ysum = (accu(rdy)*accu(rdy) + accu(r0)*accu(rdydy));
						zsum = (accu(rdz)*accu(rdz) + accu(r0)*accu(rdzdz));
						accsum += 2.0*occnums.at(aa)*(xsum + ysum + zsum);
					}
					for (int aa = 0; aa <= nfillorb_beta - 1; aa++)
					{
						r0 = pricoebeta.col(aa) % tmpexp;
						rdx = pricoebeta.col(aa) % tmpexpdx;
						rdy = pricoebeta.col(aa) % tmpexpdy;
						rdz = pricoebeta.col(aa) % tmpexpdz;
						rdxdx = pricoebeta.col(aa) % tmpexpdxdx;
						rdydy = pricoebeta.col(aa) % tmpexpdydy;
						rdzdz = pricoebeta.col(aa) % tmpexpdzdz;
						xsum = (accu(rdx)*accu(rdx) + accu(r0)*accu(rdxdx));
						ysum = (accu(rdy)*accu(rdy) + accu(r0)*accu(rdydy));
						zsum = (accu(rdz)*accu(rdz) + accu(r0)*accu(rdzdz));
						accsum -= 2.0*occnums.at(aa)*(xsum + ysum + zsum);
					}
					out_data << setw(14) << accsum;
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	occnums.clear();
	pricenters.clear();
	pritypes.clear();
}
/*****************************************************************************
convert info
choice 0 - alpha, 1 - beta, 2 - total, 3 - spin
******************************************************************************/
void readg09wfx::wfx2gradientnormdensityalphabetacube(string filename, string outdir,
	vector<double> veccoe, int choice)
{
	int natoms, npris;
	int nbasis, nfillorb_alpha, nfillorb_beta;
	int Nx, Ny, Nz, n;
	double xsum, ysum, zsum;
	double xx, yy, zz;
	double xmax, ymax, zmax;
	double xmin, ymin, zmin;
	double dx, dy, dz, ix, iy, iz;
	double cx, cy, cz;
	double accsum;
	string keyword;
	vector<int> atn, pricenters, pritypes;
	vector<double> rr, charges, vecexp, occnums;
	vector<string> words;
	ofstream out_data;
	string outfile;
	// assign keywords
	splitsentence(filename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	outfile = outdir;
	outfile.append("/");
	outfile.append(keyword);
	if (choice == 0)
	{
		outfile.append("-GradientNormDensity-Alpha");
	}
	if (choice == 1)
	{
		outfile.append("-GradientNormDensity-Beta");
	}
	if (choice == 2)
	{
		outfile.append("-GradientNormDensity");
	}
	if (choice == 3)
	{
		outfile.append("-GradientNormDensity-Spin");
	}
	outfile.append(".cub");
	cout << "write " << outfile << endl;
	out_data.open(outfile.c_str());
	out_data << showpoint << fixed;
	out_data << setprecision(6);
	out_data << " " << keyword << "   MO=0" << endl;
	out_data << " MO coefficients" << endl;

	natoms = getNumber_of_Nuclei(filename);
	getAtomic_Numbers(filename, atn);
	getNuclear_Charges(filename, charges);
	getNuclear_Cartesian_Coordinates(filename, rr);
	npris = getNumber_of_Primitives(filename);
	getPrimitive_Exponents(filename, vecexp);
	getPrimitive_Centers(filename, pricenters);
	getPrimitive_Types(filename, pritypes);
	getMolecular_Orbital_Occupation_Numbers(filename, occnums, "URCS");
	nbasis = getNumber_of_Occupied_Molecular_Orbitals(filename);
	nfillorb_alpha = getNumber_of_Alpha_Electrons(filename);
	nfillorb_beta = getNumber_of_Beta_Electrons(filename);
	if (nfillorb_alpha == 0) nfillorb_alpha = getNumber_of_Electrons(filename) / 2;
	if (nfillorb_beta == 0) nfillorb_beta = getNumber_of_Electrons(filename) / 2;

	vec occ_alpha(nbasis);
	vec occ_beta(nbasis);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		occ_alpha(i) = occnums.at(i);
	}
	if (choice == 1 || choice == 2 || choice == 3)
	{
		for (int i = 0; i <= nbasis - 1; i++)
		{
			occ_beta(i) = occnums.at(nbasis + i);
		}
	}

	vec priexp(npris);
	mat pricoealpha(npris, nfillorb_alpha);
	mat pricoebeta(npris, nfillorb_beta);
	vec x0(npris);
	vec y0(npris);
	vec z0(npris);
	vec x1(npris);
	vec y1(npris);
	vec z1(npris);
	vec r0(npris);
	vec rdx(npris);
	vec rdy(npris);
	vec rdz(npris);
	vec rdxdx(npris);
	vec rdydy(npris);
	vec rdzdz(npris);
	vec r0alpha(npris);
	vec r0beta(npris);
	vec lp0(npris);
	vec lpdx(npris);
	vec lpdy(npris);
	vec lpdz(npris);
	vec lpdxdx(npris);
	vec lpdydy(npris);
	vec lpdzdz(npris);
	vec norm(npris);
	vec tmpexp;
	mat tmpexpdx;
	mat tmpexpdy;
	mat tmpexpdz;
	mat tmpexpdxdx;
	mat tmpexpdydy;
	mat tmpexpdzdz;

	cx = cy = cz = 0.0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		cx += rr.at(3 * i);
		cy += rr.at(3 * i + 1);
		cz += rr.at(3 * i + 2);
	}
	cx = cx / (double)natoms;
	cy = cy / (double)natoms;
	cz = cz / (double)natoms;
	xmax = xmin = cx;
	ymax = ymin = cy;
	zmax = zmin = cz;
	for (int i = 0; i <= npris - 1; i++)
	{
		x0(i) = rr.at(3 * (pricenters.at(i) - 1));
		y0(i) = rr.at(3 * (pricenters.at(i) - 1) + 1);
		z0(i) = rr.at(3 * (pricenters.at(i) - 1) + 2);
		priexp(i) = -vecexp.at(i);
		if (x0(i) >= xmax) xmax = x0(i);
		if (y0(i) >= ymax) ymax = y0(i);
		if (z0(i) >= zmax) zmax = z0(i);
		if (x0(i) <= xmin) xmin = x0(i);
		if (y0(i) <= ymin) ymin = y0(i);
		if (z0(i) <= zmin) zmin = z0(i);
	}
	for (int i = 0; i <= nfillorb_alpha - 1; i++)
	{
		for (int j = 0; j <= npris - 1; j++)
		{
			pricoealpha(j, i) = veccoe.at(npris*i + j);
		}
	}
	if (choice == 1 || choice == 2 || choice == 3)
	{
		for (int i = 0; i <= nfillorb_beta - 1; i++)
		{
			for (int j = 0; j <= npris - 1; j++)
			{
				pricoebeta(j, i) = veccoe.at(npris*(nbasis + i) + j);
			}
		}
	}
	// here the codes will check if you want to generate cube just for local area
	// instead of all, which can save a lot of time.
	{
		string parfilename;
		ifstream in_data;
		mat lcrr;

		parfilename = outdir;
		parfilename.append("/local.lpar");
		in_data.open(parfilename.c_str());
		if (in_data.is_open())
		{
			in_data.close();

			lcrr.load(parfilename.c_str(), raw_ascii);
			if (lcrr.n_elem != 0 && lcrr.n_cols == 3)
			{
				cout << "You are going to generate grids of specified area." << endl;
				cx = cy = cz = 0.0;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					cx += lcrr(i, 0);
					cy += lcrr(i, 1);
					cz += lcrr(i, 2);
				}
				cx = cx / (double)(lcrr.n_rows);
				cy = cy / (double)(lcrr.n_rows);
				cz = cz / (double)(lcrr.n_rows);
				xmax = xmin = cx;
				ymax = ymin = cy;
				zmax = zmin = cz;
				for (int i = 0; i <= lcrr.n_rows - 1; i++)
				{
					if (lcrr(i, 0) >= xmax) xmax = lcrr(i, 0);
					if (lcrr(i, 1) >= ymax) ymax = lcrr(i, 1);
					if (lcrr(i, 2) >= zmax) zmax = lcrr(i, 2);
					if (lcrr(i, 0) <= xmin) xmin = lcrr(i, 0);
					if (lcrr(i, 1) <= ymin) ymin = lcrr(i, 1);
					if (lcrr(i, 2) <= zmin) zmin = lcrr(i, 2);
				}
			}
		}
	}
	double xyzstep;
	switch (quality)
	{
	case 0:
		xyzstep = 0.9;
		break;
	case 1:
		xyzstep = 0.6;
		break;
	case 2:
		xyzstep = 0.3;
		break;
	default:
		xyzstep = 0.3;
		break;
	}
	ix = iy = iz = xyzstep;
	dx = drcoe*(xmax - xmin) + pdrcoe;
	dy = drcoe*(ymax - ymin) + pdrcoe;
	dz = drcoe*(zmax - zmin) + pdrcoe;
	Nx = Ny = Nz = 40;
	if (dx > ix * Nx) Nx = doubletoint(dx / ix);
	if (dy > iy * Ny) Ny = doubletoint(dy / iy);
	if (dz > iz * Nz) Nz = doubletoint(dz / iz);
	cx = cx - xyzstep*inttodouble(Nx) / 2.0;
	cy = cy - xyzstep*inttodouble(Ny) / 2.0;
	cz = cz - xyzstep*inttodouble(Nz) / 2.0;

	out_data << setw(5) << -natoms;
	out_data << setw(12) << cx;
	out_data << setw(12) << cy;
	out_data << setw(12) << cz;
	out_data << endl;
	out_data << setw(5) << Nx;
	out_data << setw(12) << ix;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Ny;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iy;
	out_data << setw(12) << 0.0;
	out_data << endl;
	out_data << setw(5) << Nz;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << 0.0;
	out_data << setw(12) << iz;
	out_data << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(12) << charges.at(i);
		out_data << setw(12) << rr.at(3 * i);
		out_data << setw(12) << rr.at(3 * i + 1);
		out_data << setw(12) << rr.at(3 * i + 2);
		out_data << endl;
	}
	out_data << setw(5) << 1;
	out_data << setw(5) << 0 << endl;

	out_data << scientific;
	out_data << setprecision(5);
	if (choice == 0) // alpha
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
					anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
					anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
					//anglpdxdx(npris, pritypes, priexp, x1, y1, z1, lpdxdx);
					//anglpdydy(npris, pritypes, priexp, x1, y1, z1, lpdydy);
					//anglpdzdz(npris, pritypes, priexp, x1, y1, z1, lpdzdz);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_alpha - 1; aa++)
					{
						r0 = pricoealpha.col(aa) % tmpexp;
						rdx = pricoealpha.col(aa) % tmpexpdx;
						rdy = pricoealpha.col(aa) % tmpexpdy;
						rdz = pricoealpha.col(aa) % tmpexpdz;
						xsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdx);
						ysum = 2.0*occnums.at(aa)*accu(r0)*accu(rdy);
						zsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdz);
						accsum += xsum*xsum + ysum*ysum + zsum*zsum;
					}
					out_data << setw(14) << sqrt(accsum);
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	if (choice == 1)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
					anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
					anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
					//anglpdxdx(npris, pritypes, priexp, x1, y1, z1, lpdxdx);
					//anglpdydy(npris, pritypes, priexp, x1, y1, z1, lpdydy);
					//anglpdzdz(npris, pritypes, priexp, x1, y1, z1, lpdzdz);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_beta - 1; aa++)
					{
						r0 = pricoebeta.col(aa) % tmpexp;
						rdx = pricoebeta.col(aa) % tmpexpdx;
						rdy = pricoebeta.col(aa) % tmpexpdy;
						rdz = pricoebeta.col(aa) % tmpexpdz;
						xsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdx);
						ysum = 2.0*occnums.at(aa)*accu(r0)*accu(rdy);
						zsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdz);
						accsum += xsum*xsum + ysum*ysum + zsum*zsum;
					}
					out_data << setw(14) << sqrt(accsum);
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	if (choice == 2)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
					anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
					anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
					//anglpdxdx(npris, pritypes, priexp, x1, y1, z1, lpdxdx);
					//anglpdydy(npris, pritypes, priexp, x1, y1, z1, lpdydy);
					//anglpdzdz(npris, pritypes, priexp, x1, y1, z1, lpdzdz);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_alpha - 1; aa++)
					{
						r0 = pricoealpha.col(aa) % tmpexp;
						rdx = pricoealpha.col(aa) % tmpexpdx;
						rdy = pricoealpha.col(aa) % tmpexpdy;
						rdz = pricoealpha.col(aa) % tmpexpdz;
						xsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdx);
						ysum = 2.0*occnums.at(aa)*accu(r0)*accu(rdy);
						zsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdz);
						accsum += xsum*xsum + ysum*ysum + zsum*zsum;
					}
					out_data << setw(14) << sqrt(accsum);
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}
	if (choice == 3)
	{
		for (int i = 0; i <= Nx - 1; i++)
		{
			for (int j = 0; j <= Ny - 1; j++)
			{
				n = 0;
				for (int k = 0; k <= Nz - 1; k++)
				{
					xx = cx + (double)i*ix;
					yy = cy + (double)j*iy;
					zz = cz + (double)k*iz;
					x1 = xx - x0;
					y1 = yy - y0;
					z1 = zz - z0;
					anglp0(npris, pritypes, x1, y1, z1, lp0);
					anglpdx(npris, pritypes, priexp, x1, y1, z1, lpdx);
					anglpdy(npris, pritypes, priexp, x1, y1, z1, lpdy);
					anglpdz(npris, pritypes, priexp, x1, y1, z1, lpdz);
					//anglpdxdx(npris, pritypes, priexp, x1, y1, z1, lpdxdx);
					//anglpdydy(npris, pritypes, priexp, x1, y1, z1, lpdydy);
					//anglpdzdz(npris, pritypes, priexp, x1, y1, z1, lpdzdz);
					accsum = 0.0;
					tmpexp = (lp0%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdx = (lpdx%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdy = (lpdy%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					tmpexpdz = (lpdz%exp(priexp % (x1%x1 + y1%y1 + z1%z1)));
					for (int aa = 0; aa <= nfillorb_alpha - 1; aa++)
					{
						r0 = pricoealpha.col(aa) % tmpexp;
						rdx = pricoealpha.col(aa) % tmpexpdx;
						rdy = pricoealpha.col(aa) % tmpexpdy;
						rdz = pricoealpha.col(aa) % tmpexpdz;
						xsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdx);
						ysum = 2.0*occnums.at(aa)*accu(r0)*accu(rdy);
						zsum = 2.0*occnums.at(aa)*accu(r0)*accu(rdz);
						accsum += xsum*xsum + ysum*ysum + zsum*zsum;
					}
					out_data << setw(14) << sqrt(accsum);
					if (n % 6 == 5) out_data << endl;
					n++;
				}
				out_data << endl;
			}
			out_data << endl;
		}
	}

	out_data.close();
	atn.clear();
	rr.clear();
	vecexp.clear();
	charges.clear();
	atn.clear();
	occnums.clear();
	pricenters.clear();
	pritypes.clear();
}