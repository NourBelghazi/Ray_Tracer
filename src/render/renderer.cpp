// IFT3100A26_Triptyque/renderer.cpp
// Classe responsable du rendu de l'application.

#include "render/renderer.h"

void Renderer::setup()
{
  ofSetFrameRate(60);

  // couleur de l'arrière-plan
  ofSetBackgroundColor(31);

  // mode d'échantillonnage des coordonnées de texture
  ofDisableArbTex();

  // chargement du code source des shaders
  shader.load(
    "image_tint_330_vs.glsl",
    "image_tint_330_fs.glsl");
}

void Renderer::draw(Scene& scene)
{
  //shader.begin();

  draw3D(scene);
  draw2D(scene);

  //shader.end();
}

void Renderer::draw3D(Scene& scene)
{
  scene.camera.begin();
  ofEnableDepthTest();

  if (show_origin)
    drawOrigin();

  drawElements(scene, false);
  drawSelections(scene, false);

  ofDisableDepthTest();
  scene.camera.end();
}

void Renderer::draw2D(const Scene& scene)
{
  drawElements(scene, true);
  drawSelections(scene, true);
}

void Renderer::drawElements(const Scene& scene, bool screen_space)
{
  scene.forEachVisible([screen_space](SceneObject& object, int) {
    if (object.screen_space == screen_space)
      object.draw();
  });
}

void Renderer::drawSelections(const Scene& scene, bool screen_space)
{
  scene.forEachVisible([screen_space](SceneObject& object, int) {
    if (object.screen_space == screen_space && object.selected)
      object.drawSelection();
  });
}

void Renderer::drawOrigin() {
  ofPushMatrix();
  ofPushStyle();
  ofSetColor(255,255,255);
  ofScale(1, 1, 1);
  locator.setPosition(0.0f, 0.0f, 0.0f);
  locator.draw();
  ofPopStyle();
  ofPopMatrix();
}

void Renderer::imageExport(const string name, const string extension) const {
  Image image;

  string time_stamp = ofGetTimestampString("-%y%m%d-%H%M%S-%i");
  string file_name = name + time_stamp + "." + extension;

  image.grabScreen(0, 0, ofGetWindowWidth(), ofGetWindowHeight());
  image.save(file_name);

  ofLog() << "<export image: " << file_name << ">";
}
