#pragma once

#include "ofMain.h"
#include "tools/tool.h"
#include "scene/scene.h"

class SelectTool : public Tool
{
public:

  void setup(Scene* scene);
  void mousePressed(int x, int y, int button) override;
  void mouseReleased(int x, int y, int button) override;
  void drawOverlay() override;

private:

  Scene* scene = nullptr;

  int selection_x = 0;
  int selection_y = 0;
  bool is_selecting = false;
};
