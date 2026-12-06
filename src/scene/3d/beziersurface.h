#pragma once

#include "scene/3d/element3d.h"

class BezierSurface : public Element3D
{
public:

  std::vector<glm::vec3> points;
  int resolution = 20;

  ofCamera * camera = nullptr;

  void setup();
  glm::vec3 evaluate(float u, float v) const;
  glm::vec3 normalAt(float u, float v) const;
  ofMesh buildMesh() const;
  int controlPointAt(float x, float y) const;
  glm::vec3 getPointWorld(int index) const;
  void setPointWorld(int index, const glm::vec3 & world);

  std::string getTypeName() const override;
  void customDraw(const ofBaseRenderer * renderer) const override;
  void drawForPicking() const override;
  void drawSelection() const override;
  bool isInside(const ofRectangle & area) const override;
  std::unique_ptr<SceneObject> clone() const override;

private:

  mutable ofMaterial material;

  static float bernstein(int i, float t);
  static float bernsteinDerivative(int i, float t);
  void drawControlNet() const;
};
