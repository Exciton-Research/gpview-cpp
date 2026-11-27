/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "header.h"

using namespace std;

void workflow(string input, int option);
void gpv_1009(int natoms, string lognewfile);
void gpv_1010(int natoms, int nstates, string loginfile);
void gpv_1011(string basischo, string thry, string node, string loginfile, string gjfoutfile, string rwfchkfile, int nstates, int charge, int multiplicity, double dt);
void gpv_1012(string logoldinfile, string lognewinfile, double dt);
void gpv_1013(string basischo, string thry, string node, string logoldinfile, string lognewinfile, string gjfoutfile, string rwfchkfile, int charge, int multiplicity);
void gpv_1014(string loginfile);
void gpv_1100(string loginfile, string dumpfile);
void gpv_1101(string loginfile, string dumpfile);
void gpv_1102(string loginfile, string dumpfile);
void gpv_1103(string loginfile, string dumpfile);
void gpv_1104(string basischo, string thry, string node, string loginfile, string freqoutfile, string gjfoutfile, string rwfchkfile, int maxtraj, double ttt, int nstates, int root, int charge, int multiplicity, int randcho);
void gpv_1105(string basischo, string thry, string node, string loginfile, string gjfoutfile, string rwfchkfile, int maxtraj, int nstates, int root, int charge, int multiplicity, double maxen, double minen);
void gpv_1106(string basischo, string thry, string node, string rrinfile, string gjfoutfile, string vvinfile, string rwfchkfile, int maxtraj, int nstates, int root, int charge, int multiplicity);
void gpv_1111(string loginfile);
void gpv_1115(string loginfile, int nsample);
void gpv_1201(string loginfile, int methodcho);
void gpv_1203(string loginfile);
void gpv_1205(string loginfile, double negstd, string casidacho, string xpycho);
void gpv_1207(string logoldfile, string lognewfile, double dt, int option);
void gpv_1210(string loginfile, double negstd);
void gpv_1212(int maxstep);
void gpv_1214(string loginfile, double negstd, int mcho);
void gpv_1215(string basischo, string thry, string node, string keyfile, int maxpath, int maxstep, int nstates, int root, int charge, int multiplicity, double negstd, int odecho, double eps_abs, double eps_rel, double dtau, double dthh, double dt, int ovlpcho, int trdncho, int nactcho, double rejsp, double rejkicoe, string casidacho, string xpycho);
void gpv_1216(int nstates, int nsteps, int minpath, int maxpath);
void gpv_1220(string logfile, int stepcho, double eps_abs, double eps_rel, double dt, double hh, double t_max, int maxstep, double rejsp, double rejkicoe);

#endif
