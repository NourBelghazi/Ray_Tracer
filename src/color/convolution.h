#pragma once

#include "ofMain.h"

const int convolution_count = 4;

ofPixels applyConvolution(const ofPixels & source, int filter);
std::string getConvolutionName(int filter);
