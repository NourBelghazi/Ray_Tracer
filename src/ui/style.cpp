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
}
