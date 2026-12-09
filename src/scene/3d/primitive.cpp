#include "scene/3d/primitive.h"

Primitive::Primitive(PrimitiveShape shape, float size)
  : shape(shape), size(size)
{
  build();
}

std::string Primitive::getShapeName(PrimitiveShape shape)
{
  switch (shape) {
  case PrimitiveShape::Cube: return "Cube";
  case PrimitiveShape::Sphere: return "Sphère";
  case PrimitiveShape::Cylinder: return "Cylindre";
  default: return "Pyramide";
  }
}

PrimitiveShape Primitive::getShape() const
{
  return shape;
}

std::string Primitive::getTypeName() const
{
  return getShapeName(shape);
}

std::unique_ptr<SceneObject> Primitive::clone() const
{
  auto copy = std::make_unique<Primitive>(*this);
  copy->detachCaches();
  copy->selected = false;
  copy->name = name + " copie";
  copy->move(size * getScale().x * 1.2f, 0, 0);
  return copy;
}

void Primitive::drawShapeWireframe() const
{
  mesh.drawWireframe();
}

void Primitive::drawOriginal() const
{
  // variante "originale" : la couleur de remplissage avec la finition choisie
  resetMaterial();
  material.setDiffuseColor(getFillColor());
  material.setAmbientColor(getFillColor() * 0.3f);
  applyFinish(material, finish);
  if (material_preset > 0)
    applyMaterial(material, material_preset);   // materiau classique (7.2)

  material.begin();
  mesh.draw();
  material.end();
}

void Primitive::drawGeometry() const
{
  // maillage seul, sous le materiau choisi par la variante
  mesh.draw();
}

void Primitive::drawGeometryWireframe() const
{
  mesh.drawWireframe();
}

glm::mat4 Primitive::getLocalMatrix() const
{
  // la geometrie est deja centree a la bonne taille : aucune transformation locale
  return glm::mat4(1.0f);
}

void Primitive::getLocalBounds(glm::vec3& min, glm::vec3& max) const
{
  // toutes les formes tiennent dans le cube [-h, h]^3
  const float h = size / 2.0f;
  min = glm::vec3(-h);
  max = glm::vec3(h);
}

std::vector<glm::vec3> Primitive::collectTriangles(std::vector<ofFloatColor>* colors) const
{
  // les variantes voxel, low-poly et texture partent de ces triangles
  const std::vector<glm::vec3>& vertices = mesh.getVertices();
  if (colors)
    colors->assign(vertices.size(), ofFloatColor(getFillColor()));
  return vertices;
}

void Primitive::build()
{
  mesh.clear();
  mesh.setMode(OF_PRIMITIVE_TRIANGLES);

  const float h = size / 2.0f;
  switch (shape) {
  case PrimitiveShape::Cube: buildCube(h); break;
  case PrimitiveShape::Sphere: buildSphere(h); break;
  case PrimitiveShape::Cylinder: buildCylinder(h, h); break;
  case PrimitiveShape::Pyramid: buildPyramid(h); break;
  }
}

void Primitive::buildCube(float h)
{
  // 8 coins (+-h, +-h, +-h), 6 faces de 2 triangles = 12 triangles
  // chaque face a sa propre normale (aretes nettes)
  addFlatQuad({ -h, -h,  h }, {  h, -h,  h }, {  h,  h,  h }, { -h,  h,  h });   // avant  (+z)
  addFlatQuad({  h, -h, -h }, { -h, -h, -h }, { -h,  h, -h }, {  h,  h, -h });   // arriere (-z)
  addFlatQuad({  h, -h,  h }, {  h, -h, -h }, {  h,  h, -h }, {  h,  h,  h });   // droite (+x)
  addFlatQuad({ -h, -h, -h }, { -h, -h,  h }, { -h,  h,  h }, { -h,  h, -h });   // gauche (-x)
  addFlatQuad({ -h,  h,  h }, {  h,  h,  h }, {  h,  h, -h }, { -h,  h, -h });   // dessus (+y)
  addFlatQuad({ -h, -h, -h }, {  h, -h, -h }, {  h, -h,  h }, { -h, -h,  h });   // dessous (-y)
}

void Primitive::buildSphere(float r)
{
  // coordonnees spheriques : latitude phi dans [-90, 90], longitude theta dans [0, 360]
  // x = r cos(phi) cos(theta)   y = r sin(phi)   z = r cos(phi) sin(theta)
  // la normale d'un point de la sphere est sa position divisee par r
  auto point = [r](int i, int j) {
    const float phi = glm::radians(-90.0f + 180.0f * i / stacks);
    const float theta = glm::radians(360.0f * j / slices);
    return glm::vec3(std::cos(phi) * std::cos(theta), std::sin(phi), std::cos(phi) * std::sin(theta)) * r;
  };

  for (int i = 0; i < stacks; i++) {
    for (int j = 0; j < slices; j++) {
      // chaque case de la grille (phi, theta) devient 2 triangles
      const glm::vec3 p00 = point(i, j);
      const glm::vec3 p01 = point(i, j + 1);
      const glm::vec3 p10 = point(i + 1, j);
      const glm::vec3 p11 = point(i + 1, j + 1);
      for (const glm::vec3& p : { p00, p10, p11, p00, p11, p01 })
        addVertex(p, p / r);
    }
  }
}

void Primitive::buildCylinder(float r, float h)
{
  // cercle de rayon r : x = r cos(theta), z = r sin(theta), hauteur de -h a h
  auto rim = [r](int j, float y) {
    const float theta = glm::radians(360.0f * j / slices);
    return glm::vec3(r * std::cos(theta), y, r * std::sin(theta));
  };

  for (int j = 0; j < slices; j++) {
    const glm::vec3 b0 = rim(j, -h);
    const glm::vec3 b1 = rim(j + 1, -h);
    const glm::vec3 t0 = rim(j, h);
    const glm::vec3 t1 = rim(j + 1, h);

    // paroi : normale horizontale, vers l'exterieur (cos(theta), 0, sin(theta))
    const glm::vec3 n0 = glm::normalize(glm::vec3(b0.x, 0.0f, b0.z));
    const glm::vec3 n1 = glm::normalize(glm::vec3(b1.x, 0.0f, b1.z));
    addVertex(b0, n0); addVertex(t0, n0); addVertex(t1, n1);
    addVertex(b0, n0); addVertex(t1, n1); addVertex(b1, n1);

    // couvercles : eventail de triangles autour du centre
    addVertex({ 0.0f, h, 0.0f }, { 0, 1, 0 }); addVertex(t1, { 0, 1, 0 }); addVertex(t0, { 0, 1, 0 });
    addVertex({ 0.0f, -h, 0.0f }, { 0, -1, 0 }); addVertex(b0, { 0, -1, 0 }); addVertex(b1, { 0, -1, 0 });
  }
}

void Primitive::buildPyramid(float h)
{
  // base carree de cote 2h a y = -h, sommet en (0, h, 0) : 4 faces + base = 6 triangles
  const glm::vec3 apex(0.0f, h, 0.0f);
  const glm::vec3 b0(-h, -h, h);
  const glm::vec3 b1(h, -h, h);
  const glm::vec3 b2(h, -h, -h);
  const glm::vec3 b3(-h, -h, -h);

  addFlatTriangle(b0, b1, apex);   // avant
  addFlatTriangle(b1, b2, apex);   // droite
  addFlatTriangle(b2, b3, apex);   // arriere
  addFlatTriangle(b3, b0, apex);   // gauche
  addFlatQuad(b0, b3, b2, b1);     // base (normale vers le bas)
}

void Primitive::addFlatTriangle(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
{
  // normale de la face : n = (b - a) x (c - a), normalisee
  const glm::vec3 n = glm::normalize(glm::cross(b - a, c - a));
  addVertex(a, n);
  addVertex(b, n);
  addVertex(c, n);
}

void Primitive::addFlatQuad(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d)
{
  addFlatTriangle(a, b, c);
  addFlatTriangle(a, c, d);
}

void Primitive::addVertex(const glm::vec3& position, const glm::vec3& normal)
{
  mesh.addVertex(position);
  mesh.addNormal(normal);
}
