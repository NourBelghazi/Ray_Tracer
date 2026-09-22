// IFT3100A26_Triptyque/renderer.h
// Classe responsable du rendu de l'application.

#pragma once

#include "ofMain.h"
#include "image.h"
#include "interface.h"

class Renderer
{
public:

  std::vector<Image> pochettes;
  ofShader shader;

  int image_width;
  int image_height;

  int offset_vertical;
  int offset_horizontal;

  bool filter;

  Image copied_image;
  bool draw_copied_image = false;
  std::vector<Image> pasted_images;

  Interface gui;

  void setup();
  void draw();
  void handleCroping();
  void startSelection(int x, int y);
  void endSelection();
  void image_export(const string name, const string extension) const;
  void copyImage(int x, int y);
  void pasteImage();
  void scaleCopiedImage(float scale);
  void ajustImageSaturation(float amount);

  private:
  int crop_x = 0;
  int crop_y = 0;
  bool pending_copy = false;
  bool is_selecting = false;

  void drawPochettes();
  void onSaturationChanged(float& value);
  void onCropModeChanged(bool& enabled);
};
