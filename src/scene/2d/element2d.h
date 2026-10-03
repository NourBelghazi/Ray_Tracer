#pragma once

#include "ofMain.h"
#include "scene/sceneobject.h"

class Element2D : public SceneObject
{
public:

  virtual float getWidth() const = 0;
  virtual float getHeight() const = 0;

  ofRectangle getScreenBounds() const
  {
    const glm::vec3 position = getGlobalPosition();
    return ofRectangle(position.x, position.y, getWidth(), getHeight());
  }

  void drawSelection() const override
  {
    ofPushStyle();
    ofNoFill();
    ofSetColor(0, 170, 255);
    ofDrawRectangle(getScreenBounds());
    ofPopStyle();
  }

  bool isInside(const ofRectangle& area) const override
  {
    return area.intersects(getScreenBounds());
  }
};
