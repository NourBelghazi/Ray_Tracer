// IFT3100A26_Triptyque/renderer.h
// Classe responsable du rendu de l'application.

#pragma once

#include "ofMain.h"
#include "pasted_image.h"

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

  int crop_x;
  int crop_y;
  ofImage copied_image;
  ofImage original_copied_image;
  bool pending_copy = false;
  bool draw_copied_image = false;
  float copied_image_scale = 1.0f;
  float copied_image_saturation = 1.0f;
  std::vector<PastedImage> pasted_images;

  void setup();
  void draw();
  void handleCroping();
  void image_export(const string name, const string extension) const;
  void copyImage(int x, int y);
  void pasteImage();
  void scaleCopiedImage(float scale);
  void ajustImageSaturation(float amount);

  private:
  void drawPochettes();
};
