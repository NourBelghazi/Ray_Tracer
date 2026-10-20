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
  // lumiere ponctuelle pour la 3D : en haut, a droite, devant la scene
  light.setup();
  light.setPointLight();
  light.setDiffuseColor(ofColor(255));
  light.setSpecularColor(ofColor(255));
  light.setPosition(150, 200, 250);

  // lumiere ambiante faible : les faces a l'ombre restent visibles
  ofSetGlobalAmbientColor(ofColor(70));
}

void Renderer::draw(Scene& scene)
{
  //shader.begin();

  draw3D(scene);
  draw2D(scene);

  //shader.end();
}

void Renderer::draw3D(Scene & scene) {
	scene.camera.begin();
	ofEnableDepthTest();

	if (show_origin)
		drawOrigin();

	drawGrid();

	ofEnableLighting();
	light.enable();
	drawElements(scene, false);
	light.disable();
	ofDisableLighting();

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

void Renderer::drawGrid() {
  const int line_count = 20;
  const float spacing = 10.0f;
  const float extent = line_count * spacing;

  ofPushStyle();
  ofSetLineWidth(1);

  for (int i = -line_count; i <= line_count; i++) {
    const float offset = i * spacing;

    if (i == 0)
      ofSetColor(200, 60, 60);
    else
      ofSetColor(90);
    ofDrawLine(-extent, 0, offset, extent, 0, offset);

    if (i == 0)
      ofSetColor(60, 90, 200);
    else
      ofSetColor(90);
    ofDrawLine(offset, 0, -extent, offset, 0, extent);
  }

  ofPopStyle();
}

void Renderer::imageExport(const string name, const string extension) const {
  Image image;

  string time_stamp = ofGetTimestampString("-%y%m%d-%H%M%S-%i");
  string file_name = name + time_stamp + "." + extension;

  image.grabScreen(0, 0, ofGetWindowWidth(), ofGetWindowHeight());
  image.save(file_name);

  ofLog() << "<export image: " << file_name << ">";
}
