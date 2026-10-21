#include "ui/palettepanel.h"
#include "ui/style.h"

void PalettePanel::setup(Palette& palette, ofParameter<ofColor>& current_color)
{
  this->palette = &palette;
  this->current_color.makeReferenceTo(current_color);

  panel.setup("Palette", "palette.xml");

  add_current_color.setName(style::label("Ajouter une couleur"));
  panel.add(add_current_color);
  listeners.push(add_current_color.newListener([this] {
    this->palette->add(this->current_color.get());
  }));

  harmonies_group.setup(style::label("Harmonies"));
  for (size_t i = 0; i < all_harmonies.size(); i++) {
    Harmony harmony = all_harmonies[i];
    harmony_buttons[i].setName(style::label(toString(harmony)));
    harmonies_group.add(harmony_buttons[i]);
    listeners.push(harmony_buttons[i].newListener([this, harmony] {
      this->palette->replaceWith(generateHarmony(this->current_color.get(), harmony));
    }));
  }
  panel.add(&harmonies_group);
}

void PalettePanel::place(const glm::vec2& top_left)
{
  if (panel.getPosition() != glm::vec3(top_left, 0.0f))
    panel.setPosition(top_left.x, top_left.y);
}

void PalettePanel::draw()
{
  const ofRectangle area = getSwatchArea();

  // panneau mat derriere la palette et ses pastilles
  ofRectangle back = getShape();
  back.growToInclude(back.getTopLeft() - glm::vec3(3.0f, 3.0f, 0.0f));
  back.growToInclude(back.getBottomRight() + glm::vec3(3.0f, 3.0f, 0.0f));
  style::drawMatteBox(back);

  panel.draw();

  drawSwatches();

  const float hints_top = area.getBottom() - style::padding - style::getTextLinesHeight(usage_hints.size());
  style::drawTextLines(usage_hints, area.getLeft() + style::padding, hints_top, style::hint_text);
}

bool PalettePanel::contains(int x, int y) const
{
  return getShape().inside(x, y);
}

ofRectangle PalettePanel::getShape() const
{
  return panel.getShape().getUnion(getSwatchArea());
}

void PalettePanel::mousePressed(int x, int y, int button)
{
  std::optional<size_t> index = findSwatchAt(x, y);
  if (!index)
    return;

  const bool shift = ofGetKeyPressed(OF_KEY_SHIFT)
	  || ofGetKeyPressed(OF_KEY_LEFT_SHIFT)
	  || ofGetKeyPressed(OF_KEY_RIGHT_SHIFT);

  if (shift){
    palette->removeAt(*index);
    return;
  }

  const ofColor picked = palette->at(*index);
  if (button == OF_MOUSE_BUTTON_RIGHT)
    ofNotifyEvent(background_color_picked, picked);
  else
    ofNotifyEvent(fill_color_picked, picked);
}

int PalettePanel::getSwatchColumns() const
{
  return std::max(1, static_cast<int>((panel.getWidth() + swatch_gap) / (swatch_size + swatch_gap)));
}

size_t PalettePanel::getSwatchRows() const
{
  const size_t columns = getSwatchColumns();
  return (palette->size() + columns - 1) / columns;
}

ofRectangle PalettePanel::getSwatchRect(size_t index) const
{
  const int columns = getSwatchColumns();
  const float step = swatch_size + swatch_gap;
  const ofRectangle shape = panel.getShape();

  return ofRectangle(
    shape.getLeft() + (index % columns) * step,
    shape.getBottom() + swatch_gap + (index / columns) * step,
    swatch_size,
    swatch_size);
}

ofRectangle PalettePanel::getSwatchArea() const
{
  const ofRectangle shape = panel.getShape();
  const float swatches_height = swatch_gap + getSwatchRows() * (swatch_size + swatch_gap);
  const float hints_height = style::getTextLinesHeight(usage_hints.size()) + style::padding;

  return ofRectangle(shape.getLeft(), shape.getBottom(), shape.getWidth(), swatches_height + hints_height);
}

std::optional<size_t> PalettePanel::findSwatchAt(int x, int y) const
{
  for (size_t i = 0; i < palette->size(); i++) {
    if (getSwatchRect(i).inside(x, y))
      return i;
  }
  return std::nullopt;
}

void PalettePanel::drawSwatches() const
{
  const std::optional<size_t> hovered = findSwatchAt(ofGetMouseX(), ofGetMouseY());

  ofPushStyle();
  for (size_t i = 0; i < palette->size(); i++) {
    const ofRectangle swatch = getSwatchRect(i);

    ofFill();
    ofSetColor(palette->at(i));
    ofDrawRectangle(swatch);

    ofNoFill();
    ofSetLineWidth(hovered == i ? 3.0f : 1.0f);
    ofSetColor(hovered == i ? ofColor::white : style::header_background);
    ofDrawRectangle(swatch);
  }
  ofPopStyle();
}
