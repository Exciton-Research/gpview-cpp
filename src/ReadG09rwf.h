/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifndef _readg09rwf_h_
#define _readg09rwf_h_
#include "header.h"

using namespace std;
/*****************************************************************************
Read g09 rwf file.
******************************************************************************/
class readg09rwf {
public:
	readg09rwf() {};
	~readg09rwf() {};
	void setup(string outpath, string file, int numbasis);
	// functions
	void get001(int nstates); // 633R
	void get002(int option); // 514R 528R 530R 532R 534R 536R 538R 571R 655R 659R 
	void get003(int option); // 524R 526R
	void get004(); // 522R
	void get005(int mseek, int noa, int nob, int nva, int nvb); // 635R
private:
	string path; // for output.
	string g09pathfile; // combination of the path and the file name
	int nbasis;
};

#endif