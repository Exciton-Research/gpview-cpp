/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "header.h"
#include "AllGPViewFunc.h"
#include "MainGUI.h"
#include "CubeSetting.h"
#include <vtkRendererCollection.h>

using namespace std;
// fltk
fltkgui* myfltkgui;
cubedetailsetting* mycubedetail;
// vtk
vtkRenderWindow* gpvrenwin;
DisplayMolecule* mydisplay;

namespace {
void process_vtk_events(void*)
{
    if (gpvrenwin && gpvrenwin->GetInteractor())
        gpvrenwin->GetInteractor()->ProcessEvents();
    Fl::repeat_timeout(0.01, process_vtk_events);
}
}
/******************************************************************************
Main function.
******************************************************************************/
int main(int argc, char *argv[]) 
{
    const bool smoke_test = argc >= 2 && string(argv[1]) == "--smoke-test";
    if (argc >= 2 && string(argv[1]) == "--help") {
        cout << "Usage: gpview [--help | --smoke-test [screenshot.png]]\n";
        return 0;
    }
    if ((!smoke_test && argc != 1) || (smoke_test && argc > 3)) {
        cerr << "Usage: gpview [--help | --smoke-test [screenshot.png]]\n";
        return 2;
    }
	cout << "----------------------------------------------------------------------------" << endl;
	cout << "GPView is developed and maintained by Tian Shi and Ping Wang." << endl;
	cout << "GPView is developed for Visualization and Analysis purpose." << endl;
	cout << "Please cite:" << endl;
	cout << "Tian Shi, Ping Wang, GPView: A program for wave function analysis and visualization, Journal of Molecular Graphics and Modelling, Volume 70, November 2016, Pages 305-314, ISSN 1093-3263, http://dx.doi.org/10.1016/j.jmgm.2016.10.015." << endl;
	//cout << "T. Shi and P. Wang. \"GPView: a program for wave function analysis and visualization.\" arXiv preprint arXiv:1602.07302 (2016)." << endl;
	cout << "----------------------------------------------------------------------------" << endl;
	/* VTK window main */
	vtkRenderer* myrenderer = vtkRenderer::New();
	vtkRenderWindowInteractor* myinteractor = vtkRenderWindowInteractor::New();
	vtkInteractorStyleTrackballCamera* style = vtkInteractorStyleTrackballCamera::New();
	gpvrenwin = vtkRenderWindow::New();

	gpvrenwin->AddRenderer(myrenderer);
	gpvrenwin->SetSize(800, 600);
	//gpvrenwin->SetPosition(650, 120);
	gpvrenwin->SetWindowName("GPView Molecule");
	gpvrenwin->SetInteractor(myinteractor);
	myinteractor->Initialize();
	myinteractor->SetInteractorStyle(style);
	style->SetMotionFactor(20);

	mydisplay = new DisplayMolecule(gpvrenwin, 0);

	/* FLTK window main */
	myfltkgui = new fltkgui(600, 300);
	myfltkgui->loadmolsetting();
	mycubedetail = new cubedetailsetting();

    // FLTK and VTK own separate windows. Pump both event queues on one thread.
    Fl::add_timeout(0.01, process_vtk_events);
    if (smoke_test) {
        // Exercise the existing molecule renderer with a synthetic water geometry.
        vector<int> atoms = {8, 1, 1};
        vector<double> x = {0.0, 0.75, -0.75};
        vector<double> y = {0.0, 0.6, 0.6};
        vector<double> z = {0.0, 0.0, 0.0};
        mydisplay->reset();
        mydisplay->gjf_log_xyz(0, 3, atoms, x, y, z, 1, 0);
        vtkRendererCollection* renderers = gpvrenwin->GetRenderers();
        renderers->InitTraversal();
        while (vtkRenderer* renderer = renderers->GetNextItem())
            renderer->ResetCamera();
        for (int i = 0; i < 20; ++i)
            Fl::wait(0.01);
        gpvrenwin->Render();
        if (argc == 3) {
            vtkWindowToImageFilter* image = vtkWindowToImageFilter::New();
            image->SetInput(gpvrenwin);
            image->ReadFrontBufferOff();
            vtkPNGWriter* writer = vtkPNGWriter::New();
            writer->SetFileName(argv[2]);
            writer->SetInputConnection(image->GetOutputPort());
            writer->Write();
            writer->Delete();
            image->Delete();
        }
        Fl::remove_timeout(process_vtk_events);
        cout << "Desktop startup, molecule rendering, and event processing succeeded.\n";
        return 0;
    }
	return (Fl::run());
}

#endif
