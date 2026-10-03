#pragma once

#include "ofMain.h"
#include "tools/tool.h"
#include "scene/scene.h"

class SelectTool : public Tool
{
public:

  void setup(Scene* scene);
  void mousePressed(int x, int y, int button) override;
  void mouseDragged(int x, int y, int button) override;
  void mouseReleased(int x, int y, int button) override;
  void drawOverlay() override;

private:

  enum class TransformMode { 
    Translate,
		Rotate,
		Scale };

  Scene* scene = nullptr;

  int selection_x = 0;
  int selection_y = 0;
  bool is_selecting = false;

  bool is_transforming = false;
  int last_mouse_x = 0;
  int last_mouse_y = 0;
  TransformMode transform_mode = TransformMode::Translate;

  float rotate_speed = 1.0f;
  float scale_speed = 0.01f;
  float min_scale = 0.05f;

  SceneObject * hitTest(int x, int y) const;
  void applyTransform(float dx, float dy);
};
