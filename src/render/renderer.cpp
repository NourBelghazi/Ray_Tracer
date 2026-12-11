// IFT3100A26_Triptyque/renderer.cpp
// Classe responsable du rendu de l'application.

#include "render/renderer.h"
#include "scene/3d/model.h"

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

  // rendu en differe (10.2) : meme nuanceur de sommets que l'eclairage, autre nuanceur de fragments
  gbuffer_shader = std::make_shared<ofShader>();
  gbuffer_shader->load("lighting_330_vs.glsl", "deferred_gbuffer_330_fs.glsl");
  gbuffer_shader->begin();
  gbuffer_shader->setUniform1i("unlit", 0);
  gbuffer_shader->end();
  deferred_light_shader.load("deferred_light_330_vs.glsl", "deferred_light_330_fs.glsl");

  Model::lighting_shader = std::make_shared<ofShader>();
  Model::lighting_shader->load(
    "lighting_330_vs.glsl",
    "lighting_330_fs.glsl");

  environment_shader.load(
    "environment_330_vs.glsl",
    "environment_330_fs.glsl");
  loadEnvironments();

  // lumiere ponctuelle pour la 3D : en haut, a droite, devant la scene
  light.setup();
  light.setPointLight();
  light.setDiffuseColor(ofColor(190));
  light.setSpecularColor(ofColor(200));
  light.setPosition(150, 200, 250);

  ambient_light.setup();
  ambient_light.setPointLight();
  ambient_light.setAmbientColor(ofColor(60));
  ambient_light.setDiffuseColor(ofColor(0));
  ambient_light.setSpecularColor(ofColor(0));

  directional_light.setup();
  directional_light.setDirectional();
  directional_light.setDiffuseColor(ofColor(255, 160, 80));
  directional_light.setSpecularColor(ofColor(140, 100, 60));
  directional_light.setOrientation(glm::vec3(-50.0f, 35.0f, 0.0f));

  spot_light.setup();
  spot_light.setSpotlight(12.0f, 4.0f);
  spot_light.setDiffuseColor(ofColor(130, 180, 255));
  spot_light.setSpecularColor(ofColor(150, 190, 255));
  spot_light.setPosition(0, 160, 40);
  spot_light.lookAt(glm::vec3(0, 0, 0));

  // lumieres multiples (7.4) : ponctuelles (0 et 2) et projecteurs (1 et 3) en alternance
  for (int i = 0; i < multi_light_count; i++) {
    multi_lights[i].setup();
    if (i % 2 == 0)
      multi_lights[i].setPointLight();
    else
      multi_lights[i].setSpotlight(28.0f, 6.0f);
  }
  updateMultiLights(0.0f);

  ofSetGlobalAmbientColor(ofColor(15));
}

void Renderer::updateMultiLights(float dt)
{
  // dynamiques : position sur un cercle qui tourne, projecteurs orientes vers le centre,
  // couleur et attenuation reprises des reglages a chaque image
  if (multi_lights_orbit)
    multi_lights_angle += 35.0f * dt;
  for (int i = 0; i < multi_light_count; i++) {
    ofLight & l = multi_lights[i];
    const float angle = ofDegToRad(multi_lights_angle + 90.0f * i);
    l.setPosition(multi_lights_radius * std::cos(angle), multi_lights_height, multi_lights_radius * std::sin(angle));
    if (l.getIsSpotlight())
      l.lookAt(glm::vec3(0.0f, 0.0f, 0.0f));
    l.setDiffuseColor(multi_light_colors[i]);
    l.setSpecularColor(multi_light_colors[i]);
    l.setAmbientColor(ofColor(0));
    l.setAttenuation(1.0f, multi_lights_attenuation, 0.0f);
  }
}

void Renderer::drawMultiLightMarkers() const
{
  // une petite sphere de la couleur de chaque lumiere ; un trait montre ou visent les projecteurs
  ofPushStyle();
  for (int i = 0; i < multi_light_count; i++) {
    const glm::vec3 position = multi_lights[i].getGlobalPosition();
    ofSetColor(multi_light_colors[i]);
    ofDrawSphere(position, 3.5f);
    if (multi_lights[i].getIsSpotlight()) {
      ofSetColor(multi_light_colors[i], 150);
      ofDrawLine(position, position + multi_lights[i].getLookAtDir() * 40.0f);
    }
  }
  ofPopStyle();
}

void Renderer::draw(Scene& scene)
{
  if (ofGetWidth() <= 0 || ofGetHeight() <= 0)
    return;

  effects_active = post.dof_enabled || post.filter_mode != 0;

  if (deferred_on) {
    // rendu en differe (10.2) : le fond et la grille restent dessines normalement
    effects_active = false;
    drawBackground(scene.camera);
    drawGridLayer(scene);
    draw2DBehind(scene);
    drawDeferred(scene);
  } else if (effects_active) {
    // 1. la scene 3D est dessinee dans une image invisible (couleur + profondeur)
    allocateSceneFbo();
    scene_fbo.begin();
    ofClear(ofGetBackgroundColor());
    drawBackground(scene.camera);
    drawGridLayer(scene);
    draw2DBehind(scene);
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
    drawBackground(scene.camera);
    drawGridLayer(scene);
    draw2DBehind(scene);
    draw3D(scene);
  }

  // elements 2D devant la 3D (par defaut) et contours de selection 2D
  draw2D(scene);

}

void Renderer::allocateGBuffer()
{
  const int width = ofGetWidth();
  const int height = ofGetHeight();
  if (gbuffer.isAllocated() && gbuffer.getWidth() == width && gbuffer.getHeight() == height)
    return;

  // 3 images de la taille de l'ecran : couleur (8 bits), position et normale (flottants 16 bits)
  ofFboSettings settings;
  settings.width = width;
  settings.height = height;
  settings.textureTarget = GL_TEXTURE_2D;
  settings.colorFormats = { GL_RGBA, GL_RGBA16F, GL_RGBA16F };
  settings.useDepth = true;
  settings.numSamples = 0;
  settings.minFilter = GL_NEAREST;
  settings.maxFilter = GL_NEAREST;
  gbuffer.allocate(settings);
}

void Renderer::deferredLight(int index, float time, glm::vec3 & position, ofFloatColor & color) const
{
  // petites lumieres colorees reparties en spirale, qui tournent et montent et descendent
  const float spread = std::fmod(index * 0.618034f, 1.0f);
  const float angle = time * (0.35f + 0.25f * spread) + index * 2.39996f;
  const float radius = 25.0f + 120.0f * spread;
  const float height = 12.0f + 90.0f * (0.5f + 0.5f * std::sin(time * 0.9f + index * 1.7f));
  position = glm::vec3(radius * std::cos(angle), height, radius * std::sin(angle));
  color = ofFloatColor::fromHsb(std::fmod(index * 0.137f, 1.0f), 0.75f, 1.0f);
}

void Renderer::drawDeferred(Scene & scene)
{
  allocateGBuffer();
  const ofCamera & camera = scene.camera;
  const float time = ofGetElapsedTimef();
  const int count = ofClamp(deferred_light_count, 0, deferred_max_lights);

  // passe 1 : geometrie. Les objets dessinent avec le nuanceur du G-buffer a la place
  // de celui de l'eclairage, et ecrivent couleur, position et normale dans les 3 images.
  gbuffer.begin();
  gbuffer.activateAllDrawBuffers();
  ofClear(0, 0, 0, 0);
  // pas de melange : le canal alpha des images sert a stocker des donnees (brillance, reflectance)
  ofDisableAlphaBlending();
  scene.camera.begin();
  ofEnableDepthTest();
  ofEnableLighting();
  const std::shared_ptr<ofShader> lighting = Model::lighting_shader;
  Model::lighting_shader = gbuffer_shader;
  drawElements(scene, false);
  Model::lighting_shader = lighting;
  ofDisableLighting();

  // marqueurs des lumieres : petites spheres non eclairees de leur couleur
  gbuffer_shader->begin();
  gbuffer_shader->setUniform1i("unlit", 1);
  gbuffer_shader->setUniform1f("usingColors", 0.0f);
  gbuffer_shader->setUniform1f("usingTexture", 0.0f);
  gbuffer_shader->setUniform4f("mat_emissive", 0.0f, 0.0f, 0.0f, 0.0f);
  std::vector<glm::vec3> positions(count);
  std::vector<glm::vec3> colors(count);
  const glm::mat4 view = camera.getModelViewMatrix();
  for (int i = 0; i < count; i++) {
    glm::vec3 world;
    ofFloatColor color;
    deferredLight(i, time, world, color);
    gbuffer_shader->setUniform4f("mat_diffuse", color.r, color.g, color.b, 1.0f);
    ofDrawSphere(world, 1.8f);
    positions[i] = glm::vec3(view * glm::vec4(world, 1.0f));
    colors[i] = glm::vec3(color.r, color.g, color.b) * 0.8f;
  }
  gbuffer_shader->setUniform1i("unlit", 0);
  gbuffer_shader->end();

  ofDisableDepthTest();
  scene.camera.end();
  gbuffer.end();
  ofEnableAlphaBlending();

  // passe 2 : eclairage, une seule fois par pixel de l'ecran
  deferred_light_shader.begin();
  deferred_light_shader.setUniformTexture("g_albedo", gbuffer.getTexture(0), 0);
  deferred_light_shader.setUniformTexture("g_position", gbuffer.getTexture(1), 1);
  deferred_light_shader.setUniformTexture("g_normal", gbuffer.getTexture(2), 2);
  deferred_light_shader.setUniform2f("resolution", gbuffer.getWidth(), gbuffer.getHeight());
  deferred_light_shader.setUniform1i("light_count", count);
  if (count > 0) {
    deferred_light_shader.setUniform3fv("light_positions", &positions[0].x, count);
    deferred_light_shader.setUniform3fv("light_colors", &colors[0].x, count);
  }
  deferred_light_shader.setUniform1f("light_radius", deferred_light_radius);
  deferred_light_shader.setUniform3f("key_direction", glm::normalize(glm::vec3(0.3f, 0.5f, 1.0f)));
  deferred_light_shader.setUniform1i("show_buffers", deferred_show_buffers ? 1 : 0);
  ofEnableAlphaBlending();
  ofSetColor(255);
  ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());
  deferred_light_shader.end();

  // contours de selection par-dessus
  scene.camera.begin();
  drawSelections(scene, false);
  scene.camera.end();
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

	if (show_origin && !filter) {
		drawOrigin();
		Repere r;
		drawRepere(r, 150);
	}

	// la lumiere suit la camera (en haut a droite) : la face visible reste eclairee
	const ofCamera& camera = scene.camera;
	light.setGlobalPosition(camera.getGlobalPosition()
		+ camera.getSideDir() * 100.0f + camera.getUpDir() * 100.0f);

	Model::lighting_shader->begin();
	Model::lighting_shader->setUniform1i("shading_model", shading_model);
	Model::lighting_shader->setUniform1i("environment_on", hasEnvironment() ? 1 : 0);
	Model::lighting_shader->setUniform1i("environment_map", 5);
	Model::lighting_shader->setUniform1f("environment_exposure", environment_exposure);
	Model::lighting_shader->setUniformMatrix3f("view_to_world", glm::mat3_cast(camera.getGlobalOrientation()));
	Model::lighting_shader->end();

	if (hasEnvironment()) {
		const ofTextureData & environment_data = environments[environment_index - 1].getTexture().getTextureData();
		glActiveTexture(GL_TEXTURE5);
		glBindTexture(environment_data.textureTarget, environment_data.textureID);
		glActiveTexture(GL_TEXTURE0);
	}

	ofEnableLighting();
	if (light_ambient_on)
		ambient_light.enable();
	if (light_directional_on)
		directional_light.enable();
	if (light_point_on)
		light.enable();
	if (light_spot_on)
		spot_light.enable();
	if (multi_lights_on)
		for (ofLight & l : multi_lights)
			l.enable();
	drawElements(scene, false, filter);
	if (hasEnvironment()) {
		glActiveTexture(GL_TEXTURE5);
		glBindTexture(environments[environment_index - 1].getTexture().getTextureData().textureTarget, 0);
		glActiveTexture(GL_TEXTURE0);
	}
	ambient_light.disable();
	directional_light.disable();
	light.disable();
	spot_light.disable();
	for (ofLight & l : multi_lights)
		l.disable();
	ofDisableLighting();
	if (multi_lights_on && !filter)
		drawMultiLightMarkers();

	if (!filter && with_selections)
		drawSelections(scene, false);

  if (show_bounding_box)
		drawBoundingBoxes(scene);

	ofDisableDepthTest();
	scene.camera.end();
}

void Renderer::draw2D(const Scene& scene)
{
  drawElements(scene, true, [](const SceneObject& object) { return !object.isBehind3D(); });
  drawSelections(scene, true);
}

void Renderer::drawGridLayer(Scene& scene)
{
  // grille au sol (Sasha) dessinee en premier et sans profondeur :
  // elle reste toujours au fond, derriere les images et les modeles
  if (!show_grid && !show_floor)
    return;

  scene.camera.begin();
  ofDisableDepthTest();
  if (show_floor)
    drawFloor(scene.camera);
  if (show_grid)
    drawGrid(scene.camera);
  scene.camera.end();
}

void Renderer::draw2DBehind(const Scene& scene)
{
  // dessines avant la 3D, sans ecrire de profondeur : les modeles passent devant
  drawElements(scene, true, [](const SceneObject& object) { return object.isBehind3D(); });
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

void Renderer::groundArea(const ofCamera& camera, glm::vec3& center, float& spacing, float& extent) const {
  const glm::vec3 eye = camera.getGlobalPosition();

  // espacement : puissance de 10 selon la hauteur de la camera (1, 10, 100...)
  const float height = std::max(std::abs(eye.y), 1.0f);
  spacing = std::max(1.0f, std::pow(10.0f, std::floor(std::log10(height / 2.0f))));
  extent = grid_half_count * spacing;

  // centre : point du sol vise par la camera (sol y = 0 : t = -eye.y / look.y),
  // limite a mi-distance de la grille, puis aligne sur l'espacement
  center = glm::vec3(eye.x, 0.0f, eye.z);
  const glm::vec3 look = camera.getLookAtDir();
  if (std::abs(look.y) > 1e-3f) {
    const float t = -eye.y / look.y;
    if (t > 0.0f)
      center = eye + t * look;
  }
  glm::vec2 offset(center.x - eye.x, center.z - eye.z);
  if (glm::length(offset) > extent * 0.5f)
    offset = glm::normalize(offset) * extent * 0.5f;
  center.x = std::round((eye.x + offset.x) / spacing) * spacing;
  center.z = std::round((eye.z + offset.y) / spacing) * spacing;
}

void Renderer::drawBackground(const ofCamera& camera) {
  // fond en degrade, comme un ciel : couleur du ciel en haut de l'ecran, couleur de fond
  // a la ligne d'horizon, puis couleur de fond en dessous (le sol au loin).
  // Il est dessine dans l'image de la scene : les filtres s'y appliquent aussi.
  if (hasEnvironment()) {
    drawEnvironment(camera);
    return;
  }

  if (!background_gradient)
    return;

  const float width = ofGetWidth();
  const float height = ofGetHeight();
  const ofColor horizon_color = ofGetBackgroundColor();

  // ligne d'horizon : un point tres loin devant, a la hauteur de l'oeil, projete a l'ecran
  const glm::vec3 eye = camera.getGlobalPosition();
  const glm::vec3 look = camera.getLookAtDir();
  glm::vec3 forward(look.x, 0.0f, look.z);
  float horizon = look.y < 0.0f ? -1.0f : height * 10.0f;   // regard vertical : tout sol ou tout ciel
  if (camera.getOrtho()) {
    // orthogonale : pas de point de fuite, donc pas d'horizon ; degrade sur toute la hauteur
    horizon = height;
  } else if (glm::length(forward) > 1e-3f) {
    forward = glm::normalize(forward);
    horizon = camera.worldToScreen(eye + forward * camera.getFarClip() * 0.5f).y;
  }

  // couleur a la hauteur y : melange ciel -> horizon, t = y / y_horizon (borne a [0, 1])
  auto colorAt = [&](float y) {
    if (horizon <= 0.0f)
      return horizon_color;
    return sky_color.getLerped(horizon_color, ofClamp(y / horizon, 0.0f, 1.0f));
  };

  // 2 bandes : haut -> horizon (degrade), horizon -> bas (couleur de fond)
  const float middle = ofClamp(horizon, 0.0f, height);
  ofMesh mesh;
  mesh.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);
  for (float y : { 0.0f, middle, height }) {
    mesh.addVertex(glm::vec3(0.0f, y, 0.0f));
    mesh.addColor(colorAt(y));
    mesh.addVertex(glm::vec3(width, y, 0.0f));
    mesh.addColor(colorAt(y));
  }

  ofPushStyle();
  ofDisableDepthTest();
  mesh.draw();
  ofPopStyle();
}

void Renderer::loadEnvironments() {
  ofDirectory directory("hdri");
  if (!directory.exists())
    return;
  directory.allowExt("hdr");
  directory.listDir();
  directory.sort();

  environments.resize(directory.size());
  for (size_t i = 0; i < directory.size(); i++) {
    environment_names.push_back(directory.getName(i));
    if (!environments[i].load(directory.getPath(i)))
      continue;
    ofTexture& texture = environments[i].getTexture();
    texture.generateMipmap();
    texture.setTextureMinMagFilter(GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR);
    texture.setTextureWrap(GL_REPEAT, GL_CLAMP_TO_EDGE);
  }
}

bool Renderer::hasEnvironment() const {
  if (environment_index < 1 || environment_index > static_cast<int>(environments.size()))
    return false;
  return environments[environment_index - 1].isAllocated();
}

std::string Renderer::getEnvironmentName() const {
  if (environment_index < 1)
    return "Aucun";
  if (!hasEnvironment())
    return "Introuvable (data/hdri)";
  return environment_names[environment_index - 1];
}

void Renderer::drawEnvironment(const ofCamera& camera) {
  const float width = ofGetWidth();
  const float height = ofGetHeight();
  const float tan_half = std::tan(ofDegToRad(camera.getFov() * 0.5f));
  const float aspect = width / height;
  const glm::vec3 forward = camera.getLookAtDir();
  const glm::vec3 side = camera.getSideDir();
  const glm::vec3 up = camera.getUpDir();

  ofMesh mesh;
  mesh.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);
  for (int row = 0; row < 2; row++) {
    for (int column = 0; column < 2; column++) {
      const float sx = column * 2.0f - 1.0f;
      const float sy = 1.0f - row * 2.0f;
      mesh.addVertex(glm::vec3(column * width, row * height, 0.0f));
      mesh.addNormal(forward + side * (sx * tan_half * aspect) + up * (sy * tan_half));
    }
  }

  ofPushStyle();
  ofDisableDepthTest();
  environment_shader.begin();
  environment_shader.setUniformTexture("environment_map", environments[environment_index - 1].getTexture(), 5);
  environment_shader.setUniform1f("environment_exposure", environment_exposure);
  mesh.draw();
  environment_shader.end();
  ofPopStyle();
}

void Renderer::drawFloor(const ofCamera& camera) {
  // sol uni et transparent, sous le regard comme la grille : il parait infini.
  // dessine en premier et sans profondeur, il ne cache jamais la scene ;
  // vu d'en dessous, il est deux fois plus transparent pour qu'on sente qu'on est sous le sol
  const float below = camera.getGlobalPosition().y <= 0.0f ? 0.5f : 1.0f;

  glm::vec3 center;
  float spacing = 0.0f;
  float extent = 0.0f;
  groundArea(camera, center, spacing, extent);

  // disque en anneaux ; fondu vers les bords : alpha x (1 - (d / R)^2)
  const int rings = 12;
  const int sectors = 64;
  auto vertexAt = [&](int ring, int sector, ofMesh& mesh) {
    const float d = extent * ring / rings;
    const float angle = TWO_PI * sector / sectors;
    const float fade = 1.0f - (d / extent) * (d / extent);
    mesh.addVertex(center + glm::vec3(d * std::cos(angle), 0.0f, d * std::sin(angle)));
    mesh.addColor(ofColor(floor_color, floor_color.a * fade * below));
  };

  ofMesh mesh;
  mesh.setMode(OF_PRIMITIVE_TRIANGLES);
  for (int ring = 0; ring < rings; ring++) {
    for (int sector = 0; sector < sectors; sector++) {
      vertexAt(ring, sector, mesh);
      vertexAt(ring + 1, sector, mesh);
      vertexAt(ring + 1, sector + 1, mesh);
      vertexAt(ring, sector, mesh);
      vertexAt(ring + 1, sector + 1, mesh);
      vertexAt(ring, sector + 1, mesh);
    }
  }

  ofPushStyle();
  ofEnableAlphaBlending();
  mesh.draw();
  ofPopStyle();
}

void Renderer::drawGrid(const ofCamera& camera) {
  // grille au sol (Sasha), amelioree : espacement adapte au zoom, lignes principales
  // toutes les 5 lignes, grille centree sous le regard (semble infinie) et fondu avec la distance
  glm::vec3 center;
  float spacing = 0.0f;
  float extent = 0.0f;
  groundArea(camera, center, spacing, extent);
  const int half_count = grid_half_count;

  // couleur des lignes selon le fond : claires sur fond sombre, sombres sur fond clair
  const ofColor background = ofGetBackgroundColor();
  const float luminance = 0.299f * background.r + 0.587f * background.g + 0.114f * background.b;
  const ofColor ink = luminance < 128.0f ? ofColor(255) : ofColor(0);

  // chaque ligne est coupee en segments pour le fondu : alpha x (1 - (d / etendue)^2)
  ofMesh mesh;
  mesh.setMode(OF_PRIMITIVE_LINES);
  const int segments = 16;
  auto addLine = [&](const glm::vec3& a, const glm::vec3& b, const ofColor& color, float alpha) {
    for (int k = 0; k < segments; k++) {
      const glm::vec3 p = a + (b - a) * (static_cast<float>(k) / segments);
      const glm::vec3 q = a + (b - a) * (static_cast<float>(k + 1) / segments);
      for (const glm::vec3& v : { p, q }) {
        const float d = glm::length(glm::vec2(v.x - center.x, v.z - center.z)) / extent;
        const float fade = std::max(0.0f, 1.0f - d * d);
        mesh.addVertex(v);
        mesh.addColor(ofColor(color, alpha * fade));
      }
    }
  };

  for (int i = -half_count; i <= half_count; i++) {
    const float x = center.x + i * spacing;
    const float z = center.z + i * spacing;
    const int index_x = static_cast<int>(std::round(x / spacing));
    const int index_z = static_cast<int>(std::round(z / spacing));

    // ligne parallele a X (a hauteur z) : axe X en rouge si z = 0
    if (index_z == 0)
      addLine({ center.x - extent, 0.0f, z }, { center.x + extent, 0.0f, z }, ofColor(220, 70, 70), 230.0f);
    else
      addLine({ center.x - extent, 0.0f, z }, { center.x + extent, 0.0f, z }, ink, index_z % 5 == 0 ? 90.0f : 35.0f);

    // ligne parallele a Z (a la position x) : axe Z en bleu si x = 0
    if (index_x == 0)
      addLine({ x, 0.0f, center.z - extent }, { x, 0.0f, center.z + extent }, ofColor(70, 110, 230), 230.0f);
    else
      addLine({ x, 0.0f, center.z - extent }, { x, 0.0f, center.z + extent }, ink, index_x % 5 == 0 ? 90.0f : 35.0f);
  }

  ofPushStyle();
  ofEnableAlphaBlending();
  ofSetLineWidth(1.0f);
  mesh.draw();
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

void Renderer::drawBoundingBoxes(const Scene & scene) {
	scene.forEachVisible([](SceneObject & object, int) {
		if (object.screen_space)
			return;
		if (Model * model = dynamic_cast<Model *>(&object)) {
			model->drawBoundingBox();
		}
	});
}

void Renderer::drawRepere(const Repere & r, float longueur) const {
	ofPushStyle();
	ofSetLineWidth(3);

  ofSetColor(255, 0, 0); // X
	ofDrawLine(r.origine, r.origine + r.x * longueur);

	ofSetColor(0, 255, 0); // Y
	ofDrawLine(r.origine, r.origine + r.y * longueur);

	ofSetColor(0, 0, 255); // Z
	ofDrawLine(r.origine, r.origine + r.z * longueur);

	ofPopStyle();
}

