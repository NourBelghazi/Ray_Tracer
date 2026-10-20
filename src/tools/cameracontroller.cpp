#include "tools/cameracontroller.h"
#include "ui/style.h"

void CameraController::setup(Scene* scene, Interface* gui)
{
  this->scene = scene;
  this->gui = gui;
  start_position = scene->camera.getGlobalPosition();
  gui->camera_reset_button.addListener(this, &CameraController::onResetClicked);

  reset();
  current = goal;
  applyToCamera();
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
  current.distance += (goal.distance - current.distance) * a;
  current.yaw += (goal.yaw - current.yaw) * a;
  current.pitch += (goal.pitch - current.pitch) * a;

  applyToCamera();
}

void CameraController::drawOverlay() const
{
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
    ? "ortho"
    : "fov " + ofToString(static_cast<int>(scene->camera.getFov()));
  if (gui->camera_fly)
    return "camera  vol  " + lens;
  return "camera  r " + ofToString(static_cast<int>(current.distance))
    + "  theta " + ofToString(static_cast<int>(ofWrapDegrees(current.yaw)))
    + "  phi " + ofToString(static_cast<int>(current.pitch))
    + "  " + lens;
}

void CameraController::applyAttributes()
{
  ofCamera& camera = scene->camera;
  camera.setFov(gui->camera_fov);
  camera.setNearClip(gui->camera_near);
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
  const float status_bar_height = style::getTextLinesHeight(2) + 2.0f * style::padding;
  ofRectangle box(style::margin, ofGetHeight() - status_bar_height - style::margin - gizmo_box, gizmo_box, gizmo_box);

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
