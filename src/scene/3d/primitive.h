// Primitives geometriques 3D (critere 4.2) : cube, sphere, cylindre, pyramide.
// La geometrie (sommets, normales, triangles) est calculee par le programme,
// sans aucun fichier externe. Une primitive est une sorte de Model :
// elle a donc les memes variantes (4.4), modes de couleur et finitions.

#pragma once

#include "ofMain.h"
#include "scene/3d/model.h"

enum class PrimitiveShape
{
  Cube,
  Sphere,
  Cylinder,
  Pyramid
};

class Primitive : public Model
{
public:

  friend class RayTracer;

  explicit Primitive(PrimitiveShape shape, float size = 40.0f);

  static std::string getShapeName(PrimitiveShape shape);
  PrimitiveShape getShape() const;

  std::string getTypeName() const override;
  std::unique_ptr<SceneObject> clone() const override;
  void drawShapeWireframe() const;

protected:

  void drawOriginal() const override;
  void drawGeometry() const override;
  void drawGeometryWireframe() const override;
  glm::mat4 getLocalMatrix() const override;
  void getLocalBounds(glm::vec3& min, glm::vec3& max) const override;
  std::vector<glm::vec3> collectTriangles(std::vector<ofFloatColor>* colors = nullptr) const override;

private:

  static constexpr int slices = 24;   // decoupage autour de l'axe vertical
  static constexpr int stacks = 16;   // decoupage de la sphere en latitude

  PrimitiveShape shape;
  float size;
  ofVboMesh mesh;

  void build();
  void buildCube(float h);
  void buildSphere(float r);
  void buildCylinder(float r, float h);
  void buildPyramid(float h);

  void addFlatTriangle(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c);
  void addFlatQuad(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d);
  void addVertex(const glm::vec3& position, const glm::vec3& normal);
};
