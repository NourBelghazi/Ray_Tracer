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

enum class VectorPrimitiveType { none,
	pixel,
	point,
	line,
	rectangle,
	ellipse };

struct VectorPrimitive {
	VectorPrimitiveType type;
	float position1[2];
	float position2[2];
	float stroke_width;
	unsigned char stroke_color[4];
	unsigned char fill_color[4];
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

  void setup();
  void draw(Scene& scene);
  void drawOnly(Scene& scene, const Filter& filter);
  void imageExport(const string name, const string extension) const;
  bool readDistanceAt(int x, int y, const ofCamera& camera, float& distance);

  VectorPrimitiveType draw_mode;

  VectorPrimitive * shapes;

  int index;

  int buffer_count;
  int buffer_stride;
  int buffer_size;
  int buffer_head;

  int mouse_press_x;
  int mouse_press_y;

  int mouse_current_x;
  int mouse_current_y;

  float stroke_width_default;
  float radius;

  unsigned char stroke_color_r;
  unsigned char stroke_color_g;
  unsigned char stroke_color_b;
  unsigned char stroke_color_a;

  unsigned char fill_color_r;
  unsigned char fill_color_g;
  unsigned char fill_color_b;
  unsigned char fill_color_a;

  bool is_mouse_button_pressed;
  bool show_draw_cursor = false;

  void reset();

  void add_vector_shape(VectorPrimitiveType type);

  void draw_pixel(float x, float y) const;
  void draw_point(float x, float y, float radius) const;
  void draw_line(float x1, float y1, float x2, float y2) const;
  void draw_rectangle(float x1, float y1, float x2, float y2) const;
  void draw_ellipse(float x1, float y1, float x2, float y2) const;

  void draw_zone(float x1, float y1, float x2, float y2) const;
  void draw_cursor(float x, float y) const;

  void drawBoundingBoxes(const Scene & scene);

  void drawRepere(const Repere & r, float longueur = 100) const;

  ~Renderer();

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
  void draw2DBehind(const Scene& scene);
  void drawGridLayer(Scene& scene);
  void drawOrigin();
  void drawGrid(const ofCamera& camera);
  void drawFloor(const ofCamera& camera);
  void drawBackground(const ofCamera& camera);
  // zone du sol sous le regard, partagee par la grille et le sol : centre, espacement, rayon
  void groundArea(const ofCamera& camera, glm::vec3& center, float& spacing, float& extent) const;
  void drawElements(const Scene& scene, bool screen_space, const Filter& filter = nullptr);
  void drawSelections(const Scene& scene, bool screen_space);
};
