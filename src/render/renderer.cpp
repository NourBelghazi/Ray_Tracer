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

  // effets de scene : profondeur de champ (5.5) et filtres
  effects_shader.load(
    "scene_effects_330_vs.glsl",
    "scene_effects_330_fs.glsl");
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
  effects_active = post.dof_enabled || post.filter_mode != 0;

  if (effects_active) {
    // 1. la scene 3D est dessinee dans une image invisible (couleur + profondeur)
    allocateSceneFbo();
    scene_fbo.begin();
    ofClear(ofGetBackgroundColor());
    draw3D(scene, nullptr, false);
    scene_fbo.end();

    // 2. le shader l'affiche a l'ecran avec le flou et le filtre
    drawEffects(scene);

    // 3. contours de selection dessines nets, apres le flou
    scene.camera.begin();
    ofEnableDepthTest();
    drawSelections(scene, false);
    ofDisableDepthTest();
    scene.camera.end();
  } else {
    draw3D(scene);
  }

  // images 2D par-dessus : elles sont dans l'espace ecran, sans profondeur
  draw2D(scene);
}

void Renderer::allocateSceneFbo()
{
  const int width = ofGetWidth();
  const int height = ofGetHeight();
  if (scene_fbo.isAllocated() && scene_fbo.getWidth() == width && scene_fbo.getHeight() == height)
    return;

  ofFboSettings settings;
  settings.width = width;
  settings.height = height;
  settings.internalformat = GL_RGBA;
  settings.textureTarget = GL_TEXTURE_2D;
  settings.useDepth = true;
  settings.depthStencilAsTexture = true;   // la profondeur est lisible par le shader
  settings.numSamples = 0;
  scene_fbo.allocate(settings);
}

void Renderer::drawEffects(const Scene& scene)
{
  const ofCamera& camera = scene.camera;

  // le shader ecrit aussi la profondeur (gl_FragDepth) : on l'autorise sans la tester
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_ALWAYS);

  effects_shader.begin();
  effects_shader.setUniformTexture("depth_texture", scene_fbo.getDepthTexture(), 1);
  effects_shader.setUniform2f("texel_size", 1.0f / scene_fbo.getWidth(), 1.0f / scene_fbo.getHeight());
  effects_shader.setUniform1f("near_clip", camera.getNearClip());
  effects_shader.setUniform1f("far_clip", camera.getFarClip());
  effects_shader.setUniform1i("is_ortho", camera.getOrtho() ? 1 : 0);
  effects_shader.setUniform1i("dof_enabled", post.dof_enabled ? 1 : 0);
  effects_shader.setUniform1f("focus_distance", post.focus_distance);
  effects_shader.setUniform1f("focus_range", std::max(post.focus_range, 0.001f));
  effects_shader.setUniform1f("max_blur", post.max_blur);
  effects_shader.setUniform1i("show_focus", post.show_focus ? 1 : 0);
  effects_shader.setUniform1i("filter_mode", post.filter_mode);
  scene_fbo.draw(0, 0);
  effects_shader.end();

  glDepthFunc(GL_LESS);
  glDisable(GL_DEPTH_TEST);
}

float Renderer::toDistance(float depth, const ofCamera& camera)
{
  // meme calcul que dans le shader :
  // z = 2d - 1   distance = 2nf / (f + n - z (f - n))
  const float n = camera.getNearClip();
  const float f = camera.getFarClip();
  if (camera.getOrtho())
    return n + depth * (f - n);
  const float z = depth * 2.0f - 1.0f;
  return 2.0f * n * f / (f + n - z * (f - n));
}

bool Renderer::readDistanceAt(int x, int y, const ofCamera& camera, float& distance)
{
  // lecture de la profondeur du pixel clique dans l'image de la scene
  if (!effects_active || !scene_fbo.isAllocated())
    return false;

  if (x < 0 || y < 0 || x >= scene_fbo.getWidth() || y >= scene_fbo.getHeight())
    return false;

  // un seul pixel lu directement dans l'image invisible (meme orientation que l'ecran)
  float d = 1.0f;
  GLint previous = 0;
  glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previous);
  glBindFramebuffer(GL_READ_FRAMEBUFFER, scene_fbo.getId());
  glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &d);
  glBindFramebuffer(GL_READ_FRAMEBUFFER, previous);
  if (d >= 0.9999f)
    return false;   // fond : aucun objet sous la souris

  distance = toDistance(d, camera);
  return true;
}

// dessine seulement les elements acceptes par le filtre (sans origine ni contours de selection)
// utilise par l'histogramme pour analyser la selection telle qu'elle est rendue
void Renderer::drawOnly(Scene& scene, const Filter& filter)
{
  draw3D(scene, filter);
  drawElements(scene, true, filter);
}

void Renderer::draw3D(Scene & scene, const Filter& filter, bool with_selections) {
	scene.camera.begin();
	ofEnableDepthTest();

	if (show_origin && !filter)
		drawOrigin();

	// grille au sol (Sasha) : pas dans les rendus filtres (ex. histogramme de la selection)
	if (show_grid && !filter)
		drawGrid();

	// la lumiere suit la camera (en haut a droite) : la face visible reste eclairee
	const ofCamera& camera = scene.camera;
	light.setGlobalPosition(camera.getGlobalPosition()
		+ camera.getSideDir() * 100.0f + camera.getUpDir() * 100.0f);

	ofEnableLighting();
	light.enable();
	drawElements(scene, false, filter);
	light.disable();
	ofDisableLighting();

	if (!filter && with_selections)
		drawSelections(scene, false);

	ofDisableDepthTest();
	scene.camera.end();
}

void Renderer::draw2D(const Scene& scene)
{
  drawElements(scene, true);
  drawSelections(scene, true);
}

void Renderer::drawElements(const Scene& scene, bool screen_space, const Filter& filter)
{
  scene.forEachVisible([screen_space, &filter](SceneObject& object, int) {
    if (object.screen_space == screen_space && (!filter || filter(object)))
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
