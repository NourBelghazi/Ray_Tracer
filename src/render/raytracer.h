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
  float reflectivity = 0.0f;
  float transparency = 0.0f;   // verre (9.3) : part de la lumiere qui traverse la surface
  bool front_face = true;      // vrai si le rayon entre dans l'objet, faux s'il en sort
  const SceneObject * object = nullptr;
};

class RayTracer
{
public:

  glm::vec3 light_position = glm::vec3(150.0f, 200.0f, 250.0f);
  ofColor background = ofColor(30, 30, 34);
  int max_depth = 4;           // le verre demande au moins 2 rebonds : entree et sortie
  // ombrage (9.4) : rayons d'ombre vers la lumiere ; une lumiere de taille non nulle donne des ombres douces
  bool shadows = true;
  float light_radius = 30.0f;
  int shadow_samples = 16;
  bool floor_enabled = false;              // sol (plan y = 0) qui recoit les ombres
  ofColor floor_color = ofColor(150, 150, 160);
  float visibility(const glm::vec3 & point, const glm::vec3 & normal) const;
  float glass_ior = 1.5f;      // indice de refraction du verre (9.3), l'air vaut 1

  void collect(const Scene & scene);
  bool trace(const Ray & ray, RayHit & hit) const;
  ofColor shade(const Ray & ray, int depth) const;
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

  struct BvhNode
  {
    glm::vec3 low;
    glm::vec3 high;
    int left = -1;
    int right = -1;
    int first = 0;
    int count = 0;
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
    std::vector<BvhNode> nodes;
    std::vector<ofColor> triangle_colors;
    const ofPixels * pixels = nullptr;
    glm::vec3 u_map;
    glm::vec3 v_map;
    glm::mat2 uv_rotation = glm::mat2(1.0f);
    glm::vec2 uv_offset = glm::vec2(0.0f);
    float tile = 1.0f;
    int wrap = 0;
    float reflectivity = 0.0f;
    float transparency = 0.0f;
  };

  std::vector<Target> targets;

  void addTarget(Kind kind, const SceneObject & object, const glm::mat4 & to_world);
  bool intersectTarget(const Target & target, const Ray & world_ray, float & t, glm::vec3 & normal, glm::vec3 & local_point, int & triangle, bool & front_face) const;
  ofColor refract(const Ray & ray, const RayHit & hit, int depth) const;
  static ofColor sampleTexture(const Target & target, const glm::vec3 & local_point);
  static void buildBvh(Target & target);
  static int buildNode(Target & target, std::vector<int> & order, const std::vector<glm::vec3> & centers, int first, int count);
  static bool hitsBounds(const Ray & ray, const glm::vec3 & low, const glm::vec3 & high, float max_t);
};
