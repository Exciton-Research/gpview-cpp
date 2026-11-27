/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _readg09wfx_h_
#define _readg09wfx_h_
#include "header.h"

using namespace std;
using namespace arma;
/*****************************************************************************
read g09 wfx file.
******************************************************************************/
class readg09wfx {
public:
	readg09wfx();
	~readg09wfx();
	string getkeywords(string filename);
	int getNumber_of_Nuclei(string filename);
	int getNumber_of_Occupied_Molecular_Orbitals(string filename);
	int getNumber_of_Perturbations(string filename);
	int getNet_Charge(string filename);
	int getNumber_of_Electrons(string filename);
	int getNumber_of_Alpha_Electrons(string filename);
	int getNumber_of_Beta_Electrons(string filename);
	int getElectronic_Spin_Multiplicity(string filename);
	int getNumber_of_Core_Electrons(string filename);
	void getNuclear_Names(string filename, vector<string>&);
	void getAtomic_Numbers(string filename, vector<int>&);
	void getNuclear_Charges(string filename, vector<double>&);
	void getNuclear_Cartesian_Coordinates(string filename, vector<double>&);
	int getNumber_of_Primitives(string filename);
	void getPrimitive_Centers(string filename, vector<int>&);
	void getPrimitive_Types(string filename, vector<int>&);
	void getPrimitive_Exponents(string filename, vector<double>&);
	void getMolecular_Orbital_Occupation_Numbers(string filename, vector<double>&, string);
	void getMolecular_Orbital_Energies(string filename, vector<double>&, string);
	void getMolecular_Orbital_Spin_Types(string filename, vector<string>&);
	void getMolecular_Orbital_Primitive_Coefficients(string filename, vector<double>&, int);
	double getTotalEnergy(string filename);
	double getVirial_Ratio(string filename);
	// convert
	// RCS
	void Coordinates2xyz(string filename, string outdir);
	void Coordinates2gjf(string filename, string outdir);
	void wfx2orbcube(string filename, string outdir, int orboption, vector<double> veccoe); // Any
	void wfx2totaldensitycube(string filename, string outdir, vector<double> veccoe, string methodoption); // Closed Shell System
	void wfx2NTOHoleParticledensitycube(string filename, string outdir, int, vector<double> veccoe);
	void wfx2NTOTransitiondensitycube(string filename, string outdir, int, vector<double> veccoe);
	void wfx2NTOHoleParticledensityFullcube(string filename, string outdir, int, vector<double> veccoe);
	void wfx2NTOTransitiondensityFullcube(string filename, string outdir, vector<double> veccoe);
	void wfx2NDOAttDetdensitycube(string filename, string outdir, int, vector<double> veccoe);
	// URCS
	void wfx2totaldensityalphabetacube(string filename, string outdir, vector<double> veccoe, int choice, string methodoption);
	void wfx2NTOHoleParticledensityalphabetatotalspin(string filename, string outdir, string option, 
		string spinoption, string denoption, vector<double> veccoe);
	void wfx2NDOAttDetdensitycubealphabetatotalspin(string filename, string outdir, string option, 
		string spinoption, vector<double> veccoe);
	void wfx2Gradientdensity(string filename, string outdir, vector<double> veccoe); // closed shell system
	void wfx2Laplaciandensity(string filename, string outdir, vector<double> veccoe); // closed shell system
	void wfx2gradientnormdensityalphabetacube(string filename, string outdir, vector<double> veccoe, int choice);
	void wfx2Laplaciandensityalphabetacube(string filename, string outdir, vector<double> veccoe, int choice);
	// variables
	int quality = 2;
private:
	const double drcoe = 1.0;
	const double pdrcoe = 9.0;
	const double cutoffcoe = 0.0001;
	void anglp0(int npris, vector<int> pritypes, vec x1, vec y1, vec z1, vec& lp0);
	void anglpdx(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdx);
	void anglpdy(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdy);
	void anglpdz(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdz);
	void anglpdxdx(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdxdx);
	void anglpdydy(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdydy);
	void anglpdzdz(int npris, vector<int> pritypes, vec priexp, vec x1, vec y1, vec z1, vec& lpdzdz);
};

#endif
