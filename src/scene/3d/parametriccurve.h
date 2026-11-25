#pragma once

#include "scene/3d/element3d.h"

class ParametricCurve : public Element3D
{
public:

  friend class RayTracer;

  std::vector<glm::vec3> points;
  int type = 0;
  int resolution = 60;
  float thickness = 1.2f;
  bool show_points = true;

  ofCamera * camera = nullptr;

  void setup();
  void randomize();
  std::vector<glm::vec3> sample() const;
  static std::string getCurveName(int type);

  std::string getTypeName() const override;
  void customDraw(const ofBaseRenderer * renderer) const override;
  void drawForPicking() const override;
  void drawSelection() const override;
  bool isInside(const ofRectangle & area) const override;
  std::unique_ptr<SceneObject> clone() const override;

private:

  glm::vec3 bezier(float t) const;
  static glm::vec3 catmullRom(const glm::vec3 & p0, const glm::vec3 & p1,
    const glm::vec3 & p2, const glm::vec3 & p3, float t);
  static ofMesh buildTube(const std::vector<glm::vec3> & path, float radius);
};
