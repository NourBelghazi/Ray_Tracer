// Triangulation (critere 8.1) : un nuage de points aleatoires est relie par une
// triangulation de Delaunay calculee avec l'algorithme de Bowyer-Watson.
// Chaque point recoit une hauteur tiree d'un bruit de Perlin : le maillage
// triangulaire obtenu forme un petit terrain.

#pragma once

#include "scene/3d/element3d.h"
#include <array>

class Triangulation : public Element3D
{
public:

  int point_count = 60;
  float radius = 70.0f;
  float height = 30.0f;

  std::vector<glm::vec3> points;                 // x et z : position du point, y : hauteur
  std::vector<std::array<int, 3>> triangles;     // indices dans points

  ofCamera * camera = nullptr;

  void setup();
  void generate();   // nouveau nuage de points, puis triangulation
  void setPoints(const std::vector<glm::vec3> & new_points);

  // triangulation de Delaunay des points (dans le plan x-z) par Bowyer-Watson
  static std::vector<std::array<int, 3>> delaunay(const std::vector<glm::vec3> & points);

  std::string getTypeName() const override;
  void customDraw(const ofBaseRenderer * renderer) const override;
  void drawForPicking() const override;
  void drawSelection() const override;
  bool isInside(const ofRectangle & area) const override;
  std::unique_ptr<SceneObject> clone() const override;

private:

  mutable ofMaterial material;
  ofMesh mesh;    // facettes : 3 sommets par triangle, normale de la face
  ofMesh edges;   // aretes de la triangulation

  void buildMeshes();
};
