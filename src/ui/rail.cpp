#include "ui/rail.h"
#include "ui/style.h"

void Rail::setup(const std::vector<std::string>& section_names, const std::string& help_name)
{
  names = section_names;
  names.push_back(help_name);

  // largeur : le nom le plus long, plus les marges
  width = 0.0f;
  for (const std::string& name : names)
    width = std::max(width, style::textWidth(name));
  width += 2.0f * style::flat_text_inset + 2.0f * style::padding;
}

void Rail::place(const glm::vec2& top_left, float help_bottom)
{
  this->top_left = top_left;
  this->help_bottom = help_bottom;
}

int Rail::getHelpItem() const
{
  return static_cast<int>(names.size()) - 1;
}

ofRectangle Rail::getShape() const
{
  const float height = getHelpItem() * item_height + 2.0f * style::padding;
  return ofRectangle(top_left.x, top_left.y, width, height);
}

ofRectangle Rail::getHelpShape() const
{
  const float height = item_height + 2.0f * style::padding;
  return ofRectangle(top_left.x, help_bottom - height, width, height);
}

ofRectangle Rail::getItemShape(int item) const
{
  const ofRectangle box = item == getHelpItem() ? getHelpShape() : getShape();
  const float top = item == getHelpItem() ? box.y : box.y + item * item_height;
  return ofRectangle(box.x + style::padding, top + style::padding, width - 2.0f * style::padding, item_height);
}

int Rail::itemAt(int x, int y) const
{
  for (int i = 0; i < static_cast<int>(names.size()); i++)
    if (getItemShape(i).inside(x, y))
      return i;
  return -1;
}

void Rail::draw(int open_item, bool pinned) const
{
  const int hovered = itemAt(ofGetMouseX(), ofGetMouseY());

  style::drawMatteBox(getShape());
  for (int i = 0; i < getHelpItem(); i++)
    drawItem(i, open_item, pinned, hovered);

  style::drawMatteBox(getHelpShape());
  drawItem(getHelpItem(), open_item, pinned, hovered);
}

void Rail::drawItem(int item, int open_item, bool pinned, int hovered) const
{
  const ofRectangle shape = getItemShape(item);

  // entree ouverte : zone creusee + barre bleue a gauche (pleine si epinglee)
  const bool active = item == open_item;
  style::drawFlatItem(shape, active, item == hovered, style::FlatMarker::Accent, pinned ? 255 : 150);

  const ofColor color = (active || item == hovered) ? style::text : style::flat_idle_text;
  const float text_top = shape.y + (shape.height - style::line_height) / 2.0f;
  style::drawTextLines({ names[item] }, shape.x + style::flat_text_inset, text_top, color);
}
