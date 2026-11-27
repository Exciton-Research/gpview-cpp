/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "header.h"
#include <FL/x.H>
#include "AllGPViewFunc.h"
#include "MainGUI.h"
#include "CubeSetting.h"
#include <vtkNew.h>
#include <vtkRendererCollection.h>

using namespace std;
fltkgui* myfltkgui = nullptr;
cubedetailsetting* mycubedetail = nullptr;
vtkRenderWindow* gpvrenwin = nullptr;
DisplayMolecule* mydisplay = nullptr;

namespace {
void process_vtk_events(void*)
{
    if (gpvrenwin && gpvrenwin->GetInteractor())
        gpvrenwin->GetInteractor()->ProcessEvents();
    Fl::repeat_timeout(0.01, process_vtk_events);
}

void usage()
{
    cout << "GPView " << GPVIEW_VERSION << "\n"
         << "Usage: gpview [FILE] [--open FILE] [--screenshot IMAGE.png] [--smoke-test]\n"
         << "       gpview --help | --version\n";
}

bool capture_png(const string& filename)
{
    vtkNew<vtkWindowToImageFilter> image;
    image->SetInput(gpvrenwin);
    image->ReadFrontBufferOff();
    vtkNew<vtkPNGWriter> writer;
    writer->SetFileName(filename.c_str());
    writer->SetInputConnection(image->GetOutputPort());
    writer->Write();
    if (writer->GetErrorCode() != 0) {
        cerr << "Unable to write screenshot: " << filename << '\n';
        return false;
    }
    return true;
}

#ifdef __APPLE__
void open_from_finder(const char* path)
{
    string error;
    if (path && !open_molecule_file(path, error))
        fl_alert("%s", error.c_str());
}
#endif
}

int main(int argc, char* argv[])
{
    bool smoke_test = false;
    string initial_file, screenshot;
    for (int i = 1; i < argc; ++i) {
        const string argument = argv[i];
        if (argument == "--help" || argument == "-h") {
            usage();
            return 0;
        }
        if (argument == "--version") {
            cout << "GPView " << GPVIEW_VERSION << '\n';
            return 0;
        }
        if (argument == "--smoke-test") {
            smoke_test = true;
        } else if (argument == "--open" || argument == "--screenshot") {
            if (i + 1 >= argc) {
                cerr << "Missing value for " << argument << '\n';
                return 2;
            }
            (argument == "--open" ? initial_file : screenshot) = argv[++i];
        } else if (argument.rfind("-psn_", 0) == 0) {
            // Older Finder versions supply a process serial number.
        } else if (!argument.empty() && argument[0] == '-') {
            cerr << "Unknown option: " << argument << '\n';
            return 2;
        } else if (smoke_test && screenshot.empty() && argument.size() >= 4 &&
                   argument.substr(argument.size() - 4) == ".png") {
            // Keep the original --smoke-test screenshot.png invocation working.
            screenshot = argument;
        } else if (initial_file.empty()) {
            initial_file = argument;
        } else {
            cerr << "Only one input file can be opened at startup.\n";
            return 2;
        }
    }
#ifdef __linux__
    if (!getenv("DISPLAY") || !*getenv("DISPLAY")) {
        cerr << "GPView requires a graphical display. Start it in your desktop session.\n";
        return 1;
    }
#endif
    // FLTK owns the application event loop (and NSApplication on macOS).
    // Initialize it before VTK creates native windows.
    fl_open_display();
    cout << "GPView " << GPVIEW_VERSION << " — Tian Shi and Ping Wang\n"
         << "Citation: doi:10.1016/j.jmgm.2016.10.015\n";
    vtkNew<vtkRenderWindowInteractor> interactor;
    vtkNew<vtkInteractorStyleTrackballCamera> style;
    vtkNew<vtkRenderWindow> window;
    gpvrenwin = window;
    window->SetSize(800, 600);
    window->SetWindowName("GPView Molecule");
    interactor->SetRenderWindow(window);
    interactor->SetInteractorStyle(style);
    style->SetMotionFactor(20);
    interactor->Initialize();
    mydisplay = new DisplayMolecule(window, 0);
    myfltkgui = new fltkgui(600, 300);
    myfltkgui->loadmolsetting();
    mycubedetail = new cubedetailsetting();
#ifdef __APPLE__
    fl_open_callback(open_from_finder);
#endif
    Fl::add_timeout(0.01, process_vtk_events);
    if (!initial_file.empty()) {
        string error;
        if (!open_molecule_file(initial_file, error)) {
            cerr << error << '\n';
            return 1;
        }
    } else if (smoke_test) {
        vector<int> atoms = {8, 1, 1};
        vector<double> x = {0.0, 0.75, -0.75};
        vector<double> y = {0.0, 0.6, 0.6};
        vector<double> z = {0.0, 0.0, 0.0};
        mydisplay->reset();
        mydisplay->gjf_log_xyz(0, 3, atoms, x, y, z, 1, 0);
    }
    if (smoke_test || !initial_file.empty()) {
        vtkRendererCollection* renderers = window->GetRenderers();
        renderers->InitTraversal();
        while (vtkRenderer* renderer = renderers->GetNextItem())
            renderer->ResetCamera();
    }
    if (smoke_test || !screenshot.empty()) {
        for (int i = 0; i < 20; ++i)
            Fl::wait(0.01);
        window->Render();
        const bool saved = screenshot.empty() || capture_png(screenshot);
        Fl::remove_timeout(process_vtk_events);
        if (!saved)
            return 1;
        cout << "Desktop startup, rendering, and event processing succeeded.\n";
        return 0;
    }
    return Fl::run();
}
#endif
