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

struct Repere {
	glm::vec3 origine = glm::vec3(0, 0, 0);
	glm::vec3 x = glm::vec3(1, 0, 0);
	glm::vec3 y = glm::vec3(0, 1, 0);
	glm::vec3 z = glm::vec3(0, 0, 1);

	// construit Z à partir de X et Y pour garantir la main droite
	void orienter(const glm::vec3 & axe_x, const glm::vec3 & axe_y) {
		x = glm::normalize(axe_x);
		z = glm::normalize(glm::cross(x, axe_y)); // X × Y = Z
		y = glm::cross(z, x); // Y = Z × X (garantit la perpendicularité)
	}

	// convertit un point local en coordonnées du monde
	glm::vec3 versMonde(const glm::vec3 & p) const {
		return origine + p.x * x + p.y * y + p.z * z;
	}
};

class Renderer
{
public:

  using Filter = std::function<bool(const SceneObject&)>;

  ofShader shader;

  bool filter;
  bool show_bounding_box = false;
  bool show_origin = false;
  bool show_grid = true;
  bool show_floor = false;
  bool background_gradient = false;
  ofColor sky_color;
  static constexpr int grid_half_count = 40;   // lignes de chaque cote du centre
  ofColor floor_color = ofColor(70, 74, 86, 120);
  PostSettings post;
  bool light_ambient_on = true;
  bool light_directional_on = true;
  bool light_point_on = true;
  bool light_spot_on = true;

  // lumieres multiples (7.4) : 4 lumieres colorees qui tournent autour de la scene
  static constexpr int multi_light_count = 4;
  bool multi_lights_on = false;
  bool multi_lights_orbit = true;
  float multi_lights_radius = 110.0f;
  float multi_lights_height = 70.0f;
  float multi_lights_attenuation = 0.004f;   // terme lineaire : 1 / (1 + k d)
  std::array<ofColor, multi_light_count> multi_light_colors = { {
    ofColor(255, 60, 60), ofColor(60, 255, 90), ofColor(70, 110, 255), ofColor(255, 220, 50) } };
  void updateMultiLights(float dt);

  // rendu en differe (10.2) : G-buffer (couleur, position, normale) puis eclairage par pixel
  static constexpr int deferred_max_lights = 64;
  bool deferred_on = false;
  int deferred_light_count = 32;
  bool deferred_show_buffers = false;
  float deferred_light_radius = 90.0f;
  int shading_model = 3;
  int environment_index = 0;
  float environment_exposure = 1.0f;

  void setup();
  void draw(Scene& scene);
  void drawOnly(Scene& scene, const Filter& filter);
  void imageExport(const string name, const string extension) const;
  bool readDistanceAt(int x, int y, const ofCamera& camera, float& distance);
  std::string getEnvironmentName() const;

  void drawBoundingBoxes(const Scene & scene);

  void drawRepere(const Repere & r, float longueur = 100) const;

private:

  ofNode locator;
	ofLight light;
  ofLight ambient_light;
  ofLight directional_light;
  ofLight spot_light;
  std::array<ofLight, multi_light_count> multi_lights;
  float multi_lights_angle = 0.0f;
  void drawMultiLightMarkers() const;

  ofFbo gbuffer;
  std::shared_ptr<ofShader> gbuffer_shader;
  ofShader deferred_light_shader;
  void allocateGBuffer();
  void drawDeferred(Scene & scene);
  void deferredLight(int index, float time, glm::vec3 & position, ofFloatColor & color) const;

  std::vector<ofFloatImage> environments;
  std::vector<std::string> environment_names;
  ofShader environment_shader;

  ofFbo scene_fbo;
  ofShader effects_shader;
  bool effects_active = false;

  void draw3D(Scene& scene, const Filter& filter = nullptr, bool with_selections = true);
  void allocateSceneFbo();
  void drawEffects(const Scene& scene);
  static float toDistance(float depth, const ofCamera& camera);
  void draw2D(const Scene& scene);
  void draw2DBehind(const Scene& scene);
  void drawGridLayer(Scene& scene);
  void drawOrigin();
  void drawGrid(const ofCamera& camera);
  void drawFloor(const ofCamera& camera);
  void drawBackground(const ofCamera& camera);
  void loadEnvironments();
  bool hasEnvironment() const;
  void drawEnvironment(const ofCamera& camera);
  // zone du sol sous le regard, partagee par la grille et le sol : centre, espacement, rayon
  void groundArea(const ofCamera& camera, glm::vec3& center, float& spacing, float& extent) const;
  void drawElements(const Scene& scene, bool screen_space, const Filter& filter = nullptr);
  void drawSelections(const Scene& scene, bool screen_space);
};
