// IFT3100A26_Triptyque/renderer.h
// Classe responsable du rendu de l'application.

#pragma once

#include "ofMain.h"

class Renderer
{
public:

  std::vector<ofImage> pochettes;
  ofShader shader;

  int image_width;
  int image_height;

  int offset_vertical;
  int offset_horizontal;

  bool filter;

  void setup();
  void draw();
  void image_export(const string name, const string extension) const;
};
