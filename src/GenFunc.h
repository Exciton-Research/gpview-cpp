/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _GenFunc_h_
#define _GenFunc_h_

#include "header.h"

using namespace std;
/*****************************************************************************
Functions for general purples
******************************************************************************/
void tptime();  // print out the time.
string strlower(string); // convert a string to lower case.
long findinteger(string path, string tofind); // find integer from a file
string findstring(string path, string tofind); // find a string from a file
double finddouble(string path, string tofind); // find a float number from a file
string inttostring(long a); // convert a integer to a string
long stringtoint(string a); // string 2 integer
double stringtodouble(string a); // string 2 double
string doubletostring(double a); // double 2 string
long doubletoint(double a); // double 2 integer
double inttodouble(long a); // integer 2 double
string replace_word(string name, string word1, char word2); // replace a character in a string
void quicksort(vector<double> &arr); // Quick sort
void splitsentence(string sentence, vector<string> & words, const char * bla); // split a sentence into words.
void atsymbol2atn(string atsym, vector<string> &atnum); // get the atomic number of each atom.
void atn2atsymbol(int atnum, vector<string> &atsym); // get atomic symbol
void getatnatn(string getsome, vector<string> &atnum);
void getatsymsym(string getsome, vector<string> &atsym);
unsigned short bondlegnth2connect(int, int, double); // determine bond connections based on their bond length.
int findminelement(vector<int>& myarray); // minimum integer number in a vector
int findmaxelement(vector<int>& myarray); // maximum integer number in a vector
double findminelementd(vector<double>& myarray); // minimum integer number in a vector
double findmaxelementd(vector<double>& myarray); // maximum integer number in a vector
// wavefunction.
double d_fact(double n);
double norm_const_un(double orb_coeff, double cart_ang_x, double cart_ang_y, double cart_ang_z);
// others
void crossprod(vector<double> &x, vector<double> &y, vector<double> &z);// corss product
void vec_project_point(vector<double> &xx1, vector<double> &xx2, vector<double> &xx3, vector<double> &xx4);
void vec_rotation_point(vector<double> &xx1, vector<double> &xx2, vector<double> &xx3, double theta, vector<double> &xxr);

#ifdef GPVIEW_WITH_DYNAMICS
// Nuclear wave function. 
double wf_herm(double coe, double x, int n); //Quantum harmonic oscillator, return density.
double getmtdet(gsl_matrix * mt); // compute the determinant of a matrix mt.
void linmapping(gsl_matrix* mt, vector<double> &x, vector<double> &y, int dim);
void inversemt(gsl_matrix * mt, gsl_matrix * invertmt); // inverse matrix
// others
double cal_average(vector<double> &aa); // calculate the average
#endif

#endif
