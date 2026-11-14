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
  ofxLabel finish_name;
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
    Other
  };
  TargetKind shown_kind = TargetKind::None;

  static TargetKind kindOf(const SceneObject* target);
  void rebuildPanel(TargetKind kind);
  void loadFromTarget();
  void applyToTarget(const ofAbstractParameter& changed);
};
