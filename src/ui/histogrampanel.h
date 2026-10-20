// Panneau d'affichage de l'histogramme (critere 1.5).
// Deux sources possibles : la selection (images, groupes, modeles 3D)
// ou le rendu de toute la scene.
// Modes d'affichage : luminosite, rouge, vert, bleu ou RGB superposes,
// en echelle lineaire ou logarithmique.

#pragma once

#include "ofMain.h"
#include "scene/scene.h"
#include "render/renderer.h"
#include "color/histogram.h"

class HistogramPanel
{
public:

  bool visible = true;

  void setup(Scene& scene, Renderer& renderer);
  void capture();
  void place(const glm::vec2& top_left);
  void draw() const;
  bool contains(int x, int y) const;
  void mousePressed(int x, int y, int button);
  void toggle();
  void setPointerOverScene(bool over_scene);
  ofRectangle getShape() const;

private:

  enum class Source
  {
    Selection,
    Scene
  };

  enum class Mode
  {
    Luminance,
    Red,
    Green,
    Blue,
    Rgb
  };

  static constexpr int mode_count = 5;
  static constexpr float header_height = 18.0f;
  static constexpr float button_height = 16.0f;
  static constexpr float button_width = 30.0f;
  static constexpr float scale_width = 36.0f;
  static constexpr float source_width = 84.0f;
  static constexpr float graph_width = 320.0f;
  static constexpr float graph_height = 140.0f;
  static constexpr float ramp_height = 8.0f;
  static constexpr float refresh_interval = 0.25f;
  static constexpr int text_line_count = 3;

  Scene* scene = nullptr;
  Renderer* renderer = nullptr;
  ofFbo selection_fbo;
  ofPixels captured_pixels;
  bool pointer_over_scene = false;
  Histogram histogram;
  glm::vec2 top_left;

  Source source = Source::Selection;
  Mode mode = Mode::Rgb;
  bool log_scale = true;
  bool has_data = false;
  std::string source_name;
  float last_refresh = -1.0f;

  bool isRefreshDue() const;
  void captureSelection();
  void captureScreen();
  static bool isInSelection(const SceneObject& object);
  void forceRefresh();

  ofRectangle getModeRect(int index) const;
  ofRectangle getScaleRect() const;
  ofRectangle getSourceRect() const;
  ofRectangle getGraphRect() const;
  ofRectangle getRampRect() const;
  float valueToX(float value) const;
  float countToHeight(int count, int max_count) const;
  HistogramChannel getStatsChannel() const;
  static std::string getModeLabel(int index);
  static ofColor getChannelColor(HistogramChannel channel);

  void drawButton(const ofRectangle& rect, const std::string& label, bool active) const;
  void drawButtons() const;
  void drawGrid() const;
  void drawCurves() const;
  void drawCurve(HistogramChannel channel, int max_count, const ofColor& color, bool additive) const;
  void drawRamp() const;
  void drawStats() const;
  void drawHover() const;
  bool getPixelUnderMouse(ofColor& color) const;
  void drawPixelMarkers() const;
  static int toLuminance(const ofColor& color);
};
