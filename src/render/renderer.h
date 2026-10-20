// IFT3100A26_Triptyque/renderer.h
// Classe responsable du rendu de l'application.

#pragma once

#include "ofMain.h"
#include "scene/scene.h"
#include "scene/2d/image.h"
#include <functional>

class Renderer
{
public:

  using Filter = std::function<bool(const SceneObject&)>;

  ofShader shader;

  bool filter;
  bool show_origin = false;

  void setup();
  void draw(Scene& scene);
  void drawOnly(Scene& scene, const Filter& filter);
  void imageExport(const string name, const string extension) const;

private:

  ofNode locator;
	ofLight light;

  void draw3D(Scene& scene, const Filter& filter = nullptr);
  void draw2D(const Scene& scene);
  void drawOrigin();
  void drawElements(const Scene& scene, bool screen_space, const Filter& filter = nullptr);
  void drawSelections(const Scene& scene, bool screen_space);
};
