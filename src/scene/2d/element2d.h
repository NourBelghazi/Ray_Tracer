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
    const glm::vec3 global_scale = getGlobalScale();
	  const float w = getWidth() / global_scale.x;
	  const float h = getHeight() / global_scale.y;
	  const glm::mat4 matrix = getGlobalTransformMatrix();

    const glm::vec2 corners[4] =
    {
		  glm::vec2(0, 0), glm::vec2(w, 0),
		  glm::vec2(0, h), glm::vec2(w, h)
	  };

    ofRectangle bounds;
	for (int i = 0; i < 4; i++)
  {
		glm::vec4 p = matrix * glm::vec4(corners[i], 0.0f, 1.0f);
		if (i == 0)
			bounds.set(p.x, p.y, 0, 0);
		else
			bounds.growToInclude(p.x, p.y);
  }
	return bounds;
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

