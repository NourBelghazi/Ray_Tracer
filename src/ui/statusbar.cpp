#include "ui/statusbar.h"
#include "ui/style.h"

void StatusBar::draw(const StatusReport& report) const
{
  const ofRectangle shape = getShape();
  const float text_left = shape.getLeft() + style::padding;
  const float text_top = shape.getTop() + style::padding;

  ofPushStyle();
  ofFill();
  ofSetColor(style::panel_background);
  ofDrawRectangle(shape);
  ofPopStyle();

  style::drawTextLines({ summarize(report) }, text_left, text_top, style::text);
  style::drawTextLines({ report.tool_hint }, text_left, text_top + style::line_height, style::hint_text);
}

ofRectangle StatusBar::getShape() const
{
  const float height = style::getTextLinesHeight(2) + 2.0f * style::padding;
  return ofRectangle(0.0f, ofGetHeight() - height, ofGetWidth(), height);
}

std::string StatusBar::summarize(const StatusReport& report) const
{
  return "outil : " + report.tool_name
    + "    elements : " + ofToString(report.element_count)
    + "    selection : " + ofToString(report.selection_count)
    + "    souris : " + ofToString(ofGetMouseX()) + ", " + ofToString(ofGetMouseY())
    + "    " + ofToString(ofGetFrameRate(), 0) + " fps";
}
