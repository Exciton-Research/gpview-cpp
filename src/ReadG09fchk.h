/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _readg09fchk_h_
#define _readg09fchk_h_
#include "header.h"

using namespace std;
using namespace arma;
/*****************************************************************************
Read the g09 fchk file.
******************************************************************************/
class readg09fchk {
public:
	readg09fchk();
	~readg09fchk();
	int getCharge(string filename);
	int getMultiplicity(string filename);
	int getNumber_of_atoms(string filename);
	int getNumber_of_electrons(string filename);
	int getNumber_of_alpha_electrons(string filename);
	int getNumber_of_beta_electrons(string filename);
	int getNumber_of_basis_functions(string filename);
	int getNumber_of_contracted_shells(string filename);
	int getNumber_of_primitive_shells(string filename);
	void getAtomicNumbers(string filename, vector<int>&);
	void getNuclearCharges(string filename, vector<double>&);
	void getCurrentCoordinates(string filename, vector<double>&);
	void getIntegeratomicweights(string filename, vector<int>&);
	void getRealatomicweights(string filename, vector<double>&);
	void getShelltypes(string filename, vector<int>&);
	void getNumberofprimitivespershell(string filename, vector<int>&);
	void getShelltoatommap(string filename, vector<int>&);
	void getPrimitiveexponents(string filename, vector<double>&);
	void getContractioncoefficients(string filename, vector<double>&);
	void getSPContractioncoefficients(string filename, vector<double>&);
	void getCoordinatesofeachshell(string filename, vector<double>&);
	void getConstraintStructure(string filename, vector<double>&);
	double getVirialRatio(string filename);
	double getSCFEnergy(string filename);
	double getCISEnergy(string filename);
	double getTotalEnergy(string filename);
	double getPostSCFwavefunctionnorm(string filename);
	double getRMSForce(string filename);
	double getRMSDensity(string filename);
	void getAlphaOrbitalEnergies(string filename, vector<double>&);
	void getAlphaMOcoefficients(string filename, vector<double>&);
	void getBetaOrbitalEnergies(string filename, vector<double>&);
	void getBetaMOcoefficients(string filename, vector<double>&);
	void getTotalSCFDensity(string filename, vector<double>&);
	void getSpinSCFDensity(string filename, vector<double>&);
	void getTotalCIRho1Density(string filename, vector<double>&);
	void getTotalCIDensity(string filename, vector<double>&);
	void getQEqcouplingtensors(string filename, vector<double>&);
	void getMullikenCharges(string filename, vector<double>&);
	void getCartesianGradient(string filename, vector<double>&);
	void getDipoleMoment(string filename, vector<double>&);
	void getETranstatevalues(string filename, vector<double>&);
	// write to file at the same time.
	void CurrentCoordinates2xyz(string filename, string outdir);
	void CurrentCoordinates2gjf(string filename, string outdir);
	void WriteMullikenCharges(string filename, string outdir);
	// RCS Restrict Closed Shell
	void fchk2wfxRestrictClosedShell(string filename, string outdir);
	void ntofchk2wfx(string filename, string outdir, string keyword, mat, vec, string spintypekw);
	void computentoRCS(string fchkfilename, string logfilename, string path);
	void computeNO(string fchkfilename, string logfilename, string path);
	void computerhoNO(string fchkfilename, string logfilename, string path);
	void computeNDO(string fchkfilename, string logfilename, string path);
	void computerhoNDO(string fchkfilename, string logfilename, string path);
	void NTOvecconvert(string fchkfilename, string path);
	void computeNTObyTDMAO(string fchkfilename, string logfilename, string path);
	// Unrestrict Closed Shell
	void fchk2wfxUnrestrictClosedShell(string filename, string outdir);
	void ntofchk2wfxURCS(string filename, string outdir, string keyword, mat, vec, mat, vec, string spintypekw);
	void computentoURCS(string fchkfilename, string logfilename, string path);
	void computerhoNOURCS(string fchkfilename, string logfilename, string path);
	void computerhoNDOURCS(string fchkfilename, string logfilename, string path);
	void NTOvecconvertURCS(string fchkfilename, string path);
	void computeNTObyTDMAOURCS(string fchkfilename, string logfilename, string path);
private:

};

#endif