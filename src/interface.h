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
  ofxButton importButton;

  ofxFloatSlider strokeWidth;
  ofxColorSlider strokeColor;
  ofxColorSlider fillColor;
  ofxColorSlider backgroundColor;
  ofxToggle hsbMode;

  ofxFloatSlider strokeHue;
  ofxFloatSlider strokeSat;
  ofxFloatSlider strokeBri;

  ofxFloatSlider fillHue;
  ofxFloatSlider fillSat;
  ofxFloatSlider fillBri;

  ofxFloatSlider backgroundHue;
  ofxFloatSlider backgroundSat;
  ofxFloatSlider backgroundBri;


  void setup();
  void draw();
  bool isClickOnPanel(int x, int y);
  void setShowSaturation(bool show);

private:

  bool showSaturation = false;
  bool updatingFromCode = false;

  void rebuildPanel();
  void onStrokeColorChanged(ofColor& color);
  void onFillColorChanged(ofColor & color);
  void onBackgroundColorChanged(ofColor & color);
  void onStrokeHsbChanged(float & value);
  void onFillHsbChanged(float & value);
  void onBackgroundHsbChanged(float & value);
  void onHsbModeChanged(bool & enabled);

};
