#pragma once

#include "scene/3d/element3d.h"

class TexturedPlane : public Element3D
{
public:

  friend class RayTracer;

  float tile = 3.0f;
  glm::vec2 scroll = { 0.04f, 0.0f };
  int wrap = 0;
  int filter = 1;
  int texture_index = 0;
  float spin = 0.0f;
  float noise_detail = 0.6f;
  ofColor noise_color = ofColor(120, 170, 235);
  float brick_scale = 0.5f;
  ofColor brick_color = ofColor(170, 85, 60);

  ofCamera * camera = nullptr;

  void setup(const std::string & texture_file);
  void rebuildProcedural() const;

  std::string getTypeName() const override;
  void customDraw(const ofBaseRenderer * renderer) const override;
  void drawForPicking() const override;
  void drawSelection() const override;
  bool isInside(const ofRectangle & area) const override;
  std::unique_ptr<SceneObject> clone() const override;

private:

  mutable std::vector<ofImage> textures;
  mutable ofPlanePrimitive plane;
  std::vector<glm::vec2> base_uv;
  float width = 60.0f;
  float height = 60.0f;

  int wrapMode() const;
  int filterMode() const;
  void applyTexCoords() const;
  void buildNoise() const;
  void buildBricks() const;
};
