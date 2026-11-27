/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "WriteG09Cube.h"

using namespace std;
/*****************************************************************************
Constructor
******************************************************************************/
WriteGaussianCube::WriteGaussianCube()
{

}
/*****************************************************************************
Destructor
******************************************************************************/
WriteGaussianCube::~WriteGaussianCube()
{
	return;
}
/*****************************************************************************
Begin to write
******************************************************************************/
void WriteGaussianCube::WriteCubeFile(int AUlabel, vector<double>& gridscalar, double scalefactor)
{
	ofstream out_data;

	out_data.open(FileName.c_str());
	out_data << fixed << showpoint;
	if (keywords.at(0) == "mo" || keywords.at(0) == "MO")
	{
		out_data << "Title Card Required " << keywords.at(0) << "=" << keywords.at(1) << endl;
	}
	else
	{
		out_data << "Title Card Required " << "=" << endl;
	}
	out_data << outputinform << endl;
	switch (AUlabel)
	{
	case 0:
		out_data << setw(5) << iflag << setw(16) << center.at(0)*CON_AU_LEN << setw(16) << center.at(1)*CON_AU_LEN
			<< setw(16) << center.at(2)*CON_AU_LEN << endl;
		out_data << setw(5) << N1sign*griddim.at(0) << setw(16) << IX.at(0)*CON_AU_LEN << setw(16)
			<< IY.at(0)*CON_AU_LEN << setw(16) << IZ.at(0)*CON_AU_LEN << endl;
		out_data << setw(5) << griddim.at(1) << setw(16) << IX.at(1)*CON_AU_LEN << setw(16)
			<< IY.at(1)*CON_AU_LEN << setw(16) << IZ.at(1)*CON_AU_LEN << endl;
		out_data << setw(5) << griddim.at(2) << setw(16) << IX.at(2)*CON_AU_LEN << setw(16)
			<< IY.at(2)*CON_AU_LEN << setw(16) << IZ.at(2)*CON_AU_LEN << endl;
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << setw(5) << atn.at(i);
			out_data << setw(16) << charge.at(i);
			out_data << setw(16) << xx.at(i)*CON_AU_LEN;
			out_data << setw(16) << yy.at(i)*CON_AU_LEN;
			out_data << setw(16) << zz.at(i)*CON_AU_LEN;
			out_data << endl;
		}
		break;
	case 1:
		out_data << setw(5) << iflag << setw(16) << center.at(0)/CON_AU_LEN << setw(16) << center.at(1)/CON_AU_LEN
			<< setw(16) << center.at(2)/CON_AU_LEN << endl;
		out_data << setw(5) << N1sign*griddim.at(0) << setw(16) << IX.at(0)/CON_AU_LEN << setw(16)
			<< IY.at(0)/CON_AU_LEN << setw(16) << IZ.at(0)/CON_AU_LEN << endl;
		out_data << setw(5) << griddim.at(1) << setw(16) << IX.at(1)/CON_AU_LEN << setw(16)
			<< IY.at(1)/CON_AU_LEN << setw(16) << IZ.at(1)/CON_AU_LEN << endl;
		out_data << setw(5) << griddim.at(2) << setw(16) << IX.at(2)/CON_AU_LEN << setw(16)
			<< IY.at(2)/CON_AU_LEN << setw(16) << IZ.at(2)/CON_AU_LEN << endl;
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << setw(5) << atn.at(i);
			out_data << setw(16) << charge.at(i);
			out_data << setw(16) << xx.at(i)/CON_AU_LEN;
			out_data << setw(16) << yy.at(i)/CON_AU_LEN;
			out_data << setw(16) << zz.at(i)/CON_AU_LEN;
			out_data << endl;
		}
		break;
	default:
		out_data << setw(5) << iflag << setw(16) << center.at(0) << setw(16) << center.at(1)
			<< setw(16) << center.at(2) << endl;
		out_data << setw(5) << N1sign*griddim.at(0) << setw(16) << IX.at(0) << setw(16)
			<< IY.at(0) << setw(16) << IZ.at(0) << endl;
		out_data << setw(5) << griddim.at(1) << setw(16) << IX.at(1) << setw(16)
			<< IY.at(1) << setw(16) << IZ.at(1) << endl;
		out_data << setw(5) << griddim.at(2) << setw(16) << IX.at(2) << setw(16)
			<< IY.at(2) << setw(16) << IZ.at(2) << endl;
		for (int i = 0; i <= natoms - 1; i++)
		{
			out_data << setw(5) << atn.at(i);
			out_data << setw(16) << charge.at(i);
			out_data << setw(16) << xx.at(i);
			out_data << setw(16) << yy.at(i);
			out_data << setw(16) << zz.at(i);
			out_data << endl;
		}
		break;
	}

	if (keywords.at(0) == "mo" || keywords.at(0) == "MO")
	{
		out_data << setw(5) << "1" << setw(5) << "1" << endl;
	}
	out_data << scientific;
	int m = 0;
	switch (AUlabel)
	{
	case 2:
		for (int i = 0; i <= griddim.at(0) - 1; i++)
		{
			for (int j = 0; j <= griddim.at(1) - 1; j++)
			{
				for (int k = 0; k <= griddim.at(2) - 1; k++)
				{

					out_data << setw(16) << gridscalar.at(m)*gridscalar.at(m);
					if ((k + 1) % 6 == 0) out_data << endl;
					m++;
				}
				out_data << endl;
			}
		}
		break;
	case 3:
		for (int i = 0; i <= griddim.at(0) - 1; i++)
		{
			for (int j = 0; j <= griddim.at(1) - 1; j++)
			{
				for (int k = 0; k <= griddim.at(2) - 1; k++)
				{

					out_data << setw(16) << gridscalar.at(m)*scalefactor;
					if ((k + 1) % 6 == 0) out_data << endl;
					m++;
				}
				out_data << endl;
			}
		}
		break;
	default:
		for (int i = 0; i <= griddim.at(0) - 1; i++)
		{
			for (int j = 0; j <= griddim.at(1) - 1; j++)
			{
				for (int k = 0; k <= griddim.at(2) - 1; k++)
				{

					out_data << setw(16) << gridscalar.at(m);
					if ((k + 1) % 6 == 0) out_data << endl;
					m++;
				}
				out_data << endl;
			}
		}
		break;
	}
	
	out_data.close();
}
/*****************************************************************************
Begin to write
******************************************************************************/
void WriteGaussianCube::WriteOperaCubesFile(int AUlabel, vector<double>& gridscalar1, vector<double>& gridscalar2)
{
	ofstream out_data;

	out_data.open(FileName.c_str());
	out_data << fixed << showpoint;
	if (keywords.at(0) == "mo" || keywords.at(0) == "MO")
	{
		out_data << "Title Card Required " << keywords.at(0) << "=" << keywords.at(1) << endl;
	}
	else
	{
		out_data << "Title Card Required " << "=" << endl;
	}
	out_data << outputinform << endl;
	out_data << setw(5) << iflag << setw(16) << center.at(0) << setw(16) << center.at(1)
		<< setw(16) << center.at(2) << endl;
	out_data << setw(5) << N1sign*griddim.at(0) << setw(16) << IX.at(0) << setw(16)
		<< IY.at(0) << setw(16) << IZ.at(0) << endl;
	out_data << setw(5) << griddim.at(1) << setw(16) << IX.at(1) << setw(16)
		<< IY.at(1) << setw(16) << IZ.at(1) << endl;
	out_data << setw(5) << griddim.at(2) << setw(16) << IX.at(2) << setw(16)
		<< IY.at(2) << setw(16) << IZ.at(2) << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(16) << charge.at(i);
		out_data << setw(16) << xx.at(i);
		out_data << setw(16) << yy.at(i);
		out_data << setw(16) << zz.at(i);
		out_data << endl;
	}
	if (keywords.at(0) == "mo" || keywords.at(0) == "MO")
	{
		out_data << setw(5) << "1" << setw(5) << "1" << endl;
	}
	out_data << scientific;
	int m = 0;
	switch (AUlabel)
	{
	case 0:
		for (int i = 0; i <= griddim.at(0) - 1; i++)
		{
			for (int j = 0; j <= griddim.at(1) - 1; j++)
			{
				for (int k = 0; k <= griddim.at(2) - 1; k++)
				{
					out_data << setw(16) << gridscalar1.at(m) - gridscalar2.at(m);
					if ((k + 1) % 6 == 0) out_data << endl;
					m++;
				}
				out_data << endl;
			}
		}
		break;
	case 1:
		for (int i = 0; i <= griddim.at(0) - 1; i++)
		{
			for (int j = 0; j <= griddim.at(1) - 1; j++)
			{
				for (int k = 0; k <= griddim.at(2) - 1; k++)
				{
					out_data << setw(16) << gridscalar1.at(m) + gridscalar2.at(m);
					if ((k + 1) % 6 == 0) out_data << endl;
					m++;
				}
				out_data << endl;
			}
		}
		break;
	default:
		for (int i = 0; i <= griddim.at(0) - 1; i++)
		{
			for (int j = 0; j <= griddim.at(1) - 1; j++)
			{
				for (int k = 0; k <= griddim.at(2) - 1; k++)
				{
					out_data << setw(16) << gridscalar1.at(m);
					if ((k + 1) % 6 == 0) out_data << endl;
					m++;
				}
				out_data << endl;
			}
		}
		break;
	}

	out_data.close();
}
/*****************************************************************************
Begin to write
NCI plot
Reduced Density Gradient
******************************************************************************/
void WriteGaussianCube::WriteCubeNCIRDGFile(vector<double>& gridscalar1, vector<double>& gridscalar2)
{
	ofstream out_data;

	out_data.open(FileName.c_str());
	out_data << fixed << showpoint;
	if (keywords.at(0) == "mo" || keywords.at(0) == "MO")
	{
		out_data << "Title Card Required " << keywords.at(0) << "=" << keywords.at(1) << endl;
	}
	else
	{
		out_data << "Title Card Required " << "=" << endl;
	}
	out_data << outputinform << endl;
	out_data << setw(5) << iflag << setw(16) << center.at(0) << setw(16) << center.at(1)
		<< setw(16) << center.at(2) << endl;
	out_data << setw(5) << N1sign*griddim.at(0) << setw(16) << IX.at(0) << setw(16)
		<< IY.at(0) << setw(16) << IZ.at(0) << endl;
	out_data << setw(5) << griddim.at(1) << setw(16) << IX.at(1) << setw(16)
		<< IY.at(1) << setw(16) << IZ.at(1) << endl;
	out_data << setw(5) << griddim.at(2) << setw(16) << IX.at(2) << setw(16)
		<< IY.at(2) << setw(16) << IZ.at(2) << endl;
	for (int i = 0; i <= natoms - 1; i++)
	{
		out_data << setw(5) << atn.at(i);
		out_data << setw(16) << charge.at(i);
		out_data << setw(16) << xx.at(i);
		out_data << setw(16) << yy.at(i);
		out_data << setw(16) << zz.at(i);
		out_data << endl;
	}
	if (keywords.at(0) == "mo" || keywords.at(0) == "MO")
	{
		out_data << setw(5) << "1" << setw(5) << "1" << endl;
	}
	// write gridscalar
	int m = 0;
	out_data << scientific;
	for (int i = 0; i <= griddim.at(0) - 1; i++)
	{
		for (int j = 0; j <= griddim.at(1) - 1; j++)
		{
			for (int k = 0; k <= griddim.at(2) - 1; k++)
			{
				out_data << setw(16) 
					<< 0.16162045967399552 * gridscalar1.at(m) / pow(abs(gridscalar2.at(m)), 4.0 / 3.0);
				if ((k + 1) % 6 == 0) out_data << endl;
				m++;
			}
			out_data << endl;
		}
	}
	out_data.close();
}
