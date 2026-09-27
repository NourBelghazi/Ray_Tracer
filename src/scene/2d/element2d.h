#pragma once

#include "ofMain.h"
#include "scene/sceneobject.h"

class Element2D : public SceneObject
{
public:

  virtual float getWidth() const = 0;
  virtual float getHeight() const = 0;

  void drawSelection() const override
  {
    ofPushStyle();
    ofNoFill();
    ofSetColor(0, 170, 255);
    ofDrawRectangle(getPosition().x, getPosition().y, getWidth(), getHeight());
    ofPopStyle();
  }

  bool isInside(const ofRectangle& area) const override
  {
    ofRectangle bounds(getPosition().x, getPosition().y, getWidth(), getHeight());
    return area.intersects(bounds);
  }
};
