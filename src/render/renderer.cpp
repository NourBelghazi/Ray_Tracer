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

  // lumiere ponctuelle pour la 3D : en haut, a droite, devant la scene
  light.setup();
  light.setPointLight();
  light.setDiffuseColor(ofColor(255));
  light.setSpecularColor(ofColor(255));
  light.setPosition(150, 200, 250);

  // lumiere ambiante faible : les faces a l'ombre restent visibles
  ofSetGlobalAmbientColor(ofColor(70));

  // nombre maximal de primitives vectorielles dans le tableu
  buffer_count = 100;

  // position de la prochaine primitive
  buffer_head = 0;

  // calculer la taille de la structure générique commune à toutes les primitives vectorielles
  buffer_stride = sizeof(VectorPrimitive);

  // calculer le nombre d'octets à allouer en mémoire pour contenir le tableau de primitives vectorielles
  buffer_size = buffer_count * buffer_stride;

  // allocation d'un espace mémoire suffisamment grand pour contenir les données de l'ensemble des primitives vectorielles
  shapes = (VectorPrimitive *)std::malloc(buffer_size);

  // mode de dessin par défaut
  draw_mode = VectorPrimitiveType::rectangle;

  // largeur de la ligne de contour
  stroke_width_default = 2;

  mouse_press_x = mouse_press_y = mouse_current_x = mouse_current_y = 0;

  is_mouse_button_pressed = false;

  radius = 4.0f;

  reset();
}

void Renderer::draw(Scene& scene)
{
  effects_active = post.dof_enabled || post.filter_mode != 0;

  if (effects_active) {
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

  for (index = 0; index < buffer_count; ++index) {
	  switch (shapes[index].type) {
	  case VectorPrimitiveType::pixel:

		  ofFill();
		  ofSetLineWidth(0);
		  ofSetColor(
			  shapes[index].stroke_color[0],
			  shapes[index].stroke_color[1],
			  shapes[index].stroke_color[2]);
		  draw_pixel(
			  shapes[index].position2[0],
			  shapes[index].position2[1]);
		  break;

	  case VectorPrimitiveType::point:

		  ofFill();
		  ofSetLineWidth(0);
		  ofSetColor(
			  shapes[index].stroke_color[0],
			  shapes[index].stroke_color[1],
			  shapes[index].stroke_color[2]);
		  draw_point(
			  shapes[index].position2[0],
			  shapes[index].position2[1],
			  shapes[index].stroke_width);
		  break;

	  case VectorPrimitiveType::line:

		  ofNoFill();
		  ofSetLineWidth(shapes[index].stroke_width);
		  ofSetColor(
			  shapes[index].stroke_color[0],
			  shapes[index].stroke_color[1],
			  shapes[index].stroke_color[2]);
		  draw_line(
			  shapes[index].position1[0],
			  shapes[index].position1[1],
			  shapes[index].position2[0],
			  shapes[index].position2[1]);
		  break;

	  case VectorPrimitiveType::rectangle:

		  ofFill();
		  ofSetLineWidth(0);
		  ofSetColor(
			  shapes[index].fill_color[0],
			  shapes[index].fill_color[1],
			  shapes[index].fill_color[2]);
		  draw_rectangle(
			  shapes[index].position1[0],
			  shapes[index].position1[1],
			  shapes[index].position2[0],
			  shapes[index].position2[1]);
		  ofNoFill();
		  ofSetLineWidth(shapes[index].stroke_width);
		  ofSetColor(
			  shapes[index].stroke_color[0],
			  shapes[index].stroke_color[1],
			  shapes[index].stroke_color[2]);
		  draw_rectangle(
			  shapes[index].position1[0],
			  shapes[index].position1[1],
			  shapes[index].position2[0],
			  shapes[index].position2[1]);
		  break;

	  case VectorPrimitiveType::ellipse:

		  ofFill();
		  ofSetLineWidth(0);
		  ofSetCircleResolution(48);
		  ofSetColor(
			  shapes[index].fill_color[0],
			  shapes[index].fill_color[1],
			  shapes[index].fill_color[2]);
		  draw_ellipse(
			  shapes[index].position1[0],
			  shapes[index].position1[1],
			  shapes[index].position2[0],
			  shapes[index].position2[1]);
		  ofNoFill();
		  ofSetLineWidth(shapes[index].stroke_width);
		  ofSetColor(
			  shapes[index].stroke_color[0],
			  shapes[index].stroke_color[1],
			  shapes[index].stroke_color[2]);
		  draw_ellipse(
			  shapes[index].position1[0],
			  shapes[index].position1[1],
			  shapes[index].position2[0],
			  shapes[index].position2[1]);
		  break;

	  default:
		  break;
	  }
  }

  // afficher la zone de sélection
  if (is_mouse_button_pressed) {
	  draw_zone(
		  mouse_press_x,
		  mouse_press_y,
		  mouse_current_x,
		  mouse_current_y);
  }

  // curseur de dessin seulement en mode dessin vectoriel
  if (show_draw_cursor)
    draw_cursor(ofGetMouseX(), ofGetMouseY());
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

	ofEnableLighting();
	light.enable();
	drawElements(scene, false, filter);
	light.disable();
	ofDisableLighting();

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

void Renderer::reset() {
	for (index = 0; index < buffer_count; ++index)
		shapes[index].type = VectorPrimitiveType::none;

	buffer_head = 0;

	ofLog() << "<reset>";
}

void Renderer::add_vector_shape(VectorPrimitiveType type) {
	shapes[buffer_head].type = type;

	shapes[buffer_head].position1[0] = mouse_press_x;
	shapes[buffer_head].position1[1] = mouse_press_y;

	shapes[buffer_head].position2[0] = mouse_current_x;
	shapes[buffer_head].position2[1] = mouse_current_y;

	shapes[buffer_head].stroke_color[0] = stroke_color_r;
	shapes[buffer_head].stroke_color[1] = stroke_color_g;
	shapes[buffer_head].stroke_color[2] = stroke_color_b;
	shapes[buffer_head].stroke_color[3] = stroke_color_a;

	shapes[buffer_head].fill_color[0] = fill_color_r;
	shapes[buffer_head].fill_color[1] = fill_color_g;
	shapes[buffer_head].fill_color[2] = fill_color_b;
	shapes[buffer_head].fill_color[3] = fill_color_a;

	switch (shapes[buffer_head].type) {
	case VectorPrimitiveType::point:
		shapes[buffer_head].stroke_width = ofRandom(1, 64);
		break;

	case VectorPrimitiveType::line:
		shapes[buffer_head].stroke_width = ofRandom(1, 16);
		break;

	case VectorPrimitiveType::rectangle:
		shapes[buffer_head].stroke_width = stroke_width_default;
		break;

	case VectorPrimitiveType::ellipse:
		shapes[buffer_head].stroke_width = stroke_width_default;
		break;

	default:
		shapes[buffer_head].stroke_width = stroke_width_default;
		break;
	}

	ofLog() << "<new primitive at index: " << buffer_head << ">";

	buffer_head = ++buffer_head >= buffer_count ? 0 : buffer_head; // boucler sur le tableau si plein
}

void Renderer::draw_pixel(float x, float y) const {
	int pixel_x = floorf(x);
	int pixel_y = floorf(y);

	ofDrawRectangle(pixel_x, pixel_y, 1, 1);
}

void Renderer::draw_point(float x, float y, float radius) const {
	ofDrawEllipse(x, y, radius, radius);
}

void Renderer::draw_line(float x1, float y1, float x2, float y2) const {
	ofDrawLine(x1, y1, x2, y2);
}

void Renderer::draw_rectangle(float x1, float y1, float x2, float y2) const {
	ofDrawRectangle(x1, y1, x2 - x1, y2 - y1);
}

void Renderer::draw_ellipse(float x1, float y1, float x2, float y2) const {
	float diameter_x = x2 - x1;
	float diameter_y = y2 - y1;

	ofDrawEllipse(x1 + diameter_x / 2.0f, y1 + diameter_y / 2.0f, diameter_x, diameter_y);
}

void Renderer::draw_zone(float x1, float y1, float x2, float y2) const {
	float x2_clamp = std::min(std::max(0.0f, x2), (float)ofGetWidth());
	float y2_clamp = std::min(std::max(0.0f, y2), (float)ofGetHeight());

	ofSetLineWidth(radius);
	ofSetColor(255);
	ofNoFill();
	ofDrawRectangle(x1, y1, x2_clamp - x1, y2_clamp - y1);
	ofFill();
	ofDrawEllipse(x1, y1, radius, radius);
	ofDrawEllipse(x1, y2_clamp, radius, radius);
	ofDrawEllipse(x2_clamp, y1, radius, radius);
	ofDrawEllipse(x2_clamp, y2_clamp, radius, radius);
}

void Renderer::draw_cursor(float x, float y) const {
	float length = 10.0f;
	float offset = 5.0f;

	ofSetLineWidth(2);
	ofSetColor(31);
	ofDrawLine(x + offset, y, x + offset + length, y);
	ofDrawLine(x - offset, y, x - offset - length, y);
	ofDrawLine(x, y + offset, x, y + offset + length);
	ofDrawLine(x, y - offset, x, y - offset - length);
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

Renderer::~Renderer() {
	std::free(shapes);
}
