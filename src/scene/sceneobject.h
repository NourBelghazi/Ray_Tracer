#pragma once

#include "ofMain.h"

class SceneObject : public ofNode
{
public:

  bool selected = false;
  bool screen_space = true;
  float rotation_z = 0.0f;

  virtual ~SceneObject() = default;

  virtual void drawSelection() const = 0;
  virtual bool isInside(const ofRectangle& area) const = 0;
};
