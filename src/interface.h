#pragma once

#include "ofMain.h"
#include "ofxGui.h"

class Interface
{
public:

  ofxPanel panel;
  ofxFloatSlider saturation;
  ofxFloatSlider scale;
  ofxToggle crop_mode;

  void setup();
  void draw();
  bool isClickOnPanel(int x, int y);
  void setShowSaturation(bool show);

private:

  bool showSaturation = false;

  void rebuildPanel();
};
