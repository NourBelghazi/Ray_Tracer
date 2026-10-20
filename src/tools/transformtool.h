#pragma once

#include "ofMain.h"
#include "tools/tool.h"
#include "scene/scene.h"
#include "ui/interface.h"
#include "app/undoredoactions.h"
#include "app/history.h"

class TransformTool : public Tool
{
public:

  void setup(Scene* scene, Interface* gui, History* history);
	std::string getName() const override;
  std::string getUsageHint() const override;
	CursorType getCursor(int x, int y) const override;
  void activate() override;
  void mousePressed(int x, int y, int button) override;
  void mouseDragged(int x, int y, int button) override;
  void mouseReleased(int x, int y, int button) override;
  void keyReleased(int key) override;
  void drawOverlay() override;
  void update();
  void syncScaleSlider();

private:

  enum class TransformMode {
    Translate,
    TranslateAxis,
    Rotate,
    Scale };

  History* history = nullptr;
  Scene* scene = nullptr;
  Interface* gui = nullptr;

  std::vector<SceneObject *> transforming_elements;
  std::vector<TransformState> transform_before;

  bool is_transforming = false;
  float last_scale_value = 1.0f;
  int last_mouse_x = 0;
  int last_mouse_y = 0;
  TransformMode transform_mode = TransformMode::Translate;
  glm::vec3 rotate_axis = glm::vec3(0, 0, 1);

  float rotate_speed = 1.0f;
  float scale_speed = 0.01f;
  float min_scale = 0.05f;

  bool updating_scale_slider = false;

  int active_axis = -1;
  float gizmo_length = 20.0f;
  float gizmo_length_2d = 80.0f;
  float gizmo_pick_radius = 8.0f;

  // selection directe (clic sur un objet) : picking differe au prochain dessin
  bool pending_pick = false;
  bool released_before_pick = false;
  bool release_is_click = false;
  bool picked_nothing = false;
  bool press_ctrl = false;
  int press_x = 0;
  int press_y = 0;

  void resolvePick();
  void startTransform();
  void applyTransform(float dx, float dy);

  glm::vec3 axisVector(int axis) const;
  ofColor axisColor(int axis) const;
  bool getAxisOnScreen(const SceneObject & element, int axis, glm::vec2 & start, glm::vec2 & end) const;
  int hitTestGizmo(int x, int y) const;
  void translateAlongAxis(SceneObject & element, float dx, float dy);
  void onScaleChanged(float & value);
  void beginHistory();
  void commitHistory();

};
