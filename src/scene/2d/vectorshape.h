// Primitive vectorielle 2D (critere 2.3), element de la scene au meme titre qu'une image.
// Types : point, ligne, carre, rectangle, triangle, cercle, ellipse.
// La forme est dessinee dans le rectangle local (0, 0) - (largeur, hauteur) :
// remplissage puis contour pour les formes fermees, contour seul pour la ligne,
// disque de la couleur du contour pour le point.
// drawShape sert aussi a l'apercu et a l'icone de l'outil Formes 2D.
// Point : diametre = max(6, 3 x epaisseur) ; il suit l'epaisseur et garde son centre.

#pragma once

#include "ofMain.h"
#include "scene/2d/element2d.h"

enum class VectorType
{
  Point,
  Line,
  Square,
  Rectangle,
  Triangle,
  Circle,
  Ellipse,
  Count
};

class VectorShape : public Element2D
{
public:

  VectorType type = VectorType::Rectangle;
  glm::vec2 size = glm::vec2(0.0f);
  bool line_rising = false;
  ofColor stroke_color = ofColor::black;
  float stroke_width = 2.0f;

  static std::string typeName(VectorType type);
  static float pointDiameter(float stroke_width);
  void setStrokeWidth(float width);
  static void drawShape(VectorType type, float w, float h, bool line_rising,
    const ofColor& fill, const ofColor& stroke, float stroke_width);

  std::string getTypeName() const override;
  float getWidth() const override;
  float getHeight() const override;
  std::unique_ptr<SceneObject> clone() const override;
  void drawForPicking() const override;
  void customDraw(const ofBaseRenderer* renderer) const override;
};
