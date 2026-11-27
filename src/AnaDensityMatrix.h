/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _anadensitymatrix_h_
#define _anadensitymatrix_h_
#include "header.h"

using namespace std;
using namespace arma;

class anadensitymatrix {
public:
	anadensitymatrix();
	~anadensitymatrix();
	// transition Density Matrix
	void getChargeTransferNumberMatrix(string tdmfilename, string fchkfile, string ssfilename, string outpath, int option); 
	// Charge Transfer Number Matrix
	void getSimplifiedTDM(string tdmfilename, string fchkfile, string outpath, int option);//Contracted TDM
	void getTDMSVD(string tdmfilename, string fchkfile, string outpath);// Not Use
	void getNTOSVD(string tdmfilename, string fchkfile, string outpath);// Not Use
	// Density Matrix
	void computeMayerBondOrder(string ssfilename, string dmafilename, string dmbfilename, string fchkfilename, string outpath, int option);
private:
};

#endif