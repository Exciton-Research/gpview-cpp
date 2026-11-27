/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#include "Image2AVI.h"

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
//#ifdef _WIN32
//	vtkAVIWriter* myaviw = vtkAVIWriter::New();
//#endif
	vtkOggTheoraWriter* myaviw = vtkOggTheoraWriter::New();
	vtkPNGReader* mypngreader = vtkPNGReader::New();
	if (imgtype == "jpg")
	{
		mypngreader->Delete();
		vtkJPEGReader* mypngreader = vtkJPEGReader::New();
	}
	if (imgtype == "bmp")
	{
		mypngreader->Delete();
		vtkBMPReader* mypngreader = vtkBMPReader::New();
	}
	if (imgtype == "tif")
	{
		mypngreader->Delete();
		vtkTIFFReader* mypngreader = vtkTIFFReader::New();
	}
	if (imgtype == "pnm")
	{
		mypngreader->Delete();
		vtkPNMReader* mypngreader = vtkPNMReader::New();
	}
	vtkImageViewer2* myview = vtkImageViewer2::New();
	vtkWindowToImageFilter* mywintoimg1 = vtkWindowToImageFilter::New();

	mywintoimg1->SetInput(myview->GetRenderWindow());
	myaviw->SetFileName(avifile.c_str());
	myaviw->SetInputConnection(mywintoimg1->GetOutputPort());
	
	myaviw->SetRate(rate);
	myaviw->SetQuality(qual);
	
	myaviw->Start();
	for (int i = 0; i <= imgfile.size() - 1; i++)
	{
		cout << imgfile.at(i) << endl;
		mypngreader->SetFileName(imgfile.at(i).c_str());
		mypngreader->Modified();
		myview->SetInputConnection(mypngreader->GetOutputPort());
		myview->Render();
		mywintoimg1->Modified();
		myaviw->Write();
	}
	cout << "Finished!" << endl;
	myaviw->End();
	mypngreader->Delete();
	myaviw->Delete();
	mywintoimg1->Delete();
	myview->Delete();
}

#endif