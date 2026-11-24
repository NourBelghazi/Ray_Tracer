#pragma once

#include "ofMain.h"
#include "tools/tool.h"
#include "scene/scene.h"
#include "ui/interface.h"
#include "app/history.h"

class CurveTool : public Tool
{
public:

  void setup(Scene * scene, Interface * gui, History * history);

  std::string getName() const override;
  std::string getUsageHint() const override;
  CursorType getCursor(int x, int y) const override;
  void deactivate() override;
  void mousePressed(int x, int y, int button) override;
  void keyReleased(int key) override;
  void drawOverlay() override;

private:

  static constexpr int min_points = 5;

  Scene * scene = nullptr;
  Interface * gui = nullptr;
  History * history = nullptr;

  std::vector<glm::vec3> points;

  bool pointAt(int x, int y, glm::vec3 & point) const;
  void finish();
};
