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

  if (report.recording)
    drawRecording(report);
}

void StatusBar::drawRecording(const StatusReport& report) const
{
  const ofRectangle shape = getShape();
  const std::string text = "REC  " + ofToString(report.record_elapsed, 1) + " s / "
    + ofToString(report.record_duration, 1) + " s   (" + ofToString(report.record_frames) + " images)";
  const float text_width = text.size() * 8.0f;
  const float text_left = shape.getRight() - text_width - style::padding;
  const float text_top = shape.getTop() + style::padding;

  // point rouge qui clignote pendant l'enregistrement
  if ((ofGetElapsedTimeMillis() / 500) % 2 == 0) {
    ofPushStyle();
    ofFill();
    ofSetColor(230, 40, 40);
    ofDrawCircle(text_left - 10.0f, text_top + style::glyph_ascent / 2.0f + 1.0f, 5.0f);
    ofPopStyle();
  }

  style::drawTextLines({ text }, text_left, text_top, ofColor(230, 40, 40));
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
    + "    " + report.camera_info
    + "    souris : " + ofToString(ofGetMouseX()) + ", " + ofToString(ofGetMouseY())
    + "    " + ofToString(ofGetFrameRate(), 0) + " fps";
}
