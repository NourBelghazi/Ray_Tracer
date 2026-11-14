#pragma once

#include "ofMain.h"
#include "scene/2d/element2d.h"

class Image : public Element2D {
public:

  float saturation = 1.0f;
  int convolution = 0;

  bool load(const std::string& path);
  void grabScreen(int x, int y, int width, int height);
  bool save(const std::string& path) const;
  void resize(int width, int height);
  void setSaturation(float value);
  void setConvolution(int value);
  std::string getTypeName() const override;
  std::unique_ptr<SceneObject> clone() const override;
  void drawForPicking() const override;
  void customDraw(const ofBaseRenderer* renderer) const override;

  float getWidth() const override;
  float getHeight() const override;
  bool isAllocated() const;
  const ofPixels & getPixels() const;
  void drawSelection() const override;

private:

  ofImage original;
  ofImage image;

  void refresh();
  void applySaturation();
};
