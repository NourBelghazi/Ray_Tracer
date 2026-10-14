#pragma once

#include "scene/3d/element3d.h"
#include "ofxAssimpModelLoader.h"

class Model : public Element3D {
public:

	std::shared_ptr<ofxAssimpModelLoader> model = std::make_shared<ofxAssimpModelLoader>();
	ofCamera * camera = nullptr;
	int variant = 0;
	static const int variant_count = 5;
	static std::string getVariantName(int variant);
	std::string getTypeName() const override;
	void customDraw(const ofBaseRenderer * renderer) const override;
	void drawSelection() const override;
	bool isInside(const ofRectangle& area) const override;
	std::unique_ptr<SceneObject> clone() const override;
	void drawForPicking() const override;

private:
	void drawVariant(bool picking) const;
};
