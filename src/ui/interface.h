#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include "ui/colorcontrol.h"
#include "ui/toolbar.h"
#include "ui/statusbar.h"

class Interface
{
public:

  ToolBar toolbar;
  ofxButton import_button;
  ofxFloatSlider saturation;
  ofxFloatSlider stroke_width;

  ColorControl stroke_color;
  ColorControl fill_color;
  ColorControl background_color;

  void setup(const std::vector<Tool*>& tools);
  void draw(const StatusReport& report);
  bool contains(int x, int y) const;
  void setShowSaturation(bool show);

private:

  ofxPanel panel;
  ofxToggle hsb_mode;
  StatusBar status_bar;

  bool show_saturation = false;
  bool panel_needs_rebuild = true;

  void rebuildPanel();
  void onHsbModeChanged(bool& enabled);
};
