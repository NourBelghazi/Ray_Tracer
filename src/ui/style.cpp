#include "ui/style.h"
#include "ofxGui.h"

namespace style
{
  namespace
  {
    ofTrueTypeFont font;
    bool font_loaded = false;
    const char* font_path = "C:/Windows/Fonts/segoeui.ttf";
    const int font_size = 9;

    const ofColor theme_header(62, 62, 68);
    const ofColor theme_background(0, 0, 0, 70);
    const ofColor theme_border(28, 28, 32);
    const ofColor theme_fill(0, 130, 200);
    const ofColor theme_text(232);

    // police de secours (bitmap) : elle ne sait pas afficher les accents
    std::string stripAccents(const std::string& text)
    {
      static const std::vector<std::pair<std::string, std::string>> replacements = {
        { "\xC3\xA9", "e" }, { "\xC3\xA8", "e" }, { "\xC3\xAA", "e" }, { "\xC3\xAB", "e" },
        { "\xC3\xA0", "a" }, { "\xC3\xA2", "a" }, { "\xC3\xA7", "c" }, { "\xC3\xAE", "i" },
        { "\xC3\xAF", "i" }, { "\xC3\xB4", "o" }, { "\xC3\xB9", "u" }, { "\xC3\xBB", "u" },
        { "\xC3\x89", "E" }, { "\xC3\x88", "E" }, { "\xC3\x80", "A" }, { "\xC3\x87", "C" },
        { "\xC2\xB0", " deg" }, { "\xCE\xB8", "theta" }, { "\xCF\x86", "phi" }, { "\xC2\xB7", "-" } };
      std::string result = text;
      for (const auto& pair : replacements) {
        size_t position = 0;
        while ((position = result.find(pair.first, position)) != std::string::npos) {
          result.replace(position, pair.first.size(), pair.second);
          position += pair.second.size();
        }
      }
      return result;
    }
  }

  void setupTheme()
  {
    if (ofFile::doesFileExist(font_path, false)) {
      ofTrueTypeFontSettings settings(font_path, font_size);
      settings.antialiased = true;
      settings.addRanges(ofAlphabet::Latin);
      settings.addRange(ofUnicode::Greek);
      font_loaded = font.load(settings);
      if (font_loaded)
        ofxGuiSetFont(font_path, font_size, true, true);
    }

    // memes teintes que les panneaux mats (repere XYZ, histogramme)
    ofxGuiSetHeaderColor(theme_header);
    ofxGuiSetBackgroundColor(theme_background);
    ofxGuiSetBorderColor(theme_border);
    ofxGuiSetFillColor(theme_fill);
    ofxGuiSetTextColor(theme_text);
    ofxGuiSetDefaultWidth(230);
    ofxGuiSetDefaultHeight(20);
  }

  void applyTheme(ofxBaseGui& control)
  {
    control.setHeaderBackgroundColor(theme_header);
    control.setBackgroundColor(theme_background);
    control.setBorderColor(theme_border);
    control.setFillColor(theme_fill);
    control.setTextColor(theme_text);
  }

  bool hasFont()
  {
    return font_loaded;
  }

  std::string label(const std::string& text)
  {
    return font_loaded ? text : stripAccents(text);
  }

  float textWidth(const std::string& text)
  {
    if (font_loaded)
      return font.stringWidth(text);
    return stripAccents(text).size() * 8.0f;
  }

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
      if (font_loaded)
        font.drawString(line, left, baseline);
      else
        ofDrawBitmapString(stripAccents(line), left, baseline);
      baseline += line_height;
    }
    ofPopStyle();
  }

  void drawMatteBox(const ofRectangle& box)
  {
    ofPushStyle();

    // ombre portee legere
    ofFill();
    ofSetColor(0, 0, 0, 90);
    ofDrawRectangle(box.x + 3.0f, box.y + 4.0f, box.width, box.height);

    // fond mat : degrade vertical, plus clair en haut
    ofMesh face;
    face.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);
    const ofColor top(62, 62, 68);
    const ofColor bottom(36, 36, 40);
    face.addVertex(glm::vec3(box.x, box.y, 0.0f));
    face.addColor(top);
    face.addVertex(glm::vec3(box.getRight(), box.y, 0.0f));
    face.addColor(top);
    face.addVertex(glm::vec3(box.x, box.getBottom(), 0.0f));
    face.addColor(bottom);
    face.addVertex(glm::vec3(box.getRight(), box.getBottom(), 0.0f));
    face.addColor(bottom);
    face.draw();

    // biseau : arete claire en haut et a gauche, sombre en bas et a droite
    ofSetLineWidth(1.0f);
    ofSetColor(255, 255, 255, 45);
    ofDrawLine(box.x, box.y, box.getRight(), box.y);
    ofDrawLine(box.x, box.y, box.x, box.getBottom());
    ofSetColor(0, 0, 0, 140);
    ofDrawLine(box.x, box.getBottom(), box.getRight(), box.getBottom());
    ofDrawLine(box.getRight(), box.y, box.getRight(), box.getBottom());

    ofPopStyle();
  }

  void drawInsetBox(const ofRectangle& box, const ofColor& fill)
  {
    ofPushStyle();
    ofFill();
    ofSetColor(fill);
    ofDrawRectangle(box);

    // biseau inverse : la zone parait creusee
    ofSetLineWidth(1.0f);
    ofSetColor(0, 0, 0, 160);
    ofDrawLine(box.x, box.y, box.getRight(), box.y);
    ofDrawLine(box.x, box.y, box.x, box.getBottom());
    ofSetColor(255, 255, 255, 35);
    ofDrawLine(box.x, box.getBottom(), box.getRight(), box.getBottom());
    ofDrawLine(box.getRight(), box.y, box.getRight(), box.getBottom());
    ofPopStyle();
  }

  void drawFlatItem(const ofRectangle& shape, bool active, bool hovered, FlatMarker marker, int accent_alpha)
  {
    const ofRectangle item(shape.x + 1.0f, shape.y + 1.0f, shape.width - 2.0f, shape.height - 2.0f);

    if (active) {
      drawInsetBox(item, ofColor(0, 0, 0, 90));
    } else if (hovered) {
      ofPushStyle();
      ofFill();
      ofSetColor(255, 255, 255, 18);
      ofDrawRectangle(item);
      ofPopStyle();
    }

    ofPushStyle();
    ofFill();
    const ofRectangle bar(item.x, item.y + 3.0f, 3.0f, item.height - 6.0f);
    if (active && marker != FlatMarker::Arrow) {
      ofSetColor(accent, accent_alpha);
      ofDrawRectangle(bar);
    } else if (marker == FlatMarker::Bar) {
      ofSetColor(255, 255, 255, 40);
      ofDrawRectangle(bar);
    }

    if (marker == FlatMarker::Arrow) {
      // fleche > a droite : "cliquer fait une action"
      const float x = item.getRight() - 12.0f;
      const float y = item.getCenter().y;
      ofSetColor(active || hovered ? 230 : 130);
      ofDrawTriangle(x, y - 4.0f, x, y + 4.0f, x + 4.0f, y);
    }
    ofPopStyle();
  }
}
