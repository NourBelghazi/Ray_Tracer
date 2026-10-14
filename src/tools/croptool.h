#pragma once

#include "ofMain.h"
#include "tools/tool.h"
#include "scene/scene.h"
#include "scene/2d/image.h"
#include "ui/interface.h"
#include "app/history.h"

class CropTool : public Tool
{
public:

  Image copied_image;
  bool draw_copied_image = false;

  void setup(Scene * scene, Interface * gui, History * history);
  std::string getName() const override;
  std::string getUsageHint() const override;
  CursorType getCursor(int x, int y) const override;
  void activate() override;
  void deactivate() override;
  void mousePressed(int x, int y, int button) override;
  void mouseReleased(int x, int y, int button) override;
  void mouseScrolled(int x, int y, float scroll_x, float scroll_y) override;
  void keyReleased(int key) override;
  void drawOverlay() override;

private:

  Scene* scene = nullptr;
  Interface* gui = nullptr;
  History * history = nullptr;

  int selection_x = 0;
  int selection_y = 0;
  bool is_selecting = false;
  bool pending_copy = false;
  bool pending_dress = false;
  int min_crop_size = 10;

  bool isCropSizeValid(int x, int y) const;
  void copyImage(int x, int y);
  void pasteImage();
  void scaleCopiedImage(float amount);
  void ajustImageSaturation(float amount);
  void onSaturationChanged(float& value);
};
