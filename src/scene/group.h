#pragma once

#include "ofMain.h"
#include "scene/sceneobject.h"

class Group : public SceneObject
{
public:

  std::string getTypeName() const override;
  void customDraw(const ofBaseRenderer* renderer) const override;
  void drawSelection() const override;
  bool isInside(const ofRectangle& area) const override;
  void setFillColor(const ofColor& color) override;
};
