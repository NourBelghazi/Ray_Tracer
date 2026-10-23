#include "tools/cameracontroller.h"
#include "ui/style.h"

void CameraController::setup(Scene* scene, Interface* gui)
{
  this->scene = scene;
  this->gui = gui;
  start_position = scene->camera.getGlobalPosition();
  gui->camera_reset_button.addListener(this, &CameraController::onResetClicked);
  gui->camera_next_button.addListener(this, &CameraController::onNextCameraClicked);
  gui->camera_add_button.addListener(this, &CameraController::onAddCameraClicked);

  reset();
  current = goal;
  applyToCamera();

  // 3 cameras de depart, chacune avec ses propres attributs (5.2)
  CameraSlot main_camera;
  main_camera.name = "Caméra 1";
  main_camera.orbit = goal;

  CameraSlot top_camera;
  top_camera.name = "Caméra 2 (dessus)";
  top_camera.orbit = goal;
  top_camera.orbit.yaw = 0.0f;
  top_camera.orbit.pitch = max_pitch;
  top_camera.ortho = true;

  CameraSlot side_camera;
  side_camera.name = "Caméra 3 (côté)";
  side_camera.orbit = goal;
  side_camera.orbit.yaw = 90.0f;
  side_camera.orbit.pitch = 10.0f;
  side_camera.orbit.distance = goal.distance * 2.0f;
  side_camera.fov = 30.0f;

  cameras = { main_camera, top_camera, side_camera };
  active_camera = 0;
  gui->camera_active_name = style::label(cameras[0].name);
}

void CameraController::saveActiveCamera()
{
  // en mode vol, on repart de la position reelle de la camera
  if (gui->camera_fly)
    syncFromCamera();

  CameraSlot& slot = cameras[active_camera];
  slot.orbit = goal;
  slot.fov = gui->camera_fov;
  slot.near_clip = gui->camera_near;
  slot.far_clip = gui->camera_far;
  slot.ortho = gui->camera_ortho;
}

void CameraController::loadCamera(const CameraSlot& slot)
{
  // seules les valeurs visees changent : la vue glisse en douceur vers la nouvelle camera
  goal = slot.orbit;
  gui->camera_fov = slot.fov;
  gui->camera_near = slot.near_clip;
  gui->camera_far = slot.far_clip;
  gui->camera_ortho = slot.ortho;
  gui->camera_fly = false;
  was_flying = false;
  gui->camera_active_name = style::label(slot.name);
}

void CameraController::selectCamera(int index)
{
  if (index < 0 || index >= static_cast<int>(cameras.size()) || index == active_camera)
    return;

  saveActiveCamera();
  active_camera = index;
  loadCamera(cameras[active_camera]);
}

void CameraController::nextCamera()
{
  selectCamera((active_camera + 1) % static_cast<int>(cameras.size()));
}

void CameraController::addCamera()
{
  // nouvelle camera = copie de la vue actuelle, qui devient active
  if (static_cast<int>(cameras.size()) >= max_cameras)
    return;

  saveActiveCamera();
  CameraSlot slot = cameras[active_camera];
  slot.name = "Caméra " + ofToString(cameras.size() + 1);
  cameras.push_back(slot);
  active_camera = static_cast<int>(cameras.size()) - 1;
  loadCamera(cameras[active_camera]);
}

void CameraController::onNextCameraClicked()
{
  nextCamera();
}

void CameraController::onAddCameraClicked()
{
  addCamera();
}

void CameraController::update()
{
  applyAttributes();

  // mode vol : la camera de Sasha se deplace elle-meme, on ne la replace pas
  if (gui->camera_fly) {
    was_flying = true;
    return;
  }

  // retour en orbite : on repart de la ou la camera se trouve, sans saut
  if (was_flying) {
    syncFromCamera();
    was_flying = false;
  }

  // amorti : actuel <- actuel + (vise - actuel) x (1 - e^(-k dt))
  const float dt = static_cast<float>(ofGetLastFrameTime());
  const float a = 1.0f - std::exp(-smoothing * dt);

  current.target += (goal.target - current.target) * a;
  // distance bornee : jamais au-dela de la moitie du plan arriere (sinon la scene disparait,
  // ex. apres beaucoup de defilement au pave tactile)
  goal.distance = ofClamp(goal.distance, min_distance, gui->camera_far * 0.5f);
  current.distance += (goal.distance - current.distance) * a;
  current.yaw += (goal.yaw - current.yaw) * a;
  current.pitch += (goal.pitch - current.pitch) * a;

  applyToCamera();
}

void CameraController::drawOverlay() const
{
  if (gui->camera_show_others)
    drawOtherCameras();
  if (isDragging())
    drawTargetMarker();
  drawAxesGizmo();
}

void CameraController::reset()
{
  // angles retrouves a partir de la position de depart :
  // theta = atan2(x, z)    phi = asin(y / r)
  const glm::vec3 offset = start_position;
  goal.target = glm::vec3(0.0f);
  goal.distance = glm::length(offset);
  goal.yaw = glm::degrees(std::atan2(offset.x, offset.z));
  goal.pitch = glm::degrees(std::asin(offset.y / goal.distance));

  gui->camera_fov = 60.0f;
  gui->camera_near = 1.0f;
  gui->camera_far = 5000.0f;
  gui->camera_ortho = false;
  gui->camera_fly = false;
  was_flying = false;
}

void CameraController::setView(float yaw, float pitch)
{
  gui->camera_fly = false;
  was_flying = false;
  // on choisit le tour equivalent le plus proche (ex. 360 au lieu de 0)
  // pour que la transition ne fasse pas plusieurs tours complets
  goal.yaw = yaw + 360.0f * std::round((goal.yaw - yaw) / 360.0f);
  goal.pitch = pitch;
}

void CameraController::focusOn(const glm::vec3& min, const glm::vec3& max)
{
  // en mode vol, on repart de la position reelle de la camera pour glisser sans saut
  if (gui->camera_fly) {
    syncFromCamera();
    gui->camera_fly = false;
    was_flying = false;
  }

  // la boite est enveloppee par une sphere : centre c, rayon r = |max - min| / 2
  // la ligne de vue garde son orientation et passe par c
  const glm::vec3 center = (min + max) * 0.5f;
  const float radius = std::max(glm::length(max - min) * 0.5f, min_distance) * focus_margin;
  const float aspect = static_cast<float>(ofGetWidth()) / std::max(1, ofGetHeight());

  float distance;
  if (gui->camera_ortho) {
    // orthogonale : la vue couvre (hauteur x echelle) unites, avec echelle = d / reference
    const float pixels = static_cast<float>(std::min(ofGetWidth(), ofGetHeight()));
    distance = 2.0f * radius * ortho_reference / std::max(1.0f, pixels);
  } else {
    // perspective : la sphere touche le bord du cone de vision quand d = r / sin(fov / 2) ;
    // on prend le plus etroit des angles vertical et horizontal
    // fov horizontal = 2 atan(tan(fov vertical / 2) x aspect)
    const float half_v = glm::radians(static_cast<float>(gui->camera_fov)) * 0.5f;
    const float half_h = std::atan(std::tan(half_v) * aspect);
    distance = radius / std::sin(std::min(half_v, half_h));
  }

  goal.target = center;
  goal.distance = std::max(min_distance, distance);
}

bool CameraController::isDragging() const
{
  return orbiting || panning;
}

void CameraController::mousePressed(int x, int y, int button)
{
  const bool shift = ofGetKeyPressed(OF_KEY_SHIFT);
  panning = (button == OF_MOUSE_BUTTON_MIDDLE) || (button == OF_MOUSE_BUTTON_RIGHT && shift);
  orbiting = (button == OF_MOUSE_BUTTON_RIGHT && !shift);
  last_x = x;
  last_y = y;
}

void CameraController::mouseDragged(int x, int y)
{
  const float dx = static_cast<float>(x - last_x);
  const float dy = static_cast<float>(y - last_y);
  last_x = x;
  last_y = y;

  if (orbiting) {
    goal.yaw -= dx * orbit_speed;
    goal.pitch = ofClamp(goal.pitch + dy * orbit_speed, -max_pitch, max_pitch);
  } else if (panning) {
    // deplacement du point vise dans le plan de l'ecran
    const glm::vec3 side = scene->camera.getSideDir();
    const glm::vec3 up = scene->camera.getUpDir();
    goal.target += (-dx * side + dy * up) * goal.distance * pan_speed;
  }
}

void CameraController::mouseReleased()
{
  orbiting = false;
  panning = false;
}

void CameraController::mouseScrolled(int x, int y, float scroll_x, float scroll_y)
{
  // mode vol : la molette avance ou recule dans la direction du regard
  if (gui->camera_fly) {
    scene->camera.move(scene->camera.getLookAtDir() * scroll_y * 10.0f);
    return;
  }

  if (!gui->camera_touchpad) {
    // souris : la molette zoome vers le point sous le curseur
    zoomToward(x, y, scroll_y);
    return;
  }

  // pave tactile : glisser a 2 doigts envoie des evenements de defilement
  const bool ctrl = ofGetKeyPressed(OF_KEY_CONTROL);
  const bool shift = ofGetKeyPressed(OF_KEY_SHIFT);
  if (ctrl) {
    // pincer : Windows l'envoie comme ctrl + molette
    zoomToward(x, y, scroll_y);
  } else if (shift) {
    const glm::vec3 side = scene->camera.getSideDir();
    const glm::vec3 up = scene->camera.getUpDir();
    goal.target += (scroll_x * side - scroll_y * up) * goal.distance * pan_speed * 10.0f;
  } else {
    goal.yaw += scroll_x * touchpad_speed;
    goal.pitch = ofClamp(goal.pitch - scroll_y * touchpad_speed, -max_pitch, max_pitch);
  }
}

void CameraController::zoomToward(int x, int y, float steps)
{
  // zoom : r <- r x 0.9^crans (vers l'avant = plus proche)
  const float factor = std::pow(zoom_factor, steps);

  // point sous la souris, a la profondeur du point vise ;
  // le point vise glisse vers lui : c <- c + (p - c) x (1 - facteur)
  const float depth = scene->camera.worldToScreen(goal.target).z;
  const glm::vec3 under_mouse = scene->camera.screenToWorld(glm::vec3(x, y, depth));
  const glm::vec3 shift = (under_mouse - goal.target) * (1.0f - factor);

  // securite : si le calcul echoue, zoom simple vers le centre
  if (std::isfinite(shift.x) && std::isfinite(shift.y) && std::isfinite(shift.z))
    goal.target += shift;

  goal.distance = std::max(min_distance, goal.distance * factor);
}

float CameraController::getDistance() const
{
  return current.distance;
}

std::string CameraController::describe() const
{
  const std::string lens = scene->camera.getOrtho()
    ? "Orthogonale"
    : "Perspective, FOV " + ofToString(static_cast<int>(scene->camera.getFov())) + "°";
  const std::string label = cameras.empty() ? std::string("Caméra") : cameras[active_camera].name;
  if (gui->camera_fly)
    return label + " · Vol · " + lens;
  return label + " · " + lens
    + " · r " + ofToString(static_cast<int>(current.distance))
    + "  θ " + ofToString(static_cast<int>(ofWrapDegrees(current.yaw))) + "°"
    + "  φ " + ofToString(static_cast<int>(current.pitch)) + "°";
}

void CameraController::applyAttributes()
{
  ofCamera& camera = scene->camera;
  camera.setFov(gui->camera_fov);
  // orthogonale : la profondeur ne change pas la taille, on garde aussi ce qui est
  // derriere la camera (plan avant negatif), sinon le sol et la grille sont coupes
  camera.setNearClip(gui->camera_ortho ? -gui->camera_far : gui->camera_near);
  camera.setFarClip(gui->camera_far);

  const bool ortho = gui->camera_ortho;
  if (ortho != camera.getOrtho()) {
    if (ortho)
      camera.enableOrtho();
    else
      camera.disableOrtho();
  }
}

void CameraController::applyToCamera()
{
  // position = c + r (cos phi sin theta, sin phi, cos phi cos theta)
  const float theta = glm::radians(current.yaw);
  const float phi = glm::radians(current.pitch);
  const glm::vec3 direction(
    std::cos(phi) * std::sin(theta),
    std::sin(phi),
    std::cos(phi) * std::cos(theta));

  ofCamera& camera = scene->camera;
  camera.setPosition(current.target + direction * current.distance);
  camera.lookAt(current.target);

  // en orthogonale, la distance ne change pas la taille a l'ecran :
  // on zoome plutot avec l'echelle de la camera
  const float scale = camera.getOrtho() ? current.distance / ortho_reference : 1.0f;
  camera.setScale(scale);
}

void CameraController::drawTargetMarker() const
{
  // point vise : centre de l'orbite, visible pendant le glissement
  const glm::vec3 screen = scene->camera.worldToScreen(current.target);

  ofPushStyle();
  ofNoFill();
  ofSetColor(0, 170, 255);
  ofDrawCircle(screen.x, screen.y, 6.0f);
  ofDrawLine(screen.x - 10.0f, screen.y, screen.x + 10.0f, screen.y);
  ofDrawLine(screen.x, screen.y - 10.0f, screen.x, screen.y + 10.0f);
  ofPopStyle();
}

void CameraController::drawAxesGizmo() const
{
  if (!gui->camera_gizmo)
    return;

  // carre en bas a gauche, au-dessus de la barre d'etat
  ofRectangle box(style::margin, ofGetHeight() - style::status_bar_height - style::margin - gizmo_box, gizmo_box, gizmo_box);

  // s'il touche le panneau de gauche (fenetre basse), il se place a droite de celui-ci
  const ofRectangle panel = gui->getPanelShape();
  if (box.intersects(panel))
    box.x = panel.getRight() + style::margin;

  style::drawMatteBox(box);

  // chaque axe du monde est exprime dans l'espace de la camera :
  // d = q^-1 x axe  (q = orientation de la camera), puis projete en 2D (x, -y)
  const glm::vec2 center = box.getCenter();
  const glm::quat inverse = glm::inverse(scene->camera.getGlobalOrientation());

  struct Axis
  {
    glm::vec3 direction;
    ofColor color;
    std::string label;
  };
  std::vector<Axis> axes;
  const glm::vec3 world_axes[3] = { glm::vec3(1, 0, 0), glm::vec3(0, 1, 0), glm::vec3(0, 0, 1) };
  const ofColor colors[3] = { ofColor(235, 80, 80), ofColor(110, 200, 90), ofColor(80, 140, 255) };
  const std::string labels[3] = { "X", "Y", "Z" };
  for (int i = 0; i < 3; i++) {
    axes.push_back({ inverse * world_axes[i], colors[i], labels[i] });
    axes.push_back({ inverse * -world_axes[i], colors[i], "" });
  }

  // du plus eloigne au plus proche : les pastilles proches passent devant
  std::sort(axes.begin(), axes.end(), [](const Axis& a, const Axis& b) { return a.direction.z < b.direction.z; });

  ofPushStyle();
  for (const Axis& axis : axes) {
    const glm::vec2 end = center + glm::vec2(axis.direction.x, -axis.direction.y) * gizmo_size;
    const bool positive = !axis.label.empty();

    if (positive) {
      ofSetLineWidth(2.0f);
      ofSetColor(axis.color);
      ofDrawLine(center.x, center.y, end.x, end.y);
      ofFill();
      ofDrawCircle(end.x, end.y, 8.0f);
      style::drawTextLines({ axis.label }, end.x - 3.5f, end.y - 6.0f, ofColor(20));
    } else {
      // axe negatif : pastille pale, sans lettre
      ofFill();
      ofSetColor(axis.color, 70);
      ofDrawCircle(end.x, end.y, 6.0f);
      ofNoFill();
      ofSetColor(axis.color, 160);
      ofDrawCircle(end.x, end.y, 6.0f);
    }
  }
  ofPopStyle();
}

void CameraController::drawOtherCameras() const
{
  // chaque camera inactive est dessinee dans la scene comme une petite camera :
  // boitier + objectif, volume de vision translucide (pyramide en perspective,
  // prisme en orthogonale), ligne pointillee vers son point vise et etiquette
  static const ofColor palette[] = {
    ofColor(255, 190, 70), ofColor(90, 200, 255), ofColor(240, 110, 200), ofColor(140, 220, 110) };

  const glm::vec3 eye = scene->camera.getGlobalPosition();

  for (int i = 0; i < static_cast<int>(cameras.size()); i++) {
    if (i == active_camera)
      continue;

    const CameraSlot& slot = cameras[i];
    const ofColor color = palette[i % 4];
    const float theta = glm::radians(slot.orbit.yaw);
    const float phi = glm::radians(slot.orbit.pitch);
    const glm::vec3 direction(std::cos(phi) * std::sin(theta), std::sin(phi), std::cos(phi) * std::cos(theta));
    const glm::vec3 position = slot.orbit.target + direction * slot.orbit.distance;

    // repere de la camera (elle regarde vers -Z dans son propre repere)
    ofNode frame;
    frame.setPosition(position);
    frame.lookAt(slot.orbit.target);

    // taille constante a l'ecran : proportionnelle a la distance a l'observateur
    const float s = std::max(3.0f, glm::distance(eye, position) * 0.035f);
    const float depth = s * 3.0f;
    const float half_h = slot.ortho ? s * 0.9f : depth * std::tan(glm::radians(slot.fov) / 2.0f);
    const float half_w = half_h * (static_cast<float>(ofGetWidth()) / ofGetHeight());
    const float near_half_h = slot.ortho ? half_h : s * 0.25f;
    const float near_half_w = slot.ortho ? half_w : s * 0.25f * (half_w / half_h);

    scene->camera.begin();
    ofPushStyle();
    ofEnableDepthTest();
    ofEnableAlphaBlending();
    ofPushMatrix();
    ofMultMatrix(frame.getGlobalTransformMatrix());

    // volume de vision : 4 faces translucides + aretes
    const glm::vec3 n[4] = {
      { -near_half_w, -near_half_h, -s * 0.5f }, {  near_half_w, -near_half_h, -s * 0.5f },
      {  near_half_w,  near_half_h, -s * 0.5f }, { -near_half_w,  near_half_h, -s * 0.5f } };
    const glm::vec3 f[4] = {
      { -half_w, -half_h, -depth }, {  half_w, -half_h, -depth },
      {  half_w,  half_h, -depth }, { -half_w,  half_h, -depth } };

    ofMesh volume;
    volume.setMode(OF_PRIMITIVE_TRIANGLES);
    for (int k = 0; k < 4; k++) {
      const int next = (k + 1) % 4;
      for (const glm::vec3& v : { n[k], f[k], f[next], n[k], f[next], n[next] })
        volume.addVertex(v);
    }
    ofSetColor(color, 35);
    glDepthMask(GL_FALSE);   // le voile translucide ne cache rien
    volume.draw();
    glDepthMask(GL_TRUE);

    ofSetColor(color, 200);
    ofSetLineWidth(1.5f);
    for (int k = 0; k < 4; k++) {
      const int next = (k + 1) % 4;
      ofDrawLine(n[k], f[k]);
      ofDrawLine(f[k], f[next]);
      ofDrawLine(n[k], n[next]);
    }
    // petit triangle au-dessus du cadre : indique le "haut" de la camera
    ofDrawTriangle(
      glm::vec3(-half_w * 0.3f, half_h * 1.1f, -depth),
      glm::vec3(half_w * 0.3f, half_h * 1.1f, -depth),
      glm::vec3(0.0f, half_h * 1.45f, -depth));

    // boitier et objectif
    ofFill();
    ofSetColor(45, 45, 52);
    ofDrawBox(glm::vec3(0.0f, 0.0f, s * 0.45f), s * 1.2f, s * 0.85f, s * 0.9f);
    ofSetColor(color);
    ofDrawCylinder(glm::vec3(0.0f, 0.0f, -s * 0.15f), s * 0.3f, s * 0.6f);
    ofPopMatrix();

    // ligne pointillee vers le point vise
    const int dashes = 24;
    ofSetColor(color, 110);
    ofSetLineWidth(1.0f);
    for (int d = 0; d < dashes; d += 2) {
      const glm::vec3 a = position + (slot.orbit.target - position) * (static_cast<float>(d) / dashes);
      const glm::vec3 b = position + (slot.orbit.target - position) * (static_cast<float>(d + 1) / dashes);
      ofDrawLine(a, b);
    }
    ofDisableDepthTest();
    ofPopStyle();
    scene->camera.end();

    // etiquette : pastille avec le nom, a cote de la camera
    const glm::vec3 screen = scene->camera.worldToScreen(position);
    if (screen.z <= -1.0f || screen.z >= 1.0f)
      continue;

    const std::string label = slot.name;
    const float label_w = style::textWidth(label) + 16.0f;
    const float label_h = 18.0f;
    const float lx = screen.x + 14.0f;
    const float ly = screen.y - label_h - 6.0f;
    ofPushStyle();
    ofFill();
    ofSetColor(20, 20, 24, 210);
    ofDrawRectRounded(lx, ly, label_w, label_h, 4.0f);
    ofSetColor(color);
    ofDrawRectRounded(lx, ly, 4.0f, label_h, 2.0f);
    ofPopStyle();
    style::drawTextLines({ label }, lx + 10.0f, ly + 3.0f, ofColor(235));
  }
}

void CameraController::syncFromCamera()
{
  // point vise = devant la camera, a la distance actuelle
  const ofCamera& camera = scene->camera;
  const glm::vec3 position = camera.getGlobalPosition();
  goal.target = position + camera.getLookAtDir() * goal.distance;

  // angles retrouves a partir de la direction cible -> camera :
  // theta = atan2(x, z)   phi = asin(y / r)
  const glm::vec3 offset = position - goal.target;
  goal.yaw = glm::degrees(std::atan2(offset.x, offset.z));
  goal.pitch = ofClamp(glm::degrees(std::asin(ofClamp(offset.y / goal.distance, -1.0f, 1.0f))), -max_pitch, max_pitch);
  current = goal;
}

void CameraController::onResetClicked()
{
  reset();
}
