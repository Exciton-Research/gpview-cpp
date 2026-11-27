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
#include "set_para.h"
#include "GenFunc.h"
#include "1000.h"

using namespace std;
/******************************************************************************
write shell script for creating paths for MD
by Tian
******************************************************************************/
void gpv_1215(string basischo, string thry, string node,
	string keyfile, int maxpath, int maxstep, int nstates,
	int root, int charge, int multiplicity, double negstd, int odecho, double eps_abs,
	double eps_rel, double dtau, double dthh, double dt, int ovlpcho, int trdncho,
	int nactcho, double rejsp, double rejkicoe, string casidacho, string xpycho)
{
	ifstream in_data;
	ofstream out_data;

	int i;
	string workpath;

	srand(time(0));

	for (i = 1; i <= maxpath; i++)
	{
		workpath = "path";
		workpath.append(inttostring(i));
		// write input.in
		{
			string inputfile;

			inputfile = workpath;
			inputfile.append("/input.in");

			cout << "write " << inputfile << "\n";
			out_data.open(inputfile.c_str());
			out_data << "begin$\n";
			out_data << "****************************************************************************\n";
			out_data << "basis$\n";
			out_data << "        " << basischo << "\n";

			out_data << "1009$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";

			out_data << "1010$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";

			out_data << "1011$\n";
			out_data << "        " << thry << "\n";
			out_data << "        " << node << "\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-old-f\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << keyfile << "\n";
			out_data << "        " << nstates << "\n";
			out_data << "        " << charge << "\n";
			out_data << "        " << multiplicity << "\n";
			out_data << "        " << dt << "\n";

			out_data << "1012$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-old-f\n";
			out_data << "        " << keyfile << "-new-f\n";
			out_data << "        " << dt << "\n";

			out_data << "1013$\n";
			out_data << "        " << thry << "\n";
			out_data << "        " << node << "\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-old\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << keyfile << "-ss\n";
			out_data << "        " << keyfile << "-ss\n";
			out_data << "        " << charge << "\n";
			out_data << "        " << multiplicity << "\n";

			out_data << "1014$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-old-f\n";

			out_data << "1100$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << "633" << "\n";

			//	out_data << "1101$\n";
			//	out_data << "        " << workpath << "\n";
			//	out_data << "        " << keyfile << "-ss\n";
			//	out_data << "        " << "514" << "\n";

			out_data << "1101$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << "524" << "\n";

			out_data << "1101$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << "526" << "\n";

			out_data << "1101$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << "536" << "\n";

			out_data << "1101$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << "538" << "\n";

			out_data << "1102$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << "522" << "\n";

			out_data << "1103$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << "635" << "\n";

			out_data << "1111$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-ss\n";

			out_data << "1201$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << trdncho << "\n";

			//	out_data << "1203$\n";
			//	out_data << "        " << workpath << "\n";
			//	out_data << "        " << keyfile << "-new\n";

			out_data << "1205$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << negstd << "\n";
			out_data << "        " << casidacho << endl;
			out_data << "        " << xpycho << endl;

			out_data << "1207$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-old\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << dt << "\n";
			out_data << "        " << nactcho << endl;

			out_data << "1210$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << negstd << "\n";

			out_data << "1212$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << maxstep << "\n";

			out_data << "1214$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-new\n";
			out_data << "        " << negstd << "\n";
			out_data << "        " << ovlpcho << "\n";

			out_data << "1216$\n";
			out_data << "        " << nstates << "\n";
			out_data << "        " << maxstep << "\n";
			out_data << "        " << "1" << "\n";
			out_data << "        " << maxpath << "\n";

			out_data << "1220$\n";
			out_data << "        " << workpath << "\n";
			out_data << "        " << keyfile << "-old\n";
			out_data << "        " << odecho << "\n";
			out_data << "        " << eps_abs << "\n";
			out_data << "        " << eps_rel << "\n";
			out_data << "        " << dtau << "\n";
			out_data << "        " << dthh << "\n";
			out_data << "        " << dt << "\n";
			out_data << "        " << maxstep << "\n";
			out_data << "        " << rejsp << "\n";
			out_data << "        " << rejkicoe << "\n";


			out_data << "\n";
			out_data << "****************************************************************************\n";
			out_data << "end$\n";
			out_data.close();
		}
		// write gpv_md.in
		{
			int cpu, mem;
			string gpvmdfile;
			vector<int> parmachine;

			getmachine(node, parmachine);
			cpu = parmachine.at(0);
			mem = parmachine.at(1);
			parmachine.clear();

			gpvmdfile = workpath;
			gpvmdfile.append("/gpv_md.sh");

			cout << "write " << gpvmdfile << "\n";
			out_data.open(gpvmdfile.c_str());
			out_data << "#PBS -S /bin/bash\n";
			out_data << "#PBS -j oe\n";
			out_data << "#PBS -l nodes=1:ppn=" << cpu << "\n";
			out_data << "#PBS -l mem=" << mem << "gb\n";
			//	out_data << "#PBS -o " << workpath << "/gpv.log\n";
			out_data << "#PBS -q " << node << "\n";
			out_data << "\n";

			out_data << "cd " << workpath << "\n";
			out_data << "# prepare md\n";
			out_data << "gpv input.in 1212\n";
			out_data << "\n";

			out_data << "# zero step\n";
			out_data << "istep=0\n";
			//	out_data << "ifolder=$(echo \"step\")$istep\n";
			//	out_data << "mkdir $ifolder\n";
			out_data << "echo $istep > step.in\n";
			out_data << "g09 " << keyfile << "-new.gjf > " << keyfile << "-new.log\n";
			out_data << "cp " << keyfile << "-new.log " << keyfile << "-new-f.log\n";
			out_data << "gpv input.in 1010\n";
			out_data << "rm Gau-*\n";
			//	out_data << "rwfdump " << keyfile << ".rwf 514.txt 514R\n";
			out_data << "rwfdump " << keyfile << ".rwf 522.txt 522R\n";
			out_data << "rwfdump " << keyfile << ".rwf 524.txt 524R\n";
			out_data << "rwfdump " << keyfile << ".rwf 526.txt 526R\n";
			out_data << "rwfdump " << keyfile << ".rwf 536.txt 536R\n";
			out_data << "rwfdump " << keyfile << ".rwf 538.txt 538R\n";
			//	out_data << "rwfdump " << keyfile << ".rwf 633.txt 633R\n";
			out_data << "rwfdump " << keyfile << ".rwf 635.txt 635R\n";
			//	out_data << "gpv input.in 1100\n";
			out_data << "gpv input.in 1101\n";
			out_data << "gpv input.in 1102\n";
			out_data << "gpv input.in 1103\n";
			out_data << "mv MOra.txt MOra-old.txt\n";
			out_data << "mv MOrb.txt MOrb-old.txt\n";
			//	out_data << "gpv input.in 1201\n";
			out_data << "gpv input.in 1203\n";
			out_data << "gpv input.in 1205\n";
			//	out_data << "rm praAO*\n";
			//	out_data << "rm prbAO*\n";
			//	out_data << "rm pdAO*\n";
			//	out_data << "mv pra* $ifolder\n";
			//	out_data << "mv pctn* $ifolder\n";
			out_data << "rm px*y-rt*\n";
			out_data << "for i in {1.." << nstates << "}\n";
			out_data << "  do\n";
			out_data << "    mv $(echo \"Xa\")$i$(echo \"-new.txt\") $(echo \"Xa\")$i$(echo \"-old.txt\")\n";
			out_data << "    mv $(echo \"Xb\")$i$(echo \"-new.txt\") $(echo \"Xb\")$i$(echo \"-old.txt\")\n";
			out_data << "  done\n";
			out_data << "mv " << keyfile << "-new.log " << keyfile << "-old.log\n";
			out_data << "mv " << keyfile << "-new-f.log " << keyfile << "-old-f.log\n";
			//	out_data << "cp " << keyfile << "-old.log $ifolder\n";

			out_data << "# main loop\n";
			out_data << "for istep in {1.." << maxstep << "}\n";
			out_data << "  do\n";
			out_data << "    gpv input.in 1014\n";
			//	out_data << "    ifolder=$(echo \"step\")$istep\n";
			//	out_data << "    mkdir $ifolder\n";
			out_data << "    echo $istep > step.in\n";
			out_data << "    gpv input.in 1011\n";
			out_data << "    g09 " << keyfile << "-new.gjf " << keyfile << "-new.log\n";
			out_data << "    cp " << keyfile << "-new.log " << keyfile << "-new-f.log\n";
			out_data << "    if ! grep -q \"Normal termination of Gaussian 09\" " << keyfile << "-new.log; then\n";
			out_data << "      break\n";
			out_data << "    fi\n";
			out_data << "    if grep -q \"GS\" esgs.in; then\n";
			out_data << "      g09 " << keyfile << "-new-gs.gjf " << keyfile << "-new-f.log\n";
			out_data << "    fi\n";
			out_data << "    rm Gau-*\n";
			out_data << "    gpv input.in 1012\n";
			out_data << "    gpv input.in 1010\n";
			out_data << "    if grep -q \"ERROR\" " << "ERROR.MSG; then\n";
			out_data << "      break\n";
			out_data << "    fi\n";
			out_data << "    gpv input.in 1013\n";
			out_data << "    g09 " << keyfile << "-ss.gjf " << keyfile << "-ss.log\n";
			out_data << "    rm Gau-*\n";
			//	out_data << "    rwfdump " << keyfile << "-ss.rwf 514.txt 514R\n";
			out_data << "    rwfdump " << keyfile << ".rwf 522.txt 522R\n";
			out_data << "    rwfdump " << keyfile << ".rwf 524.txt 524R\n";
			out_data << "    rwfdump " << keyfile << ".rwf 526.txt 526R\n";
			out_data << "    rwfdump " << keyfile << ".rwf 536.txt 536R\n";
			out_data << "    rwfdump " << keyfile << ".rwf 538.txt 538R\n";
			//	out_data << "    rwfdump " << keyfile << ".rwf 633.txt 633R\n";
			out_data << "    rwfdump " << keyfile << ".rwf 635.txt 635R\n";
			//	out_data << "    gpv input.in 1100\n";
			out_data << "    gpv input.in 1101\n";
			out_data << "    gpv input.in 1111\n";
			out_data << "    gpv input.in 1102\n";
			out_data << "    gpv input.in 1103\n";
			out_data << "    mv MOra.txt MOra-new.txt\n";
			out_data << "    mv MOrb.txt MOrb-new.txt\n";
			//	out_data << "    gpv input.in 1201\n";
			//	out_data << "    gpv input.in 1203\n";
			out_data << "    gpv input.in 1205\n";
			out_data << "    gpv input.in 1210\n";
			out_data << "    gpv input.in 1214\n";
			out_data << "    gpv input.in 1207\n";
			//	out_data << "    gpv input.in 1218\n";
			out_data << "    mv eqncoe.tmp eqncoe-new.tmp\n";
			//	out_data << "    gpv input.in 1219\n";
			out_data << "    gpv input.in 1220\n";
			out_data << "    gpv input.in 1009\n";
			out_data << "    cp eqncoe-new.tmp eqncoe-old.tmp\n";
			//	out_data << "    rm praAO*\n";
			//	out_data << "    rm prbAO*\n";
			//	out_data << "    rm pdAO*\n";
			//	out_data << "    mv pra* $ifolder\n";
			//	out_data << "    mv pctn* $ifolder\n";
			out_data << "    rm px*y-rt*\n";
			out_data << "    for i in {1.." << nstates << "}\n";
			out_data << "      do\n";
			out_data << "        mv $(echo \"Xa\")$i$(echo \"-new.txt\") $(echo \"Xa\")$i$(echo \"-old.txt\")\n";
			out_data << "        mv $(echo \"Xb\")$i$(echo \"-new.txt\") $(echo \"Xb\")$i$(echo \"-old.txt\")\n";
			out_data << "      done\n";
			out_data << "    mv " << keyfile << "-new.log " << keyfile << "-old.log\n";
			out_data << "    mv " << keyfile << "-new-f.log " << keyfile << "-old-f.log\n";
			out_data << "    cp velocity.in velocity-old.in\n";
			//	out_data << "    cp " << keyfile << "-old.log $ifolder\n";
			//	out_data << "    mv MOra-old.txt $ifolder\n";
			//	out_data << "    mv MOrb-old.txt $ifolder\n";
			out_data << "    mv MOra-new.txt MOra-old.txt\n";
			out_data << "    mv MOrb-new.txt MOrb-old.txt\n";
			out_data << "    gpv input.in 1216\n";
			out_data << "done\n";
			out_data << "gpv input.in 1014\n";

			out_data.close();
		}
		// write root.in
		{
			string rootfile;

			rootfile = workpath;
			rootfile.append("/root.in");

			cout << "write " << rootfile << "\n";
			out_data.open(rootfile.c_str());
			out_data << root << "        " << root << "\n";
			out_data.close();
		}
		// write gpvyy.in
		{
			int j;
			string gpvyyfile;

			gpvyyfile = workpath;
			gpvyyfile.append("/yy.in");

			cout << "write " << gpvyyfile << "\n";
			out_data.open(gpvyyfile.c_str());
			for (j = 0; j <= nstates; j++)
			{
				if (j == root)
				{
					out_data << 1.0 << endl;
				}
				else
				{
					out_data << 0.0 << endl;
				}
			}
			for (j = 0; j <= nstates; j++)
			{
				out_data << 0.0 << endl;
			}
			out_data.close();
		}
		// update the esgs.in file
		{
			string tmpfile;
			tmpfile = "path";
			tmpfile.append(inttostring(i));
			tmpfile.append("/esgs.in");
			cout << "write " << tmpfile << endl;
			out_data.open(tmpfile.c_str());
			if (root == 0)
			{
				cout << "Can't start from ground state!\n";
			}
			else
			{
				out_data << "ES";
			}
			out_data.close();
		}
	}

	return;
error:cout << "error 1215\n";
}
#endif
