// IFT3100A26_Triptyque/renderer.h
// Classe responsable du rendu de l'application.

#pragma once

#include "ofMain.h"
#include "scene/scene.h"
#include "scene/2d/image.h"
#include <functional>

// reglages des effets de scene (critere 5.5 et filtres), remplis par Application
struct PostSettings
{
  bool dof_enabled = false;
  float focus_distance = 120.0f;
  float focus_range = 40.0f;
  float max_blur = 8.0f;
  bool show_focus = false;
  int filter_mode = 0;   // 0 aucun, 1 noir et blanc, 2 sepia, 3 inversion
};

class Renderer
{
public:

  using Filter = std::function<bool(const SceneObject&)>;

  ofShader shader;

  bool filter;
  bool show_origin = false;
  bool show_grid = true;
  PostSettings post;

  void setup();
  void draw(Scene& scene);
  void drawOnly(Scene& scene, const Filter& filter);
  void imageExport(const string name, const string extension) const;
  bool readDistanceAt(int x, int y, const ofCamera& camera, float& distance);

private:

  ofNode locator;
	ofLight light;

  ofFbo scene_fbo;
  ofShader effects_shader;
  bool effects_active = false;

  void draw3D(Scene& scene, const Filter& filter = nullptr, bool with_selections = true);
  void allocateSceneFbo();
  void drawEffects(const Scene& scene);
  static float toDistance(float depth, const ofCamera& camera);
  void draw2D(const Scene& scene);
  void drawOrigin();
  void drawGrid();
  void drawElements(const Scene& scene, bool screen_space, const Filter& filter = nullptr);
  void drawSelections(const Scene& scene, bool screen_space);
};
