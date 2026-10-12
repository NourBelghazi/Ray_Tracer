#pragma once

#include "scene/3d/element3d.h"
#include "ofxAssimpModelLoader.h"

class Model : public Element3D {
public:
	mutable ofxAssimpModelLoader model;
	ofCamera * camera = nullptr;
	std::string getTypeName() const override;
	void customDraw(const ofBaseRenderer * renderer) const override;
	void drawSelection() const override;
	bool isInside(const ofRectangle& area) const override;
};
