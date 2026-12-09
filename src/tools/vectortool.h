// Outil Formes 2D (critere 2.3), sur le modele de l'outil Formes 3D :
//   glisser au clic gauche : dessiner la forme courante dans le rectangle glisse
//   clic sans glisser       : forme suivante (point, ligne, carre, rectangle, triangle, cercle, ellipse)
// La forme courante est dessinee en petit sous le curseur.
// Couleurs de contour et de remplissage, et epaisseur : section Dessin 2D.

#pragma once

#include "ofMain.h"
#include "tools/tool.h"
#include "scene/scene.h"
#include "scene/2d/vectorshape.h"
#include "ui/interface.h"
#include "app/history.h"

class VectorTool : public Tool
{
public:

  VectorType type = VectorType::Rectangle;

  void setup(Scene* scene, Interface* gui, History* history);

  std::string getName() const override;
  std::string getUsageHint() const override;
  CursorType getCursor(int x, int y) const override;
  void deactivate() override;
  void mousePressed(int x, int y, int button) override;
  void mouseDragged(int x, int y, int button) override;
  void mouseReleased(int x, int y, int button) override;
  void drawOverlay() override;
  void nextType();

private:

  static constexpr float min_size = 3.0f;
  static constexpr float icon_size = 14.0f;

  Scene* scene = nullptr;
  Interface* gui = nullptr;
  History* history = nullptr;

  bool dragging = false;
  glm::vec2 start = glm::vec2(0.0f);
  glm::vec2 current = glm::vec2(0.0f);

  void footprint(glm::vec2& corner, glm::vec2& extent, bool& rising) const;
  float pointSize() const;
  void createShape();
  void drawIcon(float x, float y) const;
};
