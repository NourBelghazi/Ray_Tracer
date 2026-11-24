#include "scene/3d/parametriccurve.h"
#include <algorithm>
#include <cmath>

void ParametricCurve::setup()
{
  points.clear();
  for (int i = 0; i < 6; i++)
    points.push_back(glm::vec3(-50.0f + i * 20.0f, (i % 2 == 0) ? -15.0f : 15.0f, 0.0f));
  fill_color = ofColor(255, 190, 60);
}

void ParametricCurve::randomize()
{
  if (points.size() < 2)
    return;

  glm::vec3 low = points.front();
  glm::vec3 high = points.front();
  for (const glm::vec3 & p : points) {
    low = glm::min(low, p);
    high = glm::max(high, p);
  }
  const glm::vec3 size = high - low;
  const glm::vec3 center = (low + high) * 0.5f;

  int axis = 0;
  if (size.y > size[axis])
    axis = 1;
  if (size.z > size[axis])
    axis = 2;

  const size_t last = points.size() - 1;
  for (size_t i = 0; i < points.size(); i++) {
    glm::vec3 p;
    for (int k = 0; k < 3; k++) {
      if (k == axis) {
        p[k] = low[k] + size[k] * static_cast<float>(i) / last;
      } else {
        const float half = std::max(size[k], 20.0f) * 0.5f;
        p[k] = ofRandom(center[k] - half, center[k] + half);
      }
    }
    points[i] = p;
  }
}

std::string ParametricCurve::getCurveName(int type)
{
  return type == 0 ? "Bézier" : "Catmull-Rom";
}

std::string ParametricCurve::getTypeName() const
{
  return "Courbe";
}

glm::vec3 ParametricCurve::bezier(float t) const
{
  const int n = static_cast<int>(points.size()) - 1;
  glm::vec3 result(0.0f);
  float coefficient = 1.0f;
  for (int i = 0; i <= n; i++) {
    if (i > 0)
      coefficient = coefficient * (n - i + 1) / i;
    const float weight = coefficient * std::pow(1.0f - t, static_cast<float>(n - i)) * std::pow(t, static_cast<float>(i));
    result += weight * points[i];
  }
  return result;
}

glm::vec3 ParametricCurve::catmullRom(const glm::vec3 & p0, const glm::vec3 & p1,
  const glm::vec3 & p2, const glm::vec3 & p3, float t)
{
  const float t2 = t * t;
  const float t3 = t2 * t;
  return 0.5f * (2.0f * p1
    + (-p0 + p2) * t
    + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2
    + (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3);
}

std::vector<glm::vec3> ParametricCurve::sample() const
{
  if (points.size() < 2)
    return points;

  std::vector<glm::vec3> path;
  const int res = std::max(2, resolution);

  if (type == 0) {
    for (int k = 0; k <= res; k++)
      path.push_back(bezier(static_cast<float>(k) / res));
    return path;
  }

  std::vector<glm::vec3> extended;
  extended.push_back(points.front());
  extended.insert(extended.end(), points.begin(), points.end());
  extended.push_back(points.back());

  const int segments = static_cast<int>(points.size()) - 1;
  const int steps = std::max(1, res / segments);
  for (int s = 0; s < segments; s++)
    for (int k = 0; k < steps; k++)
      path.push_back(catmullRom(extended[s], extended[s + 1], extended[s + 2], extended[s + 3],
        static_cast<float>(k) / steps));
  path.push_back(points.back());
  return path;
}

ofMesh ParametricCurve::buildTube(const std::vector<glm::vec3> & path, float radius)
{
  ofMesh mesh;
  const int sides = 8;
  const int n = static_cast<int>(path.size());
  if (n < 2)
    return mesh;

  for (int i = 0; i < n; i++) {
    glm::vec3 tangent = path[std::min(i + 1, n - 1)] - path[std::max(i - 1, 0)];
    if (glm::length(tangent) < 1e-5f)
      tangent = glm::vec3(1.0f, 0.0f, 0.0f);
    tangent = glm::normalize(tangent);
    const glm::vec3 up = std::abs(tangent.y) < 0.9f ? glm::vec3(0.0f, 1.0f, 0.0f) : glm::vec3(1.0f, 0.0f, 0.0f);
    const glm::vec3 normal = glm::normalize(glm::cross(tangent, up));
    const glm::vec3 binormal = glm::cross(tangent, normal);
    for (int s = 0; s < sides; s++) {
      const float angle = TWO_PI * s / sides;
      mesh.addVertex(path[i] + radius * (std::cos(angle) * normal + std::sin(angle) * binormal));
    }
  }

  for (int i = 0; i < n - 1; i++) {
    for (int s = 0; s < sides; s++) {
      const ofIndexType a = i * sides + s;
      const ofIndexType b = i * sides + (s + 1) % sides;
      const ofIndexType c = (i + 1) * sides + s;
      const ofIndexType d = (i + 1) * sides + (s + 1) % sides;
      mesh.addTriangle(a, c, b);
      mesh.addTriangle(b, c, d);
    }
  }
  return mesh;
}

void ParametricCurve::customDraw(const ofBaseRenderer * renderer) const
{
  const std::vector<glm::vec3> path = sample();

  ofPushStyle();
  ofDisableLighting();

  if (show_points) {
    ofSetColor(150, 150, 160);
    ofPolyline polygon;
    for (const glm::vec3 & p : points)
      polygon.addVertex(p);
    polygon.draw();
  }

  ofSetColor(fill_color);
  buildTube(path, thickness).draw();

  if (show_points) {
    ofSetColor(255);
    for (const glm::vec3 & p : points)
      ofDrawSphere(p, std::max(2.0f, thickness * 1.5f));
  }

  ofEnableLighting();
  ofPopStyle();
}

void ParametricCurve::drawForPicking() const
{
  ofPushMatrix();
  ofMultMatrix(getGlobalTransformMatrix());
  buildTube(sample(), std::max(3.0f, thickness + 1.5f)).draw();
  if (show_points)
    for (const glm::vec3 & p : points)
      ofDrawSphere(p, std::max(3.0f, thickness * 1.5f + 1.0f));
  ofPopMatrix();
}

void ParametricCurve::drawSelection() const
{
  ofPushMatrix();
  ofMultMatrix(getGlobalTransformMatrix());
  ofPushStyle();
  ofSetColor(0, 170, 255);
  buildTube(sample(), thickness + 0.6f).drawWireframe();
  ofPopStyle();
  ofPopMatrix();
}

bool ParametricCurve::isInside(const ofRectangle & area) const
{
  if (!camera)
    return false;

  const glm::mat4 matrix = getGlobalTransformMatrix();
  for (const glm::vec3 & p : sample()) {
    const glm::vec3 world = glm::vec3(matrix * glm::vec4(p, 1.0f));
    const glm::vec3 screen = camera->worldToScreen(world);
    if (area.inside(screen.x, screen.y))
      return true;
  }
  return false;
}

std::unique_ptr<SceneObject> ParametricCurve::clone() const
{
  auto copy = std::make_unique<ParametricCurve>();
  copy->points = points;
  copy->type = type;
  copy->resolution = resolution;
  copy->thickness = thickness;
  copy->show_points = show_points;
  copy->camera = camera;
  copy->setFillColor(fill_color);
  copy->selected = false;
  copy->name = name + " copie";
  copy->setPosition(getPosition() + glm::vec3(30.0f, 0.0f, 0.0f));
  return copy;
}
