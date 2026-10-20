// IFT3100A26_Triptyque/renderer.h
// Classe responsable du rendu de l'application.

#pragma once

#include "ofMain.h"
#include "scene/scene.h"
#include "scene/2d/image.h"

class Renderer
{
public:

  ofShader shader;

  bool filter;
  bool show_origin = false;

  void setup();
  void draw(Scene& scene);
  void imageExport(const string name, const string extension) const;

private:

  ofNode locator;
	ofLight light;

  void draw3D(Scene& scene);
  void draw2D(const Scene& scene);
  void drawOrigin();
  void drawGrid();
  void drawElements(const Scene& scene, bool screen_space);
  void drawSelections(const Scene& scene, bool screen_space);
};
