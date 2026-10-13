#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include "color/palette.h"
#include "color/harmony.h"

class PalettePanel
{
public:

  ofEvent<const ofColor> fill_color_picked;
  ofEvent<const ofColor> background_color_picked;

  void setup(Palette& palette, ofParameter<ofColor>& current_color);
  void place(const glm::vec2& top_left);
  void draw();
  bool contains(int x, int y) const;
  ofRectangle getShape() const;
  void mousePressed(int x, int y, int button);

private:

  static constexpr float swatch_size = 24.0f;
  static constexpr float swatch_gap = 4.0f;

  const std::vector<std::string> usage_hints = {
    "clic : remplissage",
    "clic droit : fond",
    "shift + clic : retirer" };

  Palette* palette = nullptr;
  ofParameter<ofColor> current_color;

  ofxPanel panel;
  ofParameter<void> add_current_color;
  ofxGuiGroup harmonies_group;
  std::array<ofParameter<void>, all_harmonies.size()> harmony_buttons;
  ofEventListeners listeners;

  int getSwatchColumns() const;
  size_t getSwatchRows() const;
  ofRectangle getSwatchRect(size_t index) const;
  ofRectangle getSwatchArea() const;
  std::optional<size_t> findSwatchAt(int x, int y) const;
  void drawSwatches() const;
};
