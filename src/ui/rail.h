#pragma once

#include "ofMain.h"

// barre verticale a gauche : une entree par section, juste la hauteur qu'il faut ;
// l'Aide est un bouton a part, place au-dessus du repere XYZ
class Rail
{
public:

  void setup(const std::vector<std::string>& section_names, const std::string& help_name);
  void place(const glm::vec2& top_left, float help_bottom);
  void draw(int open_item, bool pinned) const;

  int itemAt(int x, int y) const;   // -1 : aucune entree sous la souris
  int getHelpItem() const;
  ofRectangle getShape() const;       // les sections
  ofRectangle getHelpShape() const;   // le bouton Aide
  ofRectangle getItemShape(int item) const;

private:

  std::vector<std::string> names;   // les sections, puis l'Aide en dernier
  glm::vec2 top_left;
  float help_bottom = 0.0f;
  float width = 0.0f;
  const float item_height = 26.0f;

  void drawItem(int item, int open_item, bool pinned, int hovered) const;
};
