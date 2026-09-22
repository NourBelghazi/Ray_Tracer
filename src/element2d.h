#pragma once

#include "ofMain.h"

class Element2D
{
public:

  glm::vec2 position = glm::vec2(0.0f, 0.0f);
  float scale = 1.0f;
  bool selected = false;

  virtual ~Element2D() = default;

  virtual void draw() const = 0;
  virtual float getWidth() const = 0;
  virtual float getHeight() const = 0;

  void drawSelection() const
  {
    ofPushStyle();
    ofNoFill();
    ofSetColor(0, 170, 255);
    ofDrawRectangle(position.x, position.y, getWidth(), getHeight());
    ofPopStyle();
  }
};
