#pragma once

#include "ofMain.h"

class Palette
{
public:

  void add(const ofColor& color);
  void removeAt(size_t index);
  void replaceWith(const std::vector<ofColor>& new_colors);

  size_t size() const;
  const ofColor& at(size_t index) const;

private:

  std::vector<ofColor> colors;
};
