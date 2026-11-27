/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#include "GenFunc.h"
#include "AnaDensityMatrix.h"
#include "ReadG09fchk.h"

using namespace std;
using namespace arma;
/******************************************************************************
Constructor
******************************************************************************/
anadensitymatrix::anadensitymatrix()
{
	
};
/******************************************************************************
Destructor
******************************************************************************/
anadensitymatrix::~anadensitymatrix()
{

};
/******************************************************************************
Claculate Charge Transfer Number Matrix
******************************************************************************/
void anadensitymatrix::getChargeTransferNumberMatrix(string tdmfilename,
	string fchkfile, string ssfilename, string outpath, int option)
{
	ifstream in_data;
	double getsome;
	mat S, A;
	vector<int> vec0, vec1, vec2, vec3;
	vector<int> sep1, sep2;
	vector<string> words;
	int num1, num2;
	double num3, num4, sum;
	string keyword, outfile;
	int natoms, nbasis;

	// get the keyword for output files.
	splitsentence(tdmfilename, words, "\\/.");
	keyword = words.at(words.size() - 2);
	// load transition density matrix
	A.load(tdmfilename.c_str(), raw_ascii);
	// load overlap matrix
	S.zeros(A.n_rows, A.n_rows);
	in_data.open(ssfilename.c_str());
	for (int i = 0; i <= A.n_rows - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getsome;
			S.at(i, j) = getsome;
			S.at(j, i) = getsome;
		}
	}
	in_data.close();
	// part 1
	// CT number matrix AO
	mat B1 = A * S;
	mat B2 = S * A;
	mat B3 = B1 % B2;
	sum = accu(B3);
	cout << "Sum of all elements (AO matrix) is " << sum << endl;
	// save the CT matrix AO to file.
	if (option == 0)
	{
		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-AO.txt");
		cout << "write " << outfile << endl;
		B3.save(outfile.c_str(), raw_ascii);
	}
	// part 2
	// load fchk file
	readg09fchk myread;
	natoms = myread.getNumber_of_atoms(fchkfile);
	cout << "Number of Atoms is " << natoms << endl;
	nbasis = myread.getNumber_of_basis_functions(fchkfile);
	cout << "Number of Basis Functions is " << nbasis << endl;
	myread.getShelltoatommap(fchkfile, vec1);
	myread.getShelltypes(fchkfile, vec2);
	// calculate the partition
	num2 = 0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		num1 = 0;
		sep1.push_back(num2);
		for (int j = 0; j <= vec1.size() - 1; j++)
		{
			if (vec1.at(j) == i + 1)
			{
				// 0=s, 1=p, -1=sp, 2=6d, -2=5d, 3=10f, -3=7f
				if (vec2.at(j) == 0) num1 += 1;
				if (vec2.at(j) == 1) num1 += 3;
				if (vec2.at(j) == -1) num1 += 4;
				if (vec2.at(j) == 2) num1 += 6;
				if (vec2.at(j) == -2) num1 += 5;
				if (vec2.at(j) == 3) num1 += 10;
				if (vec2.at(j) == -3) num1 += 7;
			}
		}
		num2 += num1;
		sep2.push_back(num1);
	}
	// CT matrix Atom
	mat B4;
	B4.zeros(natoms, natoms);
	for (int i = 0; i <= natoms - 1; i++)
	{
		for (int j = 0; j <= natoms - 1; j++)
		{
			num3 = 0.0;
			for (int m = 0; m <= sep2.at(i) - 1; m++)
			{
				for (int n = 0; n <= sep2.at(j) - 1; n++)
				{
					num3 += B3(sep1.at(i) + m, sep1.at(j) + n);
				}
			}
			B4(i, j) = num3;
		}
	}
	sum = accu(B4);
	cout << "Sum of all elements (AT matrix) is " << sum << endl;
	// save the CT matrix AT to file.
	if (option == 0)
	{
		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-AT.txt");
		cout << "write " << outfile << endl;
		B4.save(outfile.c_str(), raw_ascii);
	}
	vec atlb(nbasis);
	for (int i = 0; i <= natoms - 1; i++)
	{
		for (int j = 0; j <= sep2.at(i) - 1; j++)
		{
			atlb(sep1.at(i) + j) = i + i;
		}
	}
	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-ATLB.txt");
	cout << "write " << outfile << endl;
	atlb.save(outfile.c_str(), raw_ascii);
	// part 3
	// CT matrix for only heavy atoms.
	mat B5;
	myread.getAtomicNumbers(fchkfile, vec0);
	for (int i = 0; i <= natoms - 1; i++)
	{
		if (vec0.at(i) != 1)
		{
			vec3.push_back(i);
		}
	}
	B5.zeros(vec3.size(), vec3.size());
	for (int i = 0; i <= vec3.size() - 1; i++)
	{
		for (int j = 0; j <= vec3.size() - 1; j++)
		{
			B5(i, j) = B4(vec3.at(i), vec3.at(j));
		}
	}
	sum = accu(B5);
	cout << "Sum of all elements (ATH matrix) is " << sum << endl;
	// save the CT matrix AT to file.
	if (option == 0)
	{
		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH.txt");
		cout << "write " << outfile << endl;
		B5.save(outfile.c_str(), raw_ascii);
	}
	// part 4
	// covariance matrix COV
	/*
	if (option == 1)
	{
	mat B6 = cov(B5, B5);
	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-ATH-COV.txt");
	cout << "write " << outfile << endl;
	B6.save(outfile.c_str(), raw_ascii);
	}
	*/
	// part5
	// correlation matrix COR
	/*
	if (option == 1)
	{
	mat B7 = cor(B5, B5);
	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-ATH-COR.txt");
	cout << "write " << outfile << endl;
	B7.save(outfile.c_str(), raw_ascii);
	}
	*/
	// part 6
	// covariance matrix COV
	/*
		if (option == 1)
	{
		mat B8 = cov(trans(B5), trans(B5));
		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-TCOV.txt");
		cout << "write " << outfile << endl;
		B8.save(outfile.c_str(), raw_ascii);
	}
	*/
	// part7
	// correlation matrix COR
	/*
	if (option == 1)
	{
	mat B9 = cor(trans(B5), trans(B5));
	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-ATH-TCOR.txt");
	cout << "write " << outfile << endl;
	B9.save(outfile.c_str(), raw_ascii);
	}
	*/
	// part 8
	// sqrt of each element.
	mat B10;
	if (option == 0)
	{
		B10 = sqrt(abs(B5));
		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-SQRT.txt");
		cout << "write " << outfile << endl;
		B10.save(outfile.c_str(), raw_ascii);
	}
	/*
		if (option == 4)
	{
		mat coeff;
		mat score;
		vec latent;
		vec tsquared;

		princomp(coeff, score, latent, tsquared, B10);

		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-SQRT-PCA-coeff.txt");
		cout << "write " << outfile << endl;
		coeff.save(outfile.c_str(), raw_ascii);

		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-SQRT-PCA-score.txt");
		cout << "write " << outfile << endl;
		score.save(outfile.c_str(), raw_ascii);

		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-SQRT-PCA-tsquared.txt");
		cout << "write " << outfile << endl;
		tsquared.save(outfile.c_str(), raw_ascii);

		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-SQRT-PCA-latent.txt");
		cout << "write " << outfile << endl;
		latent.save(outfile.c_str(), raw_ascii);
	}
	if (option == 4)
	{
		mat coeff;
		mat score;
		vec latent;
		vec tsquared;
		// transpose b10
		princomp(coeff, score, latent, tsquared, trans(B10));

		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-SQRT-trans-PCA-coeff.txt");
		cout << "write " << outfile << endl;
		coeff.save(outfile.c_str(), raw_ascii);

		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-SQRT-trans-PCA-score.txt");
		cout << "write " << outfile << endl;
		score.save(outfile.c_str(), raw_ascii);

		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-SQRT-trans-PCA-tsquared.txt");
		cout << "write " << outfile << endl;
		tsquared.save(outfile.c_str(), raw_ascii);

		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-ATH-SQRT-trans-PCA-latent.txt");
		cout << "write " << outfile << endl;
		latent.save(outfile.c_str(), raw_ascii);
	}
	*/
	vec1.clear();
	vec2.clear();
	vec0.clear();
	vec3.clear();
	sep1.clear();
	sep2.clear();
	words.clear();
}
/******************************************************************************
Claculate Contracted Transition Density Matrix
Contracted TDM
******************************************************************************/
void anadensitymatrix::getSimplifiedTDM(string tdmfilename, string fchkfile, 
	string outpath, int option)
{
	ifstream in_data;
	double getsome;
	mat A;
	vector<int> vec0, vec1, vec2, vec3;
	vector<int> sep1, sep2;
	vector<string> words;
	int num1, num2;
	double num3, num4, sum;
	string keyword, outfile;
	int natoms, nbasis;

	// get the keyword for output files.
	splitsentence(tdmfilename, words, "\\/.");
	keyword = words.at(words.size() - 2);
	// load transition density matrix
	A.load(tdmfilename.c_str(), raw_ascii);
	// part 1
	// CT number matrix AO
	mat B3;
	if (option == 1)
	{
		B3 = A % A;
		keyword.append("-m1");
	}
	if (option == 2)
	{
		B3 = abs(A);
		keyword.append("-m2");
	}
	sum = accu(B3);
	cout << "Sum of all elements (AO matrix) is " << sum << endl;
	// part 2
	// load fchk file
	readg09fchk myread;
	natoms = myread.getNumber_of_atoms(fchkfile);
	cout << "Number of Atoms is " << natoms << endl;
	nbasis = myread.getNumber_of_basis_functions(fchkfile);
	cout << "Number of Basis Functions is " << nbasis << endl;
	myread.getShelltoatommap(fchkfile, vec1);
	myread.getShelltypes(fchkfile, vec2);
	// calculate the partition
	num2 = 0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		num1 = 0;
		sep1.push_back(num2);
		for (int j = 0; j <= vec1.size() - 1; j++)
		{
			if (vec1.at(j) == i + 1)
			{
				// 0=s, 1=p, -1=sp, 2=6d, -2=5d, 3=10f, -3=7f
				if (vec2.at(j) == 0) num1 += 1;
				if (vec2.at(j) == 1) num1 += 3;
				if (vec2.at(j) == -1) num1 += 4;
				if (vec2.at(j) == 2) num1 += 6;
				if (vec2.at(j) == -2) num1 += 5;
				if (vec2.at(j) == 3) num1 += 10;
				if (vec2.at(j) == -3) num1 += 7;
			}
		}
		num2 += num1;
		sep2.push_back(num1);
	}
	// CT matrix Atom
	mat B4;
	B4.zeros(natoms, natoms);
	for (int i = 0; i <= natoms - 1; i++)
	{
		for (int j = 0; j <= natoms - 1; j++)
		{
			num3 = 0.0;
			for (int m = 0; m <= sep2.at(i) - 1; m++)
			{
				for (int n = 0; n <= sep2.at(j) - 1; n++)
				{
					num3 += B3(sep1.at(i) + m, sep1.at(j) + n);
				}
			}
			if (option == 1)
			{
				B4(i, j) = sqrt(num3);
			}
			if (option == 2)
			{
				B4(i, j) = num3;
			}
		}
	}
	sum = accu(B4);
	cout << "Sum of all elements (AT matrix) is " << sum << endl;
	// save the CT matrix AT to file.
	{
		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-S-AT.txt");
		cout << "write " << outfile << endl;
		B4.save(outfile.c_str(), raw_ascii);
	}
	// part 3
	// CT matrix for only heavy atoms.
	mat B5;
	myread.getAtomicNumbers(fchkfile, vec0);
	for (int i = 0; i <= natoms - 1; i++)
	{
		if (vec0.at(i) != 1)
		{
			vec3.push_back(i);
		}
	}
	B5.zeros(vec3.size(), vec3.size());
	for (int i = 0; i <= vec3.size() - 1; i++)
	{
		for (int j = 0; j <= vec3.size() - 1; j++)
		{
			B5(i, j) = B4(vec3.at(i), vec3.at(j));
		}
	}
	sum = accu(B5);
	cout << "Sum of all elements (ATH matrix) is " << sum << endl;
	// save the CT matrix AT to file.
	{
		outfile = outpath;
		outfile.append("/");
		outfile.append(keyword);
		outfile.append("-S-ATH.txt");
		cout << "write " << outfile << endl;
		B5.save(outfile.c_str(), raw_ascii);
	}

	vec1.clear();
	vec2.clear();
	vec0.clear();
	vec3.clear();
	sep1.clear();
	sep2.clear();
	words.clear();
}
/******************************************************************************
Claculate SVD decomposition
Incorrect function.
******************************************************************************/
void anadensitymatrix::getTDMSVD(string tdmfilename, string fchkfile, string outpath)
{
	int nbasis;
	mat A, B;
	vector<string> words;
	vector<double> mocoe;
	string keyword, outfile;

	readg09fchk myread;
	nbasis = myread.getNumber_of_basis_functions(fchkfile);
	myread.getAlphaMOcoefficients(fchkfile, mocoe);
	mat coemo(nbasis, nbasis);
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = mocoe.at(i*nbasis + j);
		}
	}
	// get the keyword for output files.
	splitsentence(tdmfilename, words, "\\/.");
	keyword = words.at(words.size() - 2);
	// load transition density matrix
	A.load(tdmfilename.c_str(), raw_ascii);
	B = coemo*trans(A)*trans(coemo);
	// SVD
	mat U;
	mat V;
	vec s;
	svd(U, s, V, B, "std");

	double sum = accu(U*diagmat(s)*trans(V) - A);
	cout << "X - U*diagmat(s)*V.t() = " << sum << endl;
		
	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-SVD-S.txt");
	cout << "write " << outfile << endl;
	s.save(outfile.c_str(), raw_ascii);

	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-SVD-U.txt");
	cout << "write " << outfile << endl;
	U.save(outfile.c_str(), raw_ascii);

	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-SVD-V.txt");
	cout << "write " << outfile << endl;
	V.save(outfile.c_str(), raw_ascii);

	words.clear();
}
/******************************************************************************
Claculate SVD decomposition for NTO coefficient.
Output wfx.
Incorrect function.
Need More Understanding on TDM in MO space.
******************************************************************************/
void anadensitymatrix::getNTOSVD(string tdmfilename, string fchkfile, string outpath)
{
	int nbasis, noccorb;
	mat A, B;
	vector<string> words;
	vector<double> mocoe, orben;
	string keyword, outfile;

	// get the keyword for output files.
	splitsentence(tdmfilename, words, "\\/.");
	keyword = words.at(words.size() - 2);

	readg09fchk myread;
	noccorb = myread.getNumber_of_alpha_electrons(fchkfile);
	nbasis = myread.getNumber_of_basis_functions(fchkfile);
	myread.getAlphaMOcoefficients(fchkfile, mocoe);
	mat coemo(nbasis, nbasis);
	mat occmo, virtmo;
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= nbasis - 1; j++)
		{
			coemo(i, j) = mocoe.at(i*nbasis + j);
		}
	}
	occmo = coemo.submat(0, 0, noccorb - 1, nbasis - 1);
	virtmo = coemo.submat(noccorb, 0, nbasis - 1, nbasis - 1);

	// load transition density matrix in AO
	A.load(tdmfilename.c_str(), raw_ascii);
	// Transform to TDM in MO
	B = occmo*trans(A)*trans(virtmo);
	//B = trans(virtmo*A*trans(occmo));
	// SVD decomposition
	mat U;
	mat V;
	vec s;
	svd(U, s, V, B, "std");
	// output some parameters.
	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-TDM-O2V.txt");
	cout << "write " << outfile << endl;
	B.save(outfile.c_str(), raw_ascii);

	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-SVD-S.txt");
	cout << "write " << outfile << endl;
	s.save(outfile.c_str(), raw_ascii);
	/*
	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-SVD-U.txt");
	cout << "write " << outfile << endl;
	U.save(outfile.c_str(), raw_ascii);

	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-SVD-V.txt");
	cout << "write " << outfile << endl;
	V.save(outfile.c_str(), raw_ascii);
	*/
	// combine two vector matrix.
	mat LL = zeros(nbasis, nbasis);
	for (int i = 0; i <= noccorb - 1; i++)
	{
		for (int j = 0; j <= noccorb - 1; j++)
		{
			LL(i, j) = U(i, j);
		}
	}
	for (int i = 0; i <= nbasis - noccorb - 1; i++)
	{
		for (int j = 0; j <= nbasis - noccorb - 1; j++)
		{
			LL(noccorb + i, noccorb + j) = V(i, j);
		}
	}
	outfile = outpath;
	outfile.append("/");
	outfile.append(keyword);
	outfile.append("-SVD-VEC.txt");
	cout << "write " << outfile << endl;
	LL.save(outfile.c_str(), raw_ascii);
	// generate wfx file for nto.
	//myread.ntofchk2wfx(fchkfile, outpath, keyword, LL);

	words.clear();
}
/******************************************************************************
Calculate Mayer Bond Order
******************************************************************************/
void anadensitymatrix::computeMayerBondOrder(string ssfilename, string dmafilename, 
	string dmbfilename, string fchkfilename, string outpath, int option)
{
	vector<int> vec1, vec2;
	vector<int> sep1, sep2;
	vector<int> atn;
	vector<double> dentotal, denspin;
	int natoms, nbasis;
	int num1, num2;
	ifstream in_data;
	ofstream out_data;
	double getsome;

	// load fchk file
	readg09fchk myread;
	natoms = myread.getNumber_of_atoms(fchkfilename);
	cout << "Number of Atoms is " << natoms << endl;
	nbasis = myread.getNumber_of_basis_functions(fchkfilename);
	cout << "Number of Basis Functions is " << nbasis << endl;
	myread.getShelltoatommap(fchkfilename, vec1);
	myread.getShelltypes(fchkfilename, vec2);
	myread.getAtomicNumbers(fchkfilename, atn);

	// load DM alpha and beta
	mat DMa, DMb;
	DMa.zeros(nbasis, nbasis);
	DMb.zeros(nbasis, nbasis);

	if (dmafilename.size() > 5 && dmbfilename.size() > 5)
	{
		in_data.open(dmafilename.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			for (int j = 0; j <= i; j++)
			{
				in_data >> getsome;
				DMa.at(i, j) = getsome;
				DMa.at(j, i) = getsome;
			}
		}
		in_data.close();

		in_data.open(dmbfilename.c_str());
		for (int i = 0; i <= nbasis - 1; i++)
		{
			for (int j = 0; j <= i; j++)
			{
				in_data >> getsome;
				DMb.at(i, j) = getsome;
				DMb.at(j, i) = getsome;
			}
		}
		in_data.close();
	}
	else
	{
		cout << "There's no file stores density matrix (DM)." << endl;
		cout << "GPView will read DM from fchk files." << endl;

		int m;
		myread.getTotalSCFDensity(fchkfilename, dentotal);
		myread.getSpinSCFDensity(fchkfilename, denspin);
		if (denspin.size() < dentotal.size())
		{
			m = 0;
			for (int i = 0; i <= nbasis - 1; i++)
			{
				for (int j = 0; j <= i; j++)
				{
					DMa(i, j) = 0.5*(dentotal.at(m));
					DMa(j, i) = 0.5*(dentotal.at(m));
					DMb(i, j) = 0.5*(dentotal.at(m));
					DMb(j, i) = 0.5*(dentotal.at(m));
					m++;
				}
			}
		}
		else
		{
			m = 0;
			for (int i = 0; i <= nbasis - 1; i++)
			{
				for (int j = 0; j <= i; j++)
				{
					DMa(i, j) = 0.5*(dentotal.at(m) + denspin.at(m));
					DMa(j, i) = 0.5*(dentotal.at(m) + denspin.at(m));
					DMb(i, j) = 0.5*(dentotal.at(m) - denspin.at(m));
					DMb(j, i) = 0.5*(dentotal.at(m) - denspin.at(m));
					m++;
				}
			}
		}
	}

	// calculate the partition
	num2 = 0;
	for (int i = 0; i <= natoms - 1; i++)
	{
		num1 = 0;
		sep1.push_back(num2);
		for (int j = 0; j <= vec1.size() - 1; j++)
		{
			if (vec1.at(j) == i + 1)
			{
				// 0=s, 1=p, -1=sp, 2=6d, -2=5d, 3=10f, -3=7f
				if (vec2.at(j) == 0) num1 += 1;
				if (vec2.at(j) == 1) num1 += 3;
				if (vec2.at(j) == -1) num1 += 4;
				if (vec2.at(j) == 2) num1 += 6;
				if (vec2.at(j) == -2) num1 += 5;
				if (vec2.at(j) == 3) num1 += 10;
				if (vec2.at(j) == -3) num1 += 7;
			}
		}
		num2 += num1;
		sep2.push_back(num1);
	}
	// load overlap matrix
	mat S;
	S.zeros(nbasis, nbasis);
	in_data.open(ssfilename.c_str());
	for (int i = 0; i <= nbasis - 1; i++)
	{
		for (int j = 0; j <= i; j++)
		{
			in_data >> getsome;
			S.at(i, j) = getsome;
			S.at(j, i) = getsome;
		}
	}
	in_data.close();
	// Depends how Gaussian store density matrix
	if (abs(DMa(0, 0) - 2.0*DMb(0, 0)) < 0.0001) DMa = 0.5*DMa;
	// Mayer Bond Order
	// Mayer Bond Order
	// Mayer Bond Order
	if (option == 0)
	{
		string outfile;
		string ww;
		vector<string> atsym;
		double num3;
		mat Pa, Pb;
		Pa = DMa*S;
		Pb = DMb*S;
		outfile = outpath;
		outfile.append("/MayerBondOrder.txt");
		cout << "write " << outfile << endl;
		out_data.open(outfile.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		for (int i = 0; i <= natoms - 1; i++)
		{
			for (int j = i + 1; j <= natoms - 1; j++)
			{
				num3 = 0.0;
				for (int m = 0; m <= sep2.at(i) - 1; m++)
				{
					for (int n = 0; n <= sep2.at(j) - 1; n++)
					{
						num3 += Pa(sep1.at(i) + m, sep1.at(j) + n)*Pa(sep1.at(j) + n, sep1.at(i) + m);
						num3 += Pb(sep1.at(i) + m, sep1.at(j) + n)*Pb(sep1.at(j) + n, sep1.at(i) + m);
					}
				}
				if (2.0*num3 >= 0.00000001)
				{
					getatsymsym(inttostring(atn.at(i)), atsym);
					ww = atsym.at(0);
					ww.append(inttostring(i + 1));
					out_data << setw(5) << ww;
					getatsymsym(inttostring(atn.at(j)), atsym);
					ww = atsym.at(0);
					ww.append(inttostring(j + 1));
					out_data << setw(5) << ww;
					out_data << setw(14) << 2.0*num3 << endl;
				}
			}
		}
		out_data.close();
	}
	if (option == 0)
	{
		string outfile;
		double num3;
		string ww;
		vector<string> atsym;
		mat Pa, Pb, Pt, Ps;
		Pa = DMa*S;
		Pb = DMb*S;
		Pt = Pa + Pb;
		Ps = Pa - Pb;
		vec VA, FA;
		VA.zeros(natoms);
		FA.zeros(natoms);
		for (int i = 0; i <= natoms - 1; i++)
		{
			num3 = 0.0;
			for (int m = 0; m <= sep2.at(i) - 1; m++)
			{
				num3 += Pt(sep1.at(i) + m, sep1.at(i) + m);
			}
			VA(i) = 2.0*num3;

			num3 = 0.0;// re-initiate
			for (int m = 0; m <= sep2.at(i) - 1; m++)
			{
				for (int n = 0; n <= sep2.at(i) - 1; n++)
				{
					num3 += Pt(sep1.at(i) + m, sep1.at(i) + n)*Pt(sep1.at(i) + n, sep1.at(i) + m);
				}
			}
			VA(i) = VA(i) - num3;// Total Valence

			num3 = 0.0; // re-initiate
			for (int j = 0; j <= natoms - 1; j++)
			{
				if (j != i)
				{
					for (int m = 0; m <= sep2.at(i) - 1; m++)
					{
						for (int n = 0; n <= sep2.at(j) - 1; n++)
						{
							num3 += Pa(sep1.at(i) + m, sep1.at(j) + n)*Pa(sep1.at(j) + n, sep1.at(i) + m);
							num3 += Pb(sep1.at(i) + m, sep1.at(j) + n)*Pb(sep1.at(j) + n, sep1.at(i) + m);
						}
					}
				}
			}
			FA(i) = VA(i) - 2.0*num3;
		}
		outfile = outpath;
		outfile.append("/MayerTotalFreeValences.txt");
		cout << "write " << outfile << endl;
		out_data.open(outfile.c_str());
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		for (int i = 0; i <= natoms - 1; i++)
		{
			getatsymsym(inttostring(atn.at(i)), atsym);
			ww = atsym.at(0);
			ww.append(inttostring(i + 1));
			out_data << setw(5) << ww;
			out_data << setw(14) << VA(i);
			out_data << setw(14) << FA(i);
			out_data << endl;
		}
		out_data.close();
	}
	// Wiberg Bond Order
	// Wiberg Bond Order
	// Wiberg Bond Order
	if (option == 1)
	{
		string outfile;
		string ww;
		vector<string> atsym;
		double num3;
		mat Pa, Pb;
		mat ss, eigvecss;
		vec eigvalss;

		ss = S;
		arma::eig_sym(eigvalss, eigvecss, ss, "std");
		ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

		Pa = ss*DMa*ss;
		Pb = ss*DMb*ss;
		outfile = outpath;
		outfile.append("/WibergBondOrder.txt");
		cout << "write " << outfile << endl;
		out_data.open(outfile.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		for (int i = 0; i <= natoms - 1; i++)
		{
			for (int j = i + 1; j <= natoms - 1; j++)
			{
				num3 = 0.0;
				for (int m = 0; m <= sep2.at(i) - 1; m++)
				{
					for (int n = 0; n <= sep2.at(j) - 1; n++)
					{
						num3 += Pa(sep1.at(i) + m, sep1.at(j) + n)*Pa(sep1.at(j) + n, sep1.at(i) + m);
						num3 += Pb(sep1.at(i) + m, sep1.at(j) + n)*Pb(sep1.at(j) + n, sep1.at(i) + m);
					}
				}
				if (2.0*num3 >= 0.00000001)
				{
					getatsymsym(inttostring(atn.at(i)), atsym);
					ww = atsym.at(0);
					ww.append(inttostring(i + 1));
					out_data << setw(5) << ww;
					getatsymsym(inttostring(atn.at(j)), atsym);
					ww = atsym.at(0);
					ww.append(inttostring(j + 1));
					out_data << setw(5) << ww;
					out_data << setw(14) << 2.0*num3 << endl;
				}
			}
		}
		out_data.close();
	}
	if (option == 1)
	{
		string outfile;
		double num3;
		string ww;
		vector<string> atsym;
		mat Pa, Pb, Pt, Ps;

		mat ss, eigvecss;
		vec eigvalss;

		ss = S;
		arma::eig_sym(eigvalss, eigvecss, ss, "std");
		ss = eigvecss*sqrt(diagmat(eigvalss))*trans(eigvecss);

		Pa = ss*DMa*ss;
		Pb = ss*DMb*ss;
		Pt = Pa + Pb;
		Ps = Pa - Pb;
		vec VA, FA;
		VA.zeros(natoms);
		FA.zeros(natoms);
		for (int i = 0; i <= natoms - 1; i++)
		{
			num3 = 0.0;
			for (int m = 0; m <= sep2.at(i) - 1; m++)
			{
				num3 += Pt(sep1.at(i) + m, sep1.at(i) + m);
			}
			VA(i) = 2.0*num3;

			num3 = 0.0;// re-initiate
			for (int m = 0; m <= sep2.at(i) - 1; m++)
			{
				for (int n = 0; n <= sep2.at(i) - 1; n++)
				{
					num3 += Pt(sep1.at(i) + m, sep1.at(i) + n)*Pt(sep1.at(i) + n, sep1.at(i) + m);
				}
			}
			VA(i) = VA(i) - num3;// Total Valence

			num3 = 0.0; // re-initiate
			for (int j = 0; j <= natoms - 1; j++)
			{
				if (j != i)
				{
					for (int m = 0; m <= sep2.at(i) - 1; m++)
					{
						for (int n = 0; n <= sep2.at(j) - 1; n++)
						{
							num3 += Pa(sep1.at(i) + m, sep1.at(j) + n)*Pa(sep1.at(j) + n, sep1.at(i) + m);
							num3 += Pb(sep1.at(i) + m, sep1.at(j) + n)*Pb(sep1.at(j) + n, sep1.at(i) + m);
						}
					}
				}
			}
			FA(i) = VA(i) - 2.0*num3;
		}
		outfile = outpath;
		outfile.append("/WibergTotalFreeValences.txt");
		cout << "write " << outfile << endl;
		out_data.open(outfile.c_str());
		out_data << showpoint << fixed;
		out_data << setprecision(8);
		for (int i = 0; i <= natoms - 1; i++)
		{
			getatsymsym(inttostring(atn.at(i)), atsym);
			ww = atsym.at(0);
			ww.append(inttostring(i + 1));
			out_data << setw(5) << ww;
			out_data << setw(14) << VA(i);
			out_data << setw(14) << FA(i);
			out_data << endl;
		}
		out_data.close();
	}
	// Mulliken Bond Order
	// Mulliken Bond Order
	// Mulliken Bond Order
	if (option == 2)
	{
		string outfile;
		string ww;
		vector<string> atsym;
		double num3;
		mat Pa, Pb;

		Pa = DMa;
		Pb = DMb;
		outfile = outpath;
		outfile.append("/MullikenBondOrder.txt");
		cout << "write " << outfile << endl;
		out_data.open(outfile.c_str());
		out_data << fixed << showpoint;
		out_data << setprecision(8);
		for (int i = 0; i <= natoms - 1; i++)
		{
			for (int j = i + 1; j <= natoms - 1; j++)
			{
				num3 = 0.0;
				for (int m = 0; m <= sep2.at(i) - 1; m++)
				{
					for (int n = 0; n <= sep2.at(j) - 1; n++)
					{
						num3 += Pa(sep1.at(i) + m, sep1.at(j) + n)*S(sep1.at(i) + m, sep1.at(j) + n);
						num3 += Pb(sep1.at(i) + m, sep1.at(j) + n)*S(sep1.at(i) + m, sep1.at(j) + n);
					}
				}
				if (2.0*num3 >= 0.00000001)
				{
					getatsymsym(inttostring(atn.at(i)), atsym);
					ww = atsym.at(0);
					ww.append(inttostring(i + 1));
					out_data << setw(5) << ww;
					getatsymsym(inttostring(atn.at(j)), atsym);
					ww = atsym.at(0);
					ww.append(inttostring(j + 1));
					out_data << setw(5) << ww;
					out_data << setw(14) << 2.0*num3 << endl;
				}
			}
		}
		out_data.close();
	}
}