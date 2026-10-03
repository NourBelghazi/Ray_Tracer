#include "ui/style.h"

namespace style
{
  float getTextLinesHeight(size_t line_count)
  {
    return line_count * line_height;
  }

  void drawTextLines(const std::vector<std::string>& lines, float left, float top, const ofColor& color)
  {
    ofPushStyle();
    ofSetColor(color);
    float baseline = top + glyph_ascent;
    for (const std::string& line : lines) {
      ofDrawBitmapString(line, left, baseline);
      baseline += line_height;
    }
    ofPopStyle();
  }
}
