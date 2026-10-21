#include "ui/statusbar.h"
#include "ui/style.h"

using style::label;

namespace
{
  std::string plural(size_t count, const std::string& singular, const std::string& plural_form)
  {
    return ofToString(count) + " " + (count > 1 ? plural_form : singular);
  }

  const float separator_gap = 18.0f;
}

void StatusBar::showMessage(const std::string& text, bool warning)
{
  message = label(text);
  message_warning = warning;
  message_time = ofGetElapsedTimef();
}

ofRectangle StatusBar::getShape() const
{
  return ofRectangle(0.0f, ofGetHeight() - style::status_bar_height, ofGetWidth(), style::status_bar_height);
}

void StatusBar::draw(const StatusReport& report) const
{
  const ofRectangle shape = getShape();
  style::drawMatteBox(shape);

  const float left = shape.getLeft() + 2.0f * style::padding;
  const float right = shape.getRight() - 2.0f * style::padding;
  const float line_1 = shape.getTop() + style::padding + (20.0f - style::line_height) / 2.0f;
  const float line_2 = line_1 + 20.0f;

  // ---- ligne 1, a gauche : outil, elements, selection, souris
  const std::vector<std::string> left_parts = {
    report.tool_name,
    plural(report.element_count, label("élément"), label("éléments")),
    plural(report.selection_count, label("sélectionné"), label("sélectionnés")),
    "Souris " + ofToString(ofGetMouseX()) + ", " + ofToString(ofGetMouseY()) };

  float x = left;
  for (size_t i = 0; i < left_parts.size(); i++) {
    const ofColor color = i == 0 ? ofColor(120, 190, 240) : style::text;
    style::drawTextLines({ left_parts[i] }, x, line_1, color);
    x += style::textWidth(left_parts[i]) + separator_gap;
  }

  // ---- ligne 1, a droite : camera, images par seconde
  const std::string fps = ofToString(ofGetFrameRate(), 0) + " i/s";
  const float fps_left = right - style::textWidth(fps);
  style::drawTextLines({ fps }, fps_left, line_1, style::hint_text);
  const float camera_left = fps_left - separator_gap - style::textWidth(report.camera_info);
  if (camera_left > x)
    style::drawTextLines({ report.camera_info }, camera_left, line_1, style::text);

  // ---- ligne 2, a droite : pastilles des modes actifs
  const float badges_left = drawBadges(report, right, line_2);

  // ---- ligne 2, a gauche : message recent, sinon l'indication de l'outil
  const float age = ofGetElapsedTimef() - message_time;
  if (!message.empty() && age < message_duration) {
    const float fade = ofClamp((message_duration - age) / message_fade, 0.0f, 1.0f);
    const ofColor color = message_warning ? ofColor(255, 180, 90) : ofColor(140, 220, 150);
    const std::string mark = message_warning ? "!  " : "";
    style::drawTextLines({ mark + message }, left, line_2, ofColor(color, 255.0f * fade));
  } else if (left + style::textWidth(report.tool_hint) < badges_left - separator_gap) {
    style::drawTextLines({ report.tool_hint }, left, line_2, style::hint_text);
  }
}

float StatusBar::drawBadges(const StatusReport& report, float right, float top) const
{
  float badge_right = right;

  // enregistrement : pastille rouge qui clignote, toujours tout a droite
  if (report.recording) {
    const bool on = (ofGetElapsedTimeMillis() / 500) % 2 == 0;
    const std::string text = "REC " + ofToString(report.record_elapsed, 1) + " / "
      + ofToString(report.record_duration, 1) + " s (" + ofToString(report.record_frames) + " images)";
    badge_right = drawBadge(text, badge_right, top, on ? ofColor(240, 70, 70) : ofColor(150, 60, 60));
  }

  for (auto it = report.states.rbegin(); it != report.states.rend(); ++it)
    badge_right = drawBadge(*it, badge_right, top, ofColor(120, 190, 240));

  return badge_right;
}

float StatusBar::drawBadge(const std::string& text, float right, float top, const ofColor& color) const
{
  // petite zone creusee avec le texte du mode ; renvoie le bord gauche pour la suivante
  const float width = style::textWidth(text) + 14.0f;
  const ofRectangle box(right - width, top - 3.0f, width, style::line_height + 5.0f);
  style::drawInsetBox(box, ofColor(0, 0, 0, 80));
  style::drawTextLines({ text }, box.x + 7.0f, top, color);
  return box.x - 6.0f;
}
