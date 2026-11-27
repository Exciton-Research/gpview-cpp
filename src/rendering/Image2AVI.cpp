/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "Image2AVI.h"
#include <vtkNew.h>
#include <vtkSmartPointer.h>
#include <stdexcept>

using namespace std;
/*****************************************************************************
constructor
******************************************************************************/
image2avi::image2avi()
{

}
image2avi::~image2avi()
{

}
/*****************************************************************************
convert
******************************************************************************/
void image2avi::img2avi1(vector<string> imgfile, string avifile, string imgtype, int rate, int qual)
{
    if (imgfile.empty() || rate <= 0 || qual < 0 || qual > 2)
        throw std::runtime_error("Select images, a positive frame rate, and a valid quality.");
    vtkSmartPointer<vtkImageReader2> reader;
    if (imgtype == "png") reader = vtkSmartPointer<vtkPNGReader>::New();
    else if (imgtype == "jpg") reader = vtkSmartPointer<vtkJPEGReader>::New();
    else if (imgtype == "bmp") reader = vtkSmartPointer<vtkBMPReader>::New();
    else if (imgtype == "tif") reader = vtkSmartPointer<vtkTIFFReader>::New();
    else if (imgtype == "pnm") reader = vtkSmartPointer<vtkPNMReader>::New();
    else throw std::runtime_error("Unsupported image format: " + imgtype);

    // Encode the image pixels directly; no extra render window or deleted reader.
    vtkNew<vtkOggTheoraWriter> writer;
    writer->SetFileName(avifile.c_str());
    writer->SetInputConnection(reader->GetOutputPort());
    writer->SetRate(rate);
    writer->SetQuality(qual);
    int width = 0, height = 0;
    for (size_t i = 0; i < imgfile.size(); ++i) {
        if (!reader->CanReadFile(imgfile[i].c_str()))
            throw std::runtime_error("Cannot read image: " + imgfile[i]);
        reader->SetFileName(imgfile[i].c_str());
        reader->Update();
        const int* dimensions = reader->GetOutput()->GetDimensions();
        if (i == 0) {
            width = dimensions[0];
            height = dimensions[1];
            writer->Start();
        } else if (width != dimensions[0] || height != dimensions[1]) {
            writer->End();
            throw std::runtime_error("All movie frames must have the same dimensions.");
        }
        writer->Write();
        if (writer->GetErrorCode() != 0) {
            writer->End();
            throw std::runtime_error("Unable to encode movie: " + avifile);
        }
    }
    writer->End();
}
#endif
