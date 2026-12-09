#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include "scene/sceneobject.h"

class InspectorPanel
{
public:

  void setup();
  void inspect(SceneObject* target);
  void place(const glm::vec2& top_left);
  void draw();
  bool contains(int x, int y) const;
  ofRectangle getShape() const;

private:

  ofxPanel panel;
  ofxLabel target_name;
  ofParameterGroup attributes;
  ofParameter<float> position_x;
  ofParameter<float> position_y;
  ofParameter<float> rotation;
  ofParameter<float> scale;
  ofParameter<bool> visible;
  ofParameter<float> opacity;
  ofParameter<bool> behind_3d;
  ofParameter<float> tile;
  ofParameter<float> scroll_x;
  ofParameter<float> scroll_y;
  ofParameter<int> wrap;
  ofParameter<bool> filter;
  ofParameter<int> texture_index;
  ofParameter<float> spin;
  ofParameter<float> noise_detail;
  ofParameter<ofColor> noise_color;
  ofParameter<float> brick_scale;
  ofParameter<ofColor> brick_color;
  ofParameter<int> curve_resolution;
  ofParameter<ofColor> curve_color;
  ofParameter<float> curve_thickness;
  ofParameter<bool> curve_show_points;
  ofxButton change_curve_button;
  ofxButton new_points_button;
  ofxLabel curve_name;
  ofxLabel texture_name;
  ofxButton change_texture_button;
  ofxButton change_wrap_button;
  ofxLabel wrap_name;
  ofxLabel finish_name;
  ofxLabel material_name;   // materiau (7.2)
  ofxLabel variant_name;
  ofxLabel color_mode_name;
  ofxLabel texture_filter_name;
  ofxLabel convolution_name;
  ofEventListener attributes_listener;

  SceneObject* target = nullptr;
  bool loading_from_target = false;

  // controles affiches selon le type de l'objet inspecte
  enum class TargetKind
  {
    None,
    Element2D,
    Model3D,
    Primitive3D,
    TexturedPlane,
    Curve,
    Other
  };
  TargetKind shown_kind = TargetKind::None;
  int shown_texture_index = -1;

  static TargetKind kindOf(const SceneObject* target);
  void rebuildPanel(TargetKind kind);
  void loadFromTarget();
  void applyToTarget(const ofAbstractParameter& changed);
  void onNewPointsClicked();
  void onChangeCurveClicked();
  void onChangeTextureClicked();
  void onChangeWrapClicked();
};
