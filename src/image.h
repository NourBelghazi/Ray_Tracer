#pragma once

#include "ofMain.h"

class Image
{
public:

  glm::vec2 position = glm::vec2(0.0f, 0.0f);
  float scale = 1.0f;
  float saturation = 1.0f;

  bool load(const std::string& path);
  void grabScreen(int x, int y, int width, int height);
  bool save(const std::string& path) const;
  void resize(int width, int height);
  void setSaturation(float value);
  void draw() const;

  float getWidth() const;
  float getHeight() const;
  bool isAllocated() const;

private:

  ofImage original;
  ofImage image;

  void refresh();
  void applySaturation();
};
