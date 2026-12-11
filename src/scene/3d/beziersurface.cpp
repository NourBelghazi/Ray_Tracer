#include "scene/3d/beziersurface.h"
#include "scene/3d/model.h"
#include <algorithm>

void BezierSurface::setup()
{
  const float heights[4][4] = {
    { 0.0f, 10.0f, 10.0f, 0.0f },
    { 10.0f, 50.0f, -20.0f, 10.0f },
    { 10.0f, -20.0f, 50.0f, 10.0f },
    { 0.0f, 10.0f, 10.0f, 0.0f } };

  points.clear();
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      points.push_back(glm::vec3(-60.0f + j * 40.0f, heights[i][j], -60.0f + i * 40.0f));
  fill_color = ofColor(90, 170, 220);
}

std::string BezierSurface::getTypeName() const
{
  return "Surface de Bézier";
}

float BezierSurface::bernstein(int i, float t)
{
  const float s = 1.0f - t;
  if (i == 0)
    return s * s * s;
  if (i == 1)
    return 3.0f * t * s * s;
  if (i == 2)
    return 3.0f * t * t * s;
  return t * t * t;
}

float BezierSurface::bernsteinDerivative(int i, float t)
{
  const float s = 1.0f - t;
  if (i == 0)
    return -3.0f * s * s;
  if (i == 1)
    return 3.0f * s * s - 6.0f * t * s;
  if (i == 2)
    return 6.0f * t * s - 3.0f * t * t;
  return 3.0f * t * t;
}

glm::vec3 BezierSurface::evaluate(float u, float v) const
{
  glm::vec3 result(0.0f);
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      result += bernstein(i, v) * bernstein(j, u) * points[i * 4 + j];
  return result;
}

glm::vec3 BezierSurface::normalAt(float u, float v) const
{
  glm::vec3 du(0.0f);
  glm::vec3 dv(0.0f);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      du += bernstein(i, v) * bernsteinDerivative(j, u) * points[i * 4 + j];
      dv += bernsteinDerivative(i, v) * bernstein(j, u) * points[i * 4 + j];
    }
  }
  const glm::vec3 normal = glm::cross(dv, du);
  if (glm::length(normal) < 1e-6f)
    return glm::vec3(0.0f, 1.0f, 0.0f);
  return glm::normalize(normal);
}

ofMesh BezierSurface::buildMesh() const
{
  ofMesh mesh;
  if (points.size() < 16)
    return mesh;

  const int res = std::max(2, resolution);
  for (int i = 0; i <= res; i++) {
    for (int j = 0; j <= res; j++) {
      const float u = static_cast<float>(j) / res;
      const float v = static_cast<float>(i) / res;
      mesh.addVertex(evaluate(u, v));
      mesh.addNormal(normalAt(u, v));
    }
  }

  for (int i = 0; i < res; i++) {
    for (int j = 0; j < res; j++) {
      const ofIndexType a = i * (res + 1) + j;
      const ofIndexType b = a + 1;
      const ofIndexType c = a + res + 1;
      const ofIndexType d = c + 1;
      mesh.addTriangle(a, c, b);
      mesh.addTriangle(b, c, d);
    }
  }
  return mesh;
}

int BezierSurface::controlPointAt(float x, float y) const
{
  if (!camera)
    return -1;

  int found = -1;
  float closest = 10.0f;
  for (int i = 0; i < static_cast<int>(points.size()); i++) {
    const glm::vec3 screen = camera->worldToScreen(getPointWorld(i));
    const float distance = glm::distance(glm::vec2(screen.x, screen.y), glm::vec2(x, y));
    if (distance < closest) {
      closest = distance;
      found = i;
    }
  }
  return found;
}

glm::vec3 BezierSurface::getPointWorld(int index) const
{
  return glm::vec3(getGlobalTransformMatrix() * glm::vec4(points[index], 1.0f));
}

void BezierSurface::setPointWorld(int index, const glm::vec3 & world)
{
  const glm::mat4 to_local = glm::inverse(getGlobalTransformMatrix());
  points[index] = glm::vec3(to_local * glm::vec4(world, 1.0f));
}

void BezierSurface::drawControlNet() const
{
  if (points.size() < 16)
    return;

  for (int i = 0; i < 4; i++) {
    ofPolyline row;
    ofPolyline column;
    for (int j = 0; j < 4; j++) {
      row.addVertex(points[i * 4 + j]);
      column.addVertex(points[j * 4 + i]);
    }
    row.draw();
    column.draw();
  }
  for (const glm::vec3 & p : points)
    ofDrawSphere(p, 2.0f);
}

void BezierSurface::customDraw(const ofBaseRenderer * renderer) const
{
  material.setDiffuseColor(fill_color);
  material.setAmbientColor(fill_color * 0.3f);
  material.setSpecularColor(ofFloatColor(0.3f, 0.3f, 0.3f, 1.0f));
  material.setEmissiveColor(ofFloatColor(0.0f, 0.0f, 0.0f, 1.0f));
  material.setShininess(32.0f);
  material.setCustomShader(Model::lighting_shader);
  material.begin();
  buildMesh().draw();
  material.end();
}

void BezierSurface::drawForPicking() const
{
  ofPushMatrix();
  ofMultMatrix(getGlobalTransformMatrix());
  buildMesh().draw();
  ofPopMatrix();
}

void BezierSurface::drawSelection() const
{
  ofPushMatrix();
  ofMultMatrix(getGlobalTransformMatrix());
  ofPushStyle();
  ofSetColor(0, 170, 255);
  buildMesh().drawWireframe();
  ofSetColor(255);
  drawControlNet();
  ofPopStyle();
  ofPopMatrix();
}

bool BezierSurface::isInside(const ofRectangle & area) const
{
  if (!camera)
    return false;

  const glm::mat4 matrix = getGlobalTransformMatrix();
  const ofMesh mesh = buildMesh();   // garder le maillage en vie pendant la boucle
  for (const glm::vec3 & p : mesh.getVertices()) {
    const glm::vec3 world = glm::vec3(matrix * glm::vec4(p, 1.0f));
    const glm::vec3 screen = camera->worldToScreen(world);
    if (area.inside(screen.x, screen.y))
      return true;
  }
  return false;
}

std::unique_ptr<SceneObject> BezierSurface::clone() const
{
  auto copy = std::make_unique<BezierSurface>();
  copy->points = points;
  copy->resolution = resolution;
  copy->camera = camera;
  copy->setFillColor(fill_color);
  copy->selected = false;
  copy->name = name + " copie";
  copy->setPosition(getPosition() + glm::vec3(140.0f, 0.0f, 0.0f));
  return copy;
}
