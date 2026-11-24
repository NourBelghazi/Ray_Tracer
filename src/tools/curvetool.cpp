#include "tools/curvetool.h"
#include "scene/3d/parametriccurve.h"
#include "app/undoredoactions.h"

void CurveTool::setup(Scene * scene, Interface * gui, History * history)
{
  this->scene = scene;
  this->gui = gui;
  this->history = history;
}

std::string CurveTool::getName() const
{
  return "Dessiner une courbe (4)";
}

std::string CurveTool::getUsageHint() const
{
  return "Clic : poser un point (" + ofToString(points.size()) + ")   Entrée : terminer (5 points min.)   Retour arrière : retirer   Échap : annuler";
}

CursorType CurveTool::getCursor(int x, int y) const
{
  return CursorType::Crosshair;
}

void CurveTool::deactivate()
{
  points.clear();
}

void CurveTool::mousePressed(int x, int y, int button)
{
  if (button != OF_MOUSE_BUTTON_LEFT)
    return;

  glm::vec3 point;
  if (pointAt(x, y, point))
    points.push_back(point);
}

void CurveTool::keyReleased(int key)
{
  if (key == OF_KEY_RETURN)
    finish();
  else if (key == OF_KEY_BACKSPACE && !points.empty())
    points.pop_back();
}

bool CurveTool::pointAt(int x, int y, glm::vec3 & point) const
{
  const ofCamera & camera = scene->camera;
  const glm::vec3 p0 = camera.screenToWorld(glm::vec3(x, y, -1.0f));
  const glm::vec3 p1 = camera.screenToWorld(glm::vec3(x, y, 1.0f));
  const glm::vec3 direction = p1 - p0;
  const glm::vec3 normal = camera.getLookAtDir();
  const glm::vec3 anchor = points.empty() ? glm::vec3(0.0f, 40.0f, 0.0f) : points.front();

  const float denominator = glm::dot(direction, normal);
  if (std::abs(denominator) < 1e-6f)
    return false;

  const float t = glm::dot(anchor - p0, normal) / denominator;
  if (t < 0.0f || t > 1.0f)
    return false;

  point = p0 + t * direction;
  return true;
}

void CurveTool::finish()
{
  if (static_cast<int>(points.size()) < min_points) {
    const int missing = min_points - static_cast<int>(points.size());
    gui->showMessage("Courbe : encore " + ofToString(missing) + " point(s) à poser", true);
    return;
  }

  glm::vec3 center(0.0f);
  for (const glm::vec3 & p : points)
    center += p;
  center /= static_cast<float>(points.size());

  auto curve = std::make_unique<ParametricCurve>();
  curve->camera = &scene->camera;
  curve->setup();
  curve->points.clear();
  for (const glm::vec3 & p : points)
    curve->points.push_back(p - center);
  curve->setPosition(center);

  scene->clearSelection();
  SceneObject * added = scene->add(std::move(curve));
  added->selected = true;
  history->push(std::make_unique<AddAction>(added));

  gui->showMessage("Courbe créée (" + ofToString(points.size()) + " points)");
  points.clear();
}

void CurveTool::drawOverlay()
{
  if (points.empty())
    return;

  ParametricCurve preview;
  preview.points = points;
  const std::vector<glm::vec3> path = preview.sample();

  scene->camera.begin();
  ofPushStyle();
  ofDisableLighting();

  ofSetColor(150, 150, 160);
  ofPolyline polygon;
  for (const glm::vec3 & p : points)
    polygon.addVertex(p);
  polygon.draw();

  if (points.size() >= 2) {
    ofSetColor(255, 190, 60);
    ofPolyline line;
    for (const glm::vec3 & p : path)
      line.addVertex(p);
    line.draw();
  }

  ofSetColor(255);
  for (const glm::vec3 & p : points)
    ofDrawSphere(p, 2.0f);

  ofPopStyle();
  scene->camera.end();
}
