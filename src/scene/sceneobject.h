#pragma once

#include "ofMain.h"

class SceneObject : public ofNode
{
public:

  bool selected = false;
  bool screen_space = true;

  virtual ~SceneObject() = default;

  virtual void drawSelection() const = 0;
  virtual bool isInside(const ofRectangle& area) const = 0;
};
