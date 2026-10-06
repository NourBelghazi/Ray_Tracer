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
  ofxToggle transform_mode;
  ofxToggle translate_mode;
  ofxToggle rotate_x_mode;
  ofxToggle rotate_y_mode;
  ofxToggle rotate_z_mode;
  ofxButton import_image_button;
  ofxButton import_model_button;
  ofxButton undo_button;
  ofxButton redo_button;

  ofxFloatSlider stroke_width;
  ofxColorSlider stroke_color;
  ofxColorSlider fill_color;
  ofxColorSlider background_color;
  ofxToggle hsb_mode;

  ofxFloatSlider stroke_hue;
  ofxFloatSlider stroke_sat;
  ofxFloatSlider stroke_bri;

  ofxFloatSlider fill_hue;
  ofxFloatSlider fill_sat;
  ofxFloatSlider fill_bri;

  ofxFloatSlider background_hue;
  ofxFloatSlider background_sat;
  ofxFloatSlider background_bri;


  void setup();
  void draw();
  bool isClickOnPanel(int x, int y);
  void setShowSaturation(bool show);

private:

  bool show_saturation = false;
  bool updating_from_code = false;

  void rebuildPanel();
  void onStrokeColorChanged(ofColor& color);
  void onFillColorChanged(ofColor & color);
  void onBackgroundColorChanged(ofColor & color);
  void onStrokeHsbChanged(float & value);
  void onFillHsbChanged(float & value);
  void onBackgroundHsbChanged(float & value);
  void onHsbModeChanged(bool & enabled);
  void onTransformModeChanged(bool & enabled);
  void onTranslateModeChanged(bool & enabled);
  void onRotateXModeChanged(bool & enabled);
  void onRotateYModeChanged(bool & enabled);
  void onRotateZModeChanged(bool & enabled);

};
