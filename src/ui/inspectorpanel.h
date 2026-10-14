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
  ofxLabel variant_name;
  ofxLabel color_mode_name;
  ofEventListener attributes_listener;

  SceneObject* target = nullptr;
  bool loading_from_target = false;

  void loadFromTarget();
  void applyToTarget(const ofAbstractParameter& changed);
};
