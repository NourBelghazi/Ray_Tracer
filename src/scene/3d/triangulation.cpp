#include "scene/3d/triangulation.h"
#include "scene/3d/model.h"
#include <algorithm>
#include <map>
#include <utility>

void Triangulation::setup()
{
  fill_color = ofColor(120, 185, 110);
  generate();
}

void Triangulation::generate()
{
  // points aleatoires dans un disque, avec une hauteur donnee par un bruit de Perlin
  points.clear();
  const float seed = ofRandom(1000.0f);
  for (int i = 0; i < point_count; i++) {
    const float angle = ofRandom(TWO_PI);
    const float distance = radius * std::sqrt(ofRandom(1.0f));   // racine : repartition uniforme dans le disque
    const float x = distance * std::cos(angle);
    const float z = distance * std::sin(angle);
    const float y = height * ofNoise(x * 0.02f + seed, z * 0.02f + seed);
    points.push_back(glm::vec3(x, y, z));
  }
  triangles = delaunay(points);
  buildMeshes();
}

void Triangulation::setPoints(const std::vector<glm::vec3> & new_points)
{
  points = new_points;
  triangles = delaunay(points);
  buildMeshes();
}

namespace {

struct Circle
{
  glm::vec2 center;
  float radius2;   // rayon au carre
};

// cercle circonscrit du triangle abc (dans le plan x-z)
Circle circumcircle(const glm::vec2 & a, const glm::vec2 & b, const glm::vec2 & c)
{
  const float d = 2.0f * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
  if (std::abs(d) < 1e-9f)
    return { a, std::numeric_limits<float>::max() };   // triangle plat : contient tout, il sera retire
  const float a2 = glm::dot(a, a);
  const float b2 = glm::dot(b, b);
  const float c2 = glm::dot(c, c);
  const glm::vec2 center((a2 * (b.y - c.y) + b2 * (c.y - a.y) + c2 * (a.y - b.y)) / d,
    (a2 * (c.x - b.x) + b2 * (a.x - c.x) + c2 * (b.x - a.x)) / d);
  return { center, glm::dot(a - center, a - center) };
}

}

std::vector<std::array<int, 3>> Triangulation::delaunay(const std::vector<glm::vec3> & input)
{
  const int n = static_cast<int>(input.size());
  std::vector<glm::vec2> p;
  for (const glm::vec3 & point : input)
    p.push_back(glm::vec2(point.x, point.z));
  if (n < 3)
    return {};

  // 1. un super-triangle qui contient tous les points (ses sommets ont les indices n, n+1, n+2)
  glm::vec2 low = p[0];
  glm::vec2 high = p[0];
  for (const glm::vec2 & q : p) {
    low = glm::min(low, q);
    high = glm::max(high, q);
  }
  const glm::vec2 middle = (low + high) * 0.5f;
  const float size = std::max(high.x - low.x, high.y - low.y) * 20.0f + 1.0f;
  p.push_back(middle + glm::vec2(-size, -size));
  p.push_back(middle + glm::vec2(size, -size));
  p.push_back(middle + glm::vec2(0.0f, size));

  struct Triangle
  {
    std::array<int, 3> v;
    Circle circle;
  };
  auto make = [&p](int a, int b, int c) {
    return Triangle { { a, b, c }, circumcircle(p[a], p[b], p[c]) };
  };
  std::vector<Triangle> mesh = { make(n, n + 1, n + 2) };

  // 2. insertion des points un par un
  for (int i = 0; i < n; i++) {
    // triangles "mauvais" : leur cercle circonscrit contient le nouveau point
    std::vector<Triangle> kept;
    std::map<std::pair<int, int>, int> edge_count;
    for (const Triangle & t : mesh) {
      const glm::vec2 offset = p[i] - t.circle.center;
      if (glm::dot(offset, offset) < t.circle.radius2) {
        for (int k = 0; k < 3; k++) {
          const int a = t.v[k];
          const int b = t.v[(k + 1) % 3];
          edge_count[{ std::min(a, b), std::max(a, b) }]++;
        }
      } else {
        kept.push_back(t);
      }
    }
    // le trou laisse par les mauvais triangles est borde par les aretes qu'ils ne partagent pas :
    // chaque arete du bord est reliee au nouveau point
    for (const auto & entry : edge_count)
      if (entry.second == 1)
        kept.push_back(make(entry.first.first, entry.first.second, i));
    mesh = std::move(kept);
  }

  // 3. on retire les triangles qui touchent le super-triangle
  std::vector<std::array<int, 3>> result;
  for (const Triangle & t : mesh)
    if (t.v[0] < n && t.v[1] < n && t.v[2] < n)
      result.push_back(t.v);
  return result;
}

void Triangulation::buildMeshes()
{
  mesh.clear();
  edges.clear();
  edges.setMode(OF_PRIMITIVE_LINES);

  for (std::array<int, 3> t : triangles) {
    glm::vec3 a = points[t[0]];
    glm::vec3 b = points[t[1]];
    glm::vec3 c = points[t[2]];
    glm::vec3 normal = glm::cross(b - a, c - a);
    if (normal.y < 0.0f) {   // face tournee vers le haut
      std::swap(b, c);
      normal = -normal;
    }
    normal = glm::normalize(normal);
    for (const glm::vec3 & v : { a, b, c }) {
      mesh.addVertex(v);
      mesh.addNormal(normal);
    }
    // aretes legerement au-dessus de la surface pour rester visibles
    const glm::vec3 lift(0.0f, 0.15f, 0.0f);
    for (const auto & segment : { std::make_pair(a, b), std::make_pair(b, c), std::make_pair(c, a) }) {
      edges.addVertex(segment.first + lift);
      edges.addVertex(segment.second + lift);
    }
  }
}

std::string Triangulation::getTypeName() const
{
  return "Triangulation";
}

void Triangulation::customDraw(const ofBaseRenderer * renderer) const
{
  material.setDiffuseColor(fill_color);
  material.setAmbientColor(fill_color * 0.35f);
  material.setSpecularColor(ofFloatColor(0.15f, 0.15f, 0.15f, 1.0f));
  material.setEmissiveColor(ofFloatColor(0.0f, 0.0f, 0.0f, 1.0f));
  material.setShininess(16.0f);
  material.setCustomShader(Model::lighting_shader);
  material.begin();
  mesh.draw();
  material.end();

  ofPushStyle();
  ofSetColor(fill_color * 0.35f);
  edges.draw();
  ofSetColor(250);
  for (const glm::vec3 & point : points)
    ofDrawSphere(point + glm::vec3(0.0f, 0.3f, 0.0f), 0.9f);
  ofPopStyle();
}

void Triangulation::drawForPicking() const
{
  ofPushMatrix();
  ofMultMatrix(getGlobalTransformMatrix());
  mesh.draw();
  ofPopMatrix();
}

void Triangulation::drawSelection() const
{
  ofPushMatrix();
  ofMultMatrix(getGlobalTransformMatrix());
  ofPushStyle();
  ofSetColor(0, 170, 255);
  edges.draw();
  ofPopStyle();
  ofPopMatrix();
}

bool Triangulation::isInside(const ofRectangle & area) const
{
  if (!camera)
    return false;
  const glm::mat4 matrix = getGlobalTransformMatrix();
  for (const glm::vec3 & p : points) {
    const glm::vec3 screen = camera->worldToScreen(glm::vec3(matrix * glm::vec4(p, 1.0f)));
    if (area.inside(screen.x, screen.y))
      return true;
  }
  return false;
}

std::unique_ptr<SceneObject> Triangulation::clone() const
{
  auto copy = std::make_unique<Triangulation>(*this);
  copy->selected = false;
  copy->name = name + " copie";
  copy->setPosition(getPosition() + glm::vec3(radius * 2.2f, 0.0f, 0.0f));
  return copy;
}
