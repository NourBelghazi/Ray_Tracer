#include "scene/group.h"

std::string Group::getTypeName() const
{
  return "Groupe";
}

void Group::customDraw(const ofBaseRenderer* renderer) const
{
}

void Group::drawSelection() const
{
  for (const auto& child : getChildren()) {
    if (child->visible)
      child->drawSelection();
  }
}

bool Group::isInside(const ofRectangle& area) const
{
  for (const auto& child : getChildren()) {
    if (child->visible && child->isInside(area))
      return true;
  }
  return false;
}

void Group::setFillColor(const ofColor& color)
{
  SceneObject::setFillColor(color);
  for (const auto& child : getChildren())
    child->setFillColor(color);
}
