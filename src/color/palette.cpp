#include "color/palette.h"

void Palette::add(const ofColor& color)
{
  colors.push_back(color);
}

void Palette::removeAt(size_t index)
{
  if (index < colors.size())
    colors.erase(colors.begin() + index);
}

void Palette::replaceWith(const std::vector<ofColor>& new_colors)
{
  colors = new_colors;
}

size_t Palette::size() const
{
  return colors.size();
}

const ofColor& Palette::at(size_t index) const
{
  return colors.at(index);
}
