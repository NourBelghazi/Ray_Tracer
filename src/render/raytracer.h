#pragma once

#include "ofMain.h"
#include "scene/scene.h"

struct Ray
{
  glm::vec3 origin;
  glm::vec3 direction;
};

struct RayHit
{
  float t = std::numeric_limits<float>::max();
  glm::vec3 point;
  glm::vec3 normal;
  ofColor color;
  bool lit = true;
  const SceneObject * object = nullptr;
};

class RayTracer
{
public:

  glm::vec3 light_position = glm::vec3(150.0f, 200.0f, 250.0f);
  ofColor background = ofColor(30, 30, 34);

  void collect(const Scene & scene);
  bool trace(const Ray & ray, RayHit & hit) const;
  void render(const ofCamera & camera, int width, int height, ofPixels & pixels);
  size_t getTargetCount() const;

  static bool intersectSphere(const Ray & ray, const glm::vec3 & center, float radius, float & t, glm::vec3 & normal);
  static bool intersectPlane(const Ray & ray, const glm::vec3 & point, const glm::vec3 & plane_normal, float & t);
  static bool intersectBox(const Ray & ray, const glm::vec3 & low, const glm::vec3 & high, float & t, glm::vec3 & normal);
  static bool intersectCylinder(const Ray & ray, float radius, float half_height, float & t, glm::vec3 & normal);
  static bool intersectTriangle(const Ray & ray, const glm::vec3 & a, const glm::vec3 & b, const glm::vec3 & c, float & t, glm::vec3 & normal);

private:

  enum class Kind
  {
    Sphere,
    Box,
    Cylinder,
    Rectangle,
    Mesh
  };

  struct Target
  {
    Kind kind;
    const SceneObject * object = nullptr;
    glm::mat4 to_local;
    glm::mat3 normal_to_world;
    ofColor color;
    float size = 0.0f;
    glm::vec2 extent;
    glm::vec3 low;
    glm::vec3 high;
    std::vector<glm::vec3> triangles;
    const ofPixels * pixels = nullptr;
    glm::vec3 u_map;
    glm::vec3 v_map;
    glm::mat2 uv_rotation = glm::mat2(1.0f);
    glm::vec2 uv_offset = glm::vec2(0.0f);
    float tile = 1.0f;
    int wrap = 0;
  };

  std::vector<Target> targets;

  void addTarget(Kind kind, const SceneObject & object, const glm::mat4 & to_world);
  bool intersectTarget(const Target & target, const Ray & world_ray, float & t, glm::vec3 & normal, glm::vec3 & local_point) const;
  static ofColor sampleTexture(const Target & target, const glm::vec3 & local_point);
};
