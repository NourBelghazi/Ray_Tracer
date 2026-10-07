// IFT3100A26_Triptyque/renderer.h
// Classe responsable du rendu de l'application.

#pragma once

#include "ofMain.h"
#include "scene/scene.h"
#include "scene/2d/image.h"

// énumération des différents types de primitives vectorielles
enum class VectorPrimitiveType { none, pixel, point, line, rectangle, ellipse};

// structure de primitive vectorielle générique
struct VectorPrimitive {
	VectorPrimitiveType type;
	float position1[2];
	float position2[2];
	float stroke_width;
	unsigned char stroke_color[4];
	unsigned char fill_color[4];
};

class Renderer
{
public:

  ofImage image;

  ofShader shader;
  ofShader shader_passthrough;
  ofShader shader_invert;

  bool filter;

  void setup();
  void draw(Scene& scene);
  void imageExport(const string name, const string extension) const;

  VectorPrimitiveType draw_mode;

  VectorPrimitive* shapes;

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

  void setup();
  void draw();

  void reset();

  void add_vector_shape(VectorPrimitiveType type);

  void draw_pixel(float x, float y) const;
  void draw_point(float x, float y, float radius) const;
  void draw_line(float x1, float y1, float x2, float y2) const;
  void draw_rectangle(float x1, float y1, float x2, float y2) const;
  void draw_ellipse(float x1, float y1, float x2, float y2) const;

  void random_color_stroke();
  void random_color_fill();

  void draw_zone(float x1, float y1, float x2, float y2) const;
  void draw_cursor(float x, float y) const;

  ~Renderer();

private:

  ofNode locator;

  void draw3D(Scene& scene);
  void draw2D(const Scene& scene);
  void drawOrigin();
};
