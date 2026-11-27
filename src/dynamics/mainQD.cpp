/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "header.h"
#include "GenFunc.h"
#include "1000.h"

using namespace std;
/******************************************************************************
Main function.
******************************************************************************/
int main(int argc, char *argv[]) 
{
    if (argc == 2 && string(argv[1]) == "--help") {
        cout << "Usage: gpview-dynamics PARAMETERS WORKFLOW\n";
        workflow("", 9999);
        return 0;
    }
    if (argc != 3) {
        cerr << "Usage: gpview-dynamics PARAMETERS WORKFLOW\n";
        return 2;
    }
	cout << "----------------------------------------------------------------------------" << endl;
	cout << "GPView is developed and maintained by Tian Shi and Ping Wang." << endl;
	cout << "GPView is for wavefunction visualization and analysis purpose." << endl;
	cout << "Ubuntu Version of GPview can perform Non-adiabatic Moleculear Dynamics." << endl;
	cout << "Please cite:" << endl;
	cout << "Tian Shi, Ping Wang, GPView:" << endl;
	cout << "A program for wave function analysis and visualization" << endl;
	cout << "Journal of Molecular Graphics and Modelling, Volume 70, November 2016, Pages 305-314" << endl;
	cout << "----------------------------------------------------------------------------" << endl;

	cout << "For instant help, ";
	cout << "run: gpview-dynamics --help" << endl;

	long option;
	string inputpath;

	cout << "Start time: ";
	tptime();
    try {
        inputpath = argv[1];
		cout << "Your parameter file is " << inputpath << endl;
		cout << "Begin to run module: ";
        size_t consumed = 0;
        option = stol(argv[2], &consumed);
        if (consumed != strlen(argv[2]) || option < 0 || option > 9999)
            throw std::runtime_error("Invalid workflow number");
		cout << option << endl;
		workflow(inputpath, option); // assign function.
    } catch (const std::exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
	cout << "Normal Terminated." << endl;

	cout << "Exit time: ";
	tptime();
	
	return 0;
}

#endif
