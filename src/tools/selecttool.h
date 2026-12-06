#pragma once

#include "ofMain.h"
#include "tools/tool.h"
#include "scene/scene.h"
#include "app/history.h"
#include "app/undoredoactions.h"

class BezierSurface;

class SelectTool : public Tool
{
public:

  void setup(Scene* scene, History* history);
  std::string getName() const override;
  std::string getUsageHint() const override;
  CursorType getCursor(int x, int y) const override;
  void mousePressed(int x, int y, int button) override;
  void mouseReleased(int x, int y, int button) override;
  void mouseDragged(int x, int y, int button) override;
  void drawOverlay() override;

private:

  Scene* scene = nullptr;
  History* history = nullptr;

  int selection_x = 0;
  int selection_y = 0;
  bool is_selecting = false;
  bool pending_pick = false;
  int pick_x = 0;
  int pick_y = 0;
  bool pick_ctrl = false;

  BezierSurface* dragged_surface = nullptr;
  int dragged_point = -1;
  glm::vec3 drag_anchor;
  TransformState drag_before;

  BezierSurface* surfacePointAt(int x, int y, int & index) const;
};
