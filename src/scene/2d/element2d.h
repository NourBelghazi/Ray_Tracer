#pragma once

#include "ofMain.h"
#include "scene/sceneobject.h"

class Element2D : public SceneObject {
public:
	virtual float getWidth() const = 0;
	virtual float getHeight() const = 0;

	bool containsPoint(const glm::vec2 & point) const {
		glm::vec2 pos(getGlobalPosition().x, getGlobalPosition().y);
		glm::vec2 local = point - pos;

		float rad = -ofDegToRad(rotation_z);
		float c = cos(rad);
		float s = sin(rad);
		glm::vec2 rotated(local.x * c - local.y * s, local.x * s + local.y * c);

		return rotated.x >= 0 && rotated.x <= getWidth() && rotated.y >= 0 && rotated.y <= getHeight();
	}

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

