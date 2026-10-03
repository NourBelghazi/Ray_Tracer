#pragma once

#include "ofMain.h"
#include "ofxGui.h"

enum class ColorMode
{
  Rgb,
  Hsb
};

class ColorControl
{
public:

  void setup(const std::string& subject, const ofColor& initial);
  void addTo(ofxGuiGroup& group, ColorMode mode);

  void set(const ofColor& new_color);
  ofColor get() const;
  ofParameter<ofColor>& getParameter();

private:

  ofParameter<ofColor> color;
  ofParameter<float> hue;
  ofParameter<float> saturation;
  ofParameter<float> brightness;

  ofxColorSlider color_slider;
  ofxFloatSlider hue_slider;
  ofxFloatSlider saturation_slider;
  ofxFloatSlider brightness_slider;

  ofEventListeners listeners;
  bool synchronizing = false;

  void syncHsbFromColor();
  void syncColorFromHsb();
};
