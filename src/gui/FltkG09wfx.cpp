/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "FltkG09wfx.h"

using namespace std;
/*****************************************************************************
constructor
******************************************************************************/
interfacewfx::interfacewfx()
{
	mywin = new Fl_Double_Window(500, 240, "WFX");
	//mywin->position(30, 300);
	mywin->callback(wfx_int_close_cb);

	mywin->add(box1);
	mywin->add(box2);
	mywin->add(box3);
	mywin->add(box4);
	mywin->add(box5);

	but_open_wfx->callback(wfx_int_load_wfx_cb);
	mywin->add(but_open_wfx);

	choice_method->add("Restricted");
	choice_method->add("UnRestricted");
	choice_method->add("Restricted-Open");
	choice_method->value(0);
	choice_method->callback(wfx_int_option_method_cb);
	mywin->add(choice_method);

	choice_option->add("Get Cartesian Coordinates -> xyz"); //0
	choice_option->add("Get Cartesian Coordinates -> gjf"); //1
	choice_option->add("Generate Molecular Orbitals -> cub"); //2
	choice_option->add("Generate SCF Density -> cub"); //3
	choice_option->add("Generate Hole-Particle and Transition Densities (1NTO) -> cub");//4
	choice_option->add("Generate Hole-Particle and Transition Densities (AllNTO) -> cub");//5
	choice_option->add("Generate Attachment and Detachment Densities (NDOs) -> cub");//6
	choice_option->add("Generate CI Density -> cub (NOs)");//7
	choice_option->add("Generate Gradient Norm of Density -> cub (SCF)");//8
	choice_option->add("Generate Laplacian of Density -> cub (SCF)");//9
	choice_option->callback(wfx_int_option_cb);
	mywin->add(choice_option);

	choice_orbital->callback(wfx_int_option_orbital_cb);
	mywin->add(choice_orbital);

	choice_density->add("Total Density");
	choice_density->add("Alpha Density");
	choice_density->add("Beta Density");
	choice_density->add("Spin Density");
	choice_density->value(-1);
	choice_density->callback(wfx_int_option_density_cb);
	mywin->add(choice_density);

	choice_qaulity->callback(wfx_int_option_quality_cb);
	choice_qaulity->add("Bad (Fast)");
	choice_qaulity->add("Medium");
	choice_qaulity->add("Good (Slow)");
	choice_qaulity->value(2);
	mywin->add(choice_qaulity);

	but_out_dir->callback(wfx_int_save_dir_cb);
	mywin->add(but_out_dir);

	but_go->callback(wfx_int_begin_cb);
	mywin->add(but_go);

	mywin->show();
}
/*****************************************************************************
destructor
******************************************************************************/
interfacewfx::~interfacewfx()
{
	mywin->hide();
}
/*****************************************************************************
orbital
******************************************************************************/
void interfacewfx::set_choice_orbital(int range)
{
	choice_orbital->add("All");
	choice_orbital->add("HOMO, LUMO");
	choice_orbital->add("HOMO-2 \~ LUMO+2");
	for (int i = 1; i <= range; i++)
	{
		choice_orbital->add(inttostring(i).c_str());
	}
}

#endif