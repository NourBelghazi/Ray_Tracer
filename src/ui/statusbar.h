#pragma once

#include "ofMain.h"

struct StatusReport
{
  std::string tool_name;
  std::string tool_hint;
  size_t element_count = 0;
  size_t selection_count = 0;
  std::string camera_info;
  std::vector<std::string> states;   // modes actifs, affiches en pastilles
  bool recording = false;
  float record_elapsed = 0.0f;
  float record_duration = 0.0f;
  int record_frames = 0;
};

// barre d'etat en bas de la fenetre, sur 2 lignes :
//   1 : outil, elements, selection, souris        |  camera, images par seconde
//   2 : indication de l'outil (ou message court)  |  pastilles des modes actifs
class StatusBar
{
public:

  void draw(const StatusReport& report) const;
  ofRectangle getShape() const;

  // message court apres une action : quelques secondes a la place de l'indication, sans fenetre
  void showMessage(const std::string& text, bool warning);

private:

  std::string message;
  bool message_warning = false;
  float message_time = -100.0f;
  static constexpr float message_duration = 4.0f;   // s
  static constexpr float message_fade = 1.0f;       // s, fondu a la fin

  float drawBadges(const StatusReport& report, float right, float top) const;
  float drawBadge(const std::string& text, float right, float top, const ofColor& color) const;
};
