/******************************************************************************
<gpv-namd>
Copyright (C) <2014-2015>  <Tian Shi>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
******************************************************************************/
#ifdef GPVIEW_WITH_DYNAMICS
#include "1000.h"
#include "WorkflowParameters.h"

void workflow(string input, int option)
{
    if (option == 9999) {
        cout << "GPView dynamics workflows and required parameter keys:\n";
        cout << "1009: natoms$ lognewfile$\n";
        cout << "1010: natoms$ nstates$ loginfile$\n";
        cout << "1011: basischo$ thry$ node$ loginfile$ gjfoutfile$ rwfchkfile$ nstates$ charge$ multiplicity$ dt$\n";
        cout << "1012: logoldinfile$ lognewinfile$ dt$\n";
        cout << "1013: basischo$ thry$ node$ logoldinfile$ lognewinfile$ gjfoutfile$ rwfchkfile$ charge$ multiplicity$\n";
        cout << "1014: loginfile$\n";
        cout << "1100: loginfile$ dumpfile$\n";
        cout << "1101: loginfile$ dumpfile$\n";
        cout << "1102: loginfile$ dumpfile$\n";
        cout << "1103: loginfile$ dumpfile$\n";
        cout << "1104: basischo$ thry$ node$ loginfile$ freqoutfile$ gjfoutfile$ rwfchkfile$ maxtraj$ ttt$ nstates$ root$ charge$ multiplicity$ randcho$\n";
        cout << "1105: basischo$ thry$ node$ loginfile$ gjfoutfile$ rwfchkfile$ maxtraj$ nstates$ root$ charge$ multiplicity$ maxen$ minen$\n";
        cout << "1106: basischo$ thry$ node$ rrinfile$ gjfoutfile$ vvinfile$ rwfchkfile$ maxtraj$ nstates$ root$ charge$ multiplicity$\n";
        cout << "1111: loginfile$\n";
        cout << "1115: loginfile$ nsample$\n";
        cout << "1201: loginfile$ methodcho$\n";
        cout << "1203: loginfile$\n";
        cout << "1205: loginfile$ negstd$ casidacho$ xpycho$\n";
        cout << "1207: logoldfile$ lognewfile$ dt$ option$\n";
        cout << "1210: loginfile$ negstd$\n";
        cout << "1212: maxstep$\n";
        cout << "1214: loginfile$ negstd$ mcho$\n";
        cout << "1215: basischo$ thry$ node$ keyfile$ maxpath$ maxstep$ nstates$ root$ charge$ multiplicity$ negstd$ odecho$ eps_abs$ eps_rel$ dtau$ dthh$ dt$ ovlpcho$ trdncho$ nactcho$ rejsp$ rejkicoe$ casidacho$ xpycho$\n";
        cout << "1216: nstates$ nsteps$ minpath$ maxpath$\n";
        cout << "1220: logfile$ stepcho$ eps_abs$ eps_rel$ dt$ hh$ t_max$ maxstep$ rejsp$ rejkicoe$\n";
        return;
    }
    const WorkflowParameters parameters(input);
    switch (option) {
    case 1009:
        gpv_1009(parameters.require<int>("natoms"), parameters.require<string>("lognewfile"));
        break;
    case 1010:
        gpv_1010(parameters.require<int>("natoms"), parameters.require<int>("nstates"), parameters.require<string>("loginfile"));
        break;
    case 1011:
        gpv_1011(parameters.require<string>("basischo"), parameters.require<string>("thry"), parameters.require<string>("node"), parameters.require<string>("loginfile"), parameters.require<string>("gjfoutfile"), parameters.require<string>("rwfchkfile"), parameters.require<int>("nstates"), parameters.require<int>("charge"), parameters.require<int>("multiplicity"), parameters.require<double>("dt"));
        break;
    case 1012:
        gpv_1012(parameters.require<string>("logoldinfile"), parameters.require<string>("lognewinfile"), parameters.require<double>("dt"));
        break;
    case 1013:
        gpv_1013(parameters.require<string>("basischo"), parameters.require<string>("thry"), parameters.require<string>("node"), parameters.require<string>("logoldinfile"), parameters.require<string>("lognewinfile"), parameters.require<string>("gjfoutfile"), parameters.require<string>("rwfchkfile"), parameters.require<int>("charge"), parameters.require<int>("multiplicity"));
        break;
    case 1014:
        gpv_1014(parameters.require<string>("loginfile"));
        break;
    case 1100:
        gpv_1100(parameters.require<string>("loginfile"), parameters.require<string>("dumpfile"));
        break;
    case 1101:
        gpv_1101(parameters.require<string>("loginfile"), parameters.require<string>("dumpfile"));
        break;
    case 1102:
        gpv_1102(parameters.require<string>("loginfile"), parameters.require<string>("dumpfile"));
        break;
    case 1103:
        gpv_1103(parameters.require<string>("loginfile"), parameters.require<string>("dumpfile"));
        break;
    case 1104:
        gpv_1104(parameters.require<string>("basischo"), parameters.require<string>("thry"), parameters.require<string>("node"), parameters.require<string>("loginfile"), parameters.require<string>("freqoutfile"), parameters.require<string>("gjfoutfile"), parameters.require<string>("rwfchkfile"), parameters.require<int>("maxtraj"), parameters.require<double>("ttt"), parameters.require<int>("nstates"), parameters.require<int>("root"), parameters.require<int>("charge"), parameters.require<int>("multiplicity"), parameters.require<int>("randcho"));
        break;
    case 1105:
        gpv_1105(parameters.require<string>("basischo"), parameters.require<string>("thry"), parameters.require<string>("node"), parameters.require<string>("loginfile"), parameters.require<string>("gjfoutfile"), parameters.require<string>("rwfchkfile"), parameters.require<int>("maxtraj"), parameters.require<int>("nstates"), parameters.require<int>("root"), parameters.require<int>("charge"), parameters.require<int>("multiplicity"), parameters.require<double>("maxen"), parameters.require<double>("minen"));
        break;
    case 1106:
        gpv_1106(parameters.require<string>("basischo"), parameters.require<string>("thry"), parameters.require<string>("node"), parameters.require<string>("rrinfile"), parameters.require<string>("gjfoutfile"), parameters.require<string>("vvinfile"), parameters.require<string>("rwfchkfile"), parameters.require<int>("maxtraj"), parameters.require<int>("nstates"), parameters.require<int>("root"), parameters.require<int>("charge"), parameters.require<int>("multiplicity"));
        break;
    case 1111:
        gpv_1111(parameters.require<string>("loginfile"));
        break;
    case 1115:
        gpv_1115(parameters.require<string>("loginfile"), parameters.require<int>("nsample"));
        break;
    case 1201:
        gpv_1201(parameters.require<string>("loginfile"), parameters.require<int>("methodcho"));
        break;
    case 1203:
        gpv_1203(parameters.require<string>("loginfile"));
        break;
    case 1205:
        gpv_1205(parameters.require<string>("loginfile"), parameters.require<double>("negstd"), parameters.require<string>("casidacho"), parameters.require<string>("xpycho"));
        break;
    case 1207:
        gpv_1207(parameters.require<string>("logoldfile"), parameters.require<string>("lognewfile"), parameters.require<double>("dt"), parameters.require<int>("option"));
        break;
    case 1210:
        gpv_1210(parameters.require<string>("loginfile"), parameters.require<double>("negstd"));
        break;
    case 1212:
        gpv_1212(parameters.require<int>("maxstep"));
        break;
    case 1214:
        gpv_1214(parameters.require<string>("loginfile"), parameters.require<double>("negstd"), parameters.require<int>("mcho"));
        break;
    case 1215:
        gpv_1215(parameters.require<string>("basischo"), parameters.require<string>("thry"), parameters.require<string>("node"), parameters.require<string>("keyfile"), parameters.require<int>("maxpath"), parameters.require<int>("maxstep"), parameters.require<int>("nstates"), parameters.require<int>("root"), parameters.require<int>("charge"), parameters.require<int>("multiplicity"), parameters.require<double>("negstd"), parameters.require<int>("odecho"), parameters.require<double>("eps_abs"), parameters.require<double>("eps_rel"), parameters.require<double>("dtau"), parameters.require<double>("dthh"), parameters.require<double>("dt"), parameters.require<int>("ovlpcho"), parameters.require<int>("trdncho"), parameters.require<int>("nactcho"), parameters.require<double>("rejsp"), parameters.require<double>("rejkicoe"), parameters.require<string>("casidacho"), parameters.require<string>("xpycho"));
        break;
    case 1216:
        gpv_1216(parameters.require<int>("nstates"), parameters.require<int>("nsteps"), parameters.require<int>("minpath"), parameters.require<int>("maxpath"));
        break;
    case 1220:
        gpv_1220(parameters.require<string>("logfile"), parameters.require<int>("stepcho"), parameters.require<double>("eps_abs"), parameters.require<double>("eps_rel"), parameters.require<double>("dt"), parameters.require<double>("hh"), parameters.require<double>("t_max"), parameters.require<int>("maxstep"), parameters.require<double>("rejsp"), parameters.require<double>("rejkicoe"));
        break;
    default:
        throw std::runtime_error("Unknown dynamics workflow: " + std::to_string(option));
    }
}
#endif
