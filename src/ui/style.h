#pragma once

#include "ofMain.h"

class ofxBaseGui;

namespace style
{
  constexpr float margin = 10.0f;
  constexpr float panel_gap = 6.0f;
  constexpr float padding = 4.0f;
  constexpr float line_height = 14.0f;
  constexpr float glyph_ascent = 10.0f;
  constexpr float status_bar_height = 48.0f;   // barre d'etat en bas (2 lignes)
  constexpr float gizmo_box = 96.0f;   // cote du carre du repere XYZ (en bas a gauche)

  const ofColor panel_background(0, 0, 0, 220);
  const ofColor header_background(80);
  const ofColor text(230);
  const ofColor muted_text(120);
  const ofColor hint_text(150);
  const ofColor selection_highlight(0, 170, 255, 120);

  // entrees plates (barre de gauche, boutons, cases a cocher) : meme dessin partout
  constexpr float flat_text_inset = 12.0f;
  const ofColor flat_idle_text(200);
  const ofColor accent(0, 130, 200);
  enum class FlatMarker
  {
    Accent,   // barre bleue seulement quand l'entree est active (barre de gauche)
    Bar,      // case a cocher : barre bleue si active, grise sinon
    Arrow     // bouton : petite fleche a droite
  };

  // theme de l'interface : police lisible (Segoe UI si disponible) et couleurs d'ofxGui
  // a appeler une seule fois, avant de creer les panneaux
  void setupTheme();
  // ofxGui copie les couleurs a la construction d'un controle : on les remet pour les
  // controles construits avant setupTheme (membres de l'interface)
  void applyTheme(ofxBaseGui& control);
  bool hasFont();
  // texte affichable : tel quel avec la police, sans accents avec la police de secours
  std::string label(const std::string& text);
  float textWidth(const std::string& text);

  float getTextLinesHeight(size_t line_count);
  void drawTextLines(const std::vector<std::string>& lines, float left, float top, const ofColor& color);

  // panneau mat en relief : ombre portee, degrade vertical, biseau clair / sombre
  void drawMatteBox(const ofRectangle& box);
  // zone creusee dans un panneau : biseau inverse (sombre en haut, clair en bas)
  void drawInsetBox(const ofRectangle& box, const ofColor& fill);
  // fond d'une entree plate : creusee si active, eclaircie au survol, plus son marqueur
  void drawFlatItem(const ofRectangle& shape, bool active, bool hovered, FlatMarker marker, int accent_alpha = 255);
}
