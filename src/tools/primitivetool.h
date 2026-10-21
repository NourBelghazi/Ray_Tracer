// Outil de dessin 3D (critere 4.2) : on dessine une primitive sur le sol
// en glissant la souris, comme un rectangle de selection.
//   glisser au clic gauche : dessiner la forme sur le sol (grille, y = 0)
//   clic sans glisser       : forme suivante (cube, pyramide, sphere, cylindre)

#pragma once

#include "ofMain.h"
#include "tools/tool.h"
#include "scene/scene.h"
#include "scene/3d/primitive.h"
#include "ui/interface.h"
#include "app/history.h"

class PrimitiveTool : public Tool
{
public:

  void setup(Scene* scene, Interface* gui, History* history);

  std::string getName() const override;
  std::string getUsageHint() const override;
  CursorType getCursor(int x, int y) const override;
  void mousePressed(int x, int y, int button) override;
  void mouseDragged(int x, int y, int button) override;
  void mouseReleased(int x, int y, int button) override;
  void drawOverlay() override;
  void nextShape();

private:

  static constexpr float min_size = 2.0f;
  static constexpr float icon_size = 12.0f;

  Scene* scene = nullptr;
  Interface* gui = nullptr;
  History* history = nullptr;

  PrimitiveShape shape = PrimitiveShape::Cube;
  bool dragging = false;
  bool has_start = false;
  int press_x = 0;
  int press_y = 0;
  glm::vec3 start_point = glm::vec3(0.0f);
  glm::vec3 current_point = glm::vec3(0.0f);

  bool groundPointAt(int x, int y, glm::vec3& point) const;
  void footprint(glm::vec3& center, float& size) const;
  void createPrimitive();
  void drawPreview() const;
  void drawShapeIcon(float x, float y) const;
};
