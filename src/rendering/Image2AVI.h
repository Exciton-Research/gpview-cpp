/******************************************************************************
<GPView>
Copyright (C) <Since 2015>  <Tian Shi, Ping Wang>
SPDX-License-Identifier: Apache-2.0
******************************************************************************/
#ifdef GPVIEW_WITH_GUI
#ifndef _image2avi_h_
#define _image2avi_h_

#include "header.h"
#include "GenFunc.h"

using namespace std;
/*****************************************************************************
Relate with the gjf file. (G09)
******************************************************************************/
class image2avi {
private:

public:
	image2avi();
	~image2avi();
	void img2avi1(vector<string> imgfile, string avifile, string imgtype, int rate, int qual);
};

#endif
#endif