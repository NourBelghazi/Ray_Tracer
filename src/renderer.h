// IFT3100A26_Triptyque/renderer.h
// Classe responsable du rendu de l'application.

#pragma once

#include "ofMain.h"
#include "image.h"
#include "interface.h"

class Renderer
{
public:

  ofShader shader;

  int image_width;
  int image_height;

  int offset_vertical;
  int offset_horizontal;

  bool filter;

  std::vector<std::unique_ptr<Element2D>> elements;
  std::vector<Element2D*> selected_elements;

  Image copied_image;
  bool draw_copied_image = false;

  Interface gui;

  void setup();
  void draw();
  void handleCroping();
  void startSelection(int x, int y);
  void endSelection();
  void clearSelection();
  void image_export(const string name, const string extension) const;
  void copyImage(int x, int y);
  void pasteImage();
  void scaleCopiedImage(float scale);
  void ajustImageSaturation(float amount);
  void deleteSelectedElements();
  void importImage();

  private:
  int selection_x = 0;
  int selection_y = 0;
  bool pending_copy = false;
  bool is_selecting = false;
  int min_crop_size = 10;

  bool isCropSizeValid(int x, int y) const;
  void drawElements();
  void onSaturationChanged(float& value);
  void onCropModeChanged(bool& enabled);
  void onImportClicked();
};
