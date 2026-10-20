#pragma once

#include "ofMain.h"

namespace style
{
  constexpr float margin = 10.0f;
  constexpr float panel_gap = 6.0f;
  constexpr float padding = 4.0f;
  constexpr float line_height = 14.0f;
  constexpr float glyph_ascent = 10.0f;

  const ofColor panel_background(0, 0, 0, 220);
  const ofColor header_background(80);
  const ofColor text(230);
  const ofColor muted_text(120);
  const ofColor hint_text(150);
  const ofColor selection_highlight(0, 170, 255, 120);

  float getTextLinesHeight(size_t line_count);
  void drawTextLines(const std::vector<std::string>& lines, float left, float top, const ofColor& color);

  // panneau mat en relief : ombre portee, degrade vertical, biseau clair / sombre
  void drawMatteBox(const ofRectangle& box);
  // zone creusee dans un panneau : biseau inverse (sombre en haut, clair en bas)
  void drawInsetBox(const ofRectangle& box, const ofColor& fill);
}
