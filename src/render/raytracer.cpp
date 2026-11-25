#include "render/raytracer.h"
#include "scene/3d/primitive.h"
#include "scene/3d/texturedplane.h"
#include "scene/3d/parametriccurve.h"
#include <algorithm>
#include <cmath>

namespace
{
  const float epsilon = 1e-4f;
}

bool RayTracer::intersectSphere(const Ray & ray, const glm::vec3 & center, float radius, float & t, glm::vec3 & normal)
{
  const glm::vec3 oc = ray.origin - center;
  const float a = glm::dot(ray.direction, ray.direction);
  const float b = 2.0f * glm::dot(ray.direction, oc);
  const float c = glm::dot(oc, oc) - radius * radius;
  const float discriminant = b * b - 4.0f * a * c;
  if (discriminant < 0.0f)
    return false;

  const float root = std::sqrt(discriminant);
  float candidate = (-b - root) / (2.0f * a);
  if (candidate < epsilon)
    candidate = (-b + root) / (2.0f * a);
  if (candidate < epsilon)
    return false;

  t = candidate;
  normal = (ray.origin + t * ray.direction - center) / radius;
  return true;
}

bool RayTracer::intersectPlane(const Ray & ray, const glm::vec3 & point, const glm::vec3 & plane_normal, float & t)
{
  const float denominator = glm::dot(ray.direction, plane_normal);
  if (std::abs(denominator) < 1e-8f)
    return false;

  const float candidate = glm::dot(point - ray.origin, plane_normal) / denominator;
  if (candidate < epsilon)
    return false;

  t = candidate;
  return true;
}

bool RayTracer::intersectBox(const Ray & ray, const glm::vec3 & low, const glm::vec3 & high, float & t, glm::vec3 & normal)
{
  float t_near = -std::numeric_limits<float>::max();
  float t_far = std::numeric_limits<float>::max();
  int near_axis = 0;
  int far_axis = 0;

  for (int axis = 0; axis < 3; axis++) {
    if (std::abs(ray.direction[axis]) < 1e-8f) {
      if (ray.origin[axis] < low[axis] || ray.origin[axis] > high[axis])
        return false;
      continue;
    }
    float t1 = (low[axis] - ray.origin[axis]) / ray.direction[axis];
    float t2 = (high[axis] - ray.origin[axis]) / ray.direction[axis];
    if (t1 > t2)
      std::swap(t1, t2);
    if (t1 > t_near) {
      t_near = t1;
      near_axis = axis;
    }
    if (t2 < t_far) {
      t_far = t2;
      far_axis = axis;
    }
    if (t_near > t_far)
      return false;
  }

  int axis = near_axis;
  float candidate = t_near;
  if (candidate < epsilon) {
    candidate = t_far;
    axis = far_axis;
  }
  if (candidate < epsilon)
    return false;

  t = candidate;
  normal = glm::vec3(0.0f);
  const glm::vec3 hit = ray.origin + t * ray.direction;
  const float middle = (low[axis] + high[axis]) * 0.5f;
  normal[axis] = hit[axis] > middle ? 1.0f : -1.0f;
  return true;
}

bool RayTracer::intersectCylinder(const Ray & ray, float radius, float half_height, float & t, glm::vec3 & normal)
{
  bool found = false;
  float best = std::numeric_limits<float>::max();

  const float a = ray.direction.x * ray.direction.x + ray.direction.z * ray.direction.z;
  const float b = 2.0f * (ray.origin.x * ray.direction.x + ray.origin.z * ray.direction.z);
  const float c = ray.origin.x * ray.origin.x + ray.origin.z * ray.origin.z - radius * radius;
  const float discriminant = b * b - 4.0f * a * c;

  if (a > 1e-8f && discriminant >= 0.0f) {
    const float root = std::sqrt(discriminant);
    for (float candidate : { (-b - root) / (2.0f * a), (-b + root) / (2.0f * a) }) {
      if (candidate < epsilon || candidate >= best)
        continue;
      const glm::vec3 hit = ray.origin + candidate * ray.direction;
      if (std::abs(hit.y) <= half_height) {
        best = candidate;
        normal = glm::normalize(glm::vec3(hit.x, 0.0f, hit.z));
        found = true;
      }
    }
  }

  for (float side : { 1.0f, -1.0f }) {
    float candidate;
    const glm::vec3 cap_normal(0.0f, side, 0.0f);
    if (!intersectPlane(ray, glm::vec3(0.0f, side * half_height, 0.0f), cap_normal, candidate))
      continue;
    if (candidate >= best)
      continue;
    const glm::vec3 hit = ray.origin + candidate * ray.direction;
    if (hit.x * hit.x + hit.z * hit.z <= radius * radius) {
      best = candidate;
      normal = cap_normal;
      found = true;
    }
  }

  if (found)
    t = best;
  return found;
}

bool RayTracer::intersectTriangle(const Ray & ray, const glm::vec3 & a, const glm::vec3 & b, const glm::vec3 & c, float & t, glm::vec3 & normal)
{
  const glm::vec3 edge1 = b - a;
  const glm::vec3 edge2 = c - a;
  const glm::vec3 p = glm::cross(ray.direction, edge2);
  const float determinant = glm::dot(edge1, p);
  if (std::abs(determinant) < 1e-10f)
    return false;

  const float inverse = 1.0f / determinant;
  const glm::vec3 s = ray.origin - a;
  const float u = glm::dot(s, p) * inverse;
  if (u < 0.0f || u > 1.0f)
    return false;

  const glm::vec3 q = glm::cross(s, edge1);
  const float v = glm::dot(ray.direction, q) * inverse;
  if (v < 0.0f || u + v > 1.0f)
    return false;

  const float candidate = glm::dot(edge2, q) * inverse;
  if (candidate < epsilon)
    return false;

  t = candidate;
  normal = glm::normalize(glm::cross(edge1, edge2));
  return true;
}

void RayTracer::addTarget(Kind kind, const SceneObject & object, const glm::mat4 & to_world)
{
  Target target;
  target.kind = kind;
  target.object = &object;
  target.to_local = glm::inverse(to_world);
  target.normal_to_world = glm::transpose(glm::mat3(target.to_local));
  target.color = object.getFillColor();
  targets.push_back(target);
}

void RayTracer::collect(const Scene & scene)
{
  targets.clear();

  scene.forEachVisible([this](SceneObject & object, int depth) {
    const glm::mat4 world = object.getGlobalTransformMatrix();

    if (const Primitive * primitive = dynamic_cast<const Primitive *>(&object)) {
      glm::vec3 low;
      glm::vec3 high;
      primitive->getLocalBounds(low, high);
      const float h = high.x;
      switch (primitive->getShape()) {
      case PrimitiveShape::Sphere:
        addTarget(Kind::Sphere, object, world);
        targets.back().size = h;
        break;
      case PrimitiveShape::Cube:
        addTarget(Kind::Box, object, world);
        targets.back().low = low;
        targets.back().high = high;
        break;
      case PrimitiveShape::Cylinder:
        addTarget(Kind::Cylinder, object, world);
        targets.back().size = h;
        break;
      case PrimitiveShape::Pyramid:
        addTarget(Kind::Mesh, object, world);
        targets.back().triangles = primitive->collectTriangles();
        break;
      }
    } else if (const Model * model = dynamic_cast<const Model *>(&object)) {
      addTarget(Kind::Mesh, object, world * model->getLocalMatrix());
      targets.back().triangles = model->collectTriangles();
    } else if (const TexturedPlane * plane = dynamic_cast<const TexturedPlane *>(&object)) {
      addTarget(Kind::Rectangle, object, world);
      Target & target = targets.back();
      target.extent = glm::vec2(plane->width, plane->height) * 0.5f;
      target.color = ofColor(200);
      const int index = static_cast<int>(ofClamp(plane->texture_index, 0, static_cast<int>(plane->textures.size()) - 1));
      const std::vector<glm::vec3> & vertices = plane->plane.getMesh().getVertices();
      if (index >= 0 && plane->textures[index].isAllocated() && vertices.size() >= 3 && plane->base_uv.size() >= 3) {
        target.pixels = &plane->textures[index].getPixels();
        const glm::mat3 positions(
          glm::vec3(vertices[0].x, vertices[1].x, vertices[2].x),
          glm::vec3(vertices[0].y, vertices[1].y, vertices[2].y),
          glm::vec3(1.0f));
        const glm::mat3 inverse = glm::inverse(positions);
        target.u_map = inverse * glm::vec3(plane->base_uv[0].x, plane->base_uv[1].x, plane->base_uv[2].x);
        target.v_map = inverse * glm::vec3(plane->base_uv[0].y, plane->base_uv[1].y, plane->base_uv[2].y);
        const float time = ofGetElapsedTimef();
        target.uv_offset = plane->scroll * time;
        target.uv_offset -= glm::floor(target.uv_offset);
        const float angle = plane->spin * time;
        target.uv_rotation = glm::mat2(std::cos(angle), std::sin(angle), -std::sin(angle), std::cos(angle));
        target.tile = plane->tile;
        target.wrap = plane->wrap;
      }
    } else if (const ParametricCurve * curve = dynamic_cast<const ParametricCurve *>(&object)) {
      addTarget(Kind::Mesh, object, world);
      const ofMesh tube = ParametricCurve::buildTube(curve->sample(), curve->thickness);
      for (ofIndexType index : tube.getIndices())
        targets.back().triangles.push_back(tube.getVertex(index));
    }
  });

  for (Target & target : targets) {
    if (target.kind != Kind::Mesh || target.triangles.empty())
      continue;
    target.low = target.triangles.front();
    target.high = target.triangles.front();
    for (const glm::vec3 & p : target.triangles) {
      target.low = glm::min(target.low, p);
      target.high = glm::max(target.high, p);
    }
  }
}

bool RayTracer::intersectTarget(const Target & target, const Ray & world_ray, float & t, glm::vec3 & normal, glm::vec3 & local_point) const
{
  Ray ray;
  ray.origin = glm::vec3(target.to_local * glm::vec4(world_ray.origin, 1.0f));
  ray.direction = glm::vec3(target.to_local * glm::vec4(world_ray.direction, 0.0f));

  bool found = false;
  glm::vec3 local_normal;

  switch (target.kind) {
  case Kind::Sphere:
    found = intersectSphere(ray, glm::vec3(0.0f), target.size, t, local_normal);
    break;
  case Kind::Box:
    found = intersectBox(ray, target.low, target.high, t, local_normal);
    break;
  case Kind::Cylinder:
    found = intersectCylinder(ray, target.size, target.size, t, local_normal);
    break;
  case Kind::Rectangle:
    if (intersectPlane(ray, glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, 1.0f), t)) {
      const glm::vec3 hit = ray.origin + t * ray.direction;
      if (std::abs(hit.x) <= target.extent.x && std::abs(hit.y) <= target.extent.y) {
        local_normal = glm::vec3(0.0f, 0.0f, 1.0f);
        found = true;
      }
    }
    break;
  case Kind::Mesh: {
    float box_t;
    glm::vec3 box_normal;
    if (target.triangles.size() < 3 || !intersectBox(ray, target.low, target.high, box_t, box_normal))
      return false;
    float best = std::numeric_limits<float>::max();
    for (size_t i = 0; i + 2 < target.triangles.size(); i += 3) {
      float candidate;
      glm::vec3 candidate_normal;
      if (intersectTriangle(ray, target.triangles[i], target.triangles[i + 1], target.triangles[i + 2], candidate, candidate_normal)
        && candidate < best) {
        best = candidate;
        local_normal = candidate_normal;
        found = true;
      }
    }
    if (found)
      t = best;
    break;
  }
  }

  if (found) {
    local_point = ray.origin + t * ray.direction;
    normal = glm::normalize(target.normal_to_world * local_normal);
    if (glm::dot(normal, world_ray.direction) > 0.0f)
      normal = -normal;
  }
  return found;
}

ofColor RayTracer::sampleTexture(const Target & target, const glm::vec3 & local_point)
{
  const glm::vec2 base(
    target.u_map.x * local_point.x + target.u_map.y * local_point.y + target.u_map.z,
    target.v_map.x * local_point.x + target.v_map.y * local_point.y + target.v_map.z);
  glm::vec2 uv = target.uv_rotation * (base - glm::vec2(0.5f)) * target.tile + glm::vec2(0.5f) + target.uv_offset;

  for (int k = 0; k < 2; k++) {
    if (target.wrap == 1) {
      uv[k] = ofClamp(uv[k], 0.0f, 1.0f);
    } else if (target.wrap == 2) {
      const float m = uv[k] - 2.0f * std::floor(uv[k] * 0.5f);
      uv[k] = m > 1.0f ? 2.0f - m : m;
    } else {
      uv[k] -= std::floor(uv[k]);
    }
  }

  const int width = static_cast<int>(target.pixels->getWidth());
  const int height = static_cast<int>(target.pixels->getHeight());
  const int x = std::min(width - 1, std::max(0, static_cast<int>(uv.x * width)));
  const int y = std::min(height - 1, std::max(0, static_cast<int>(uv.y * height)));
  return target.pixels->getColor(x, y);
}

bool RayTracer::trace(const Ray & ray, RayHit & hit) const
{
  bool found = false;
  for (const Target & target : targets) {
    float t;
    glm::vec3 normal;
    glm::vec3 local_point;
    if (intersectTarget(target, ray, t, normal, local_point) && t < hit.t) {
      hit.t = t;
      hit.point = ray.origin + t * ray.direction;
      hit.normal = normal;
      hit.object = target.object;
      if (target.pixels) {
        hit.color = sampleTexture(target, local_point);
        hit.lit = false;
      } else {
        hit.color = target.color;
        hit.lit = true;
      }
      found = true;
    }
  }
  return found;
}

size_t RayTracer::getTargetCount() const
{
  return targets.size();
}

void RayTracer::render(const ofCamera & camera, int width, int height, ofPixels & pixels)
{
  pixels.allocate(width, height, OF_PIXELS_RGB);
  const float screen_width = static_cast<float>(ofGetWidth());
  const float screen_height = static_cast<float>(ofGetHeight());

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      const float sx = (x + 0.5f) / width * screen_width;
      const float sy = (y + 0.5f) / height * screen_height;
      const glm::vec3 near_point = camera.screenToWorld(glm::vec3(sx, sy, -1.0f));
      const glm::vec3 far_point = camera.screenToWorld(glm::vec3(sx, sy, 1.0f));

      Ray ray;
      ray.origin = near_point;
      ray.direction = glm::normalize(far_point - near_point);

      RayHit hit;
      ofColor color = background;
      if (trace(ray, hit)) {
        const glm::vec3 to_light = glm::normalize(light_position - hit.point);
        const float diffuse = std::max(0.0f, glm::dot(hit.normal, to_light));
        const float intensity = hit.lit ? 0.2f + 0.8f * diffuse : 1.0f;
        color = ofColor(hit.color.r * intensity, hit.color.g * intensity, hit.color.b * intensity);
      }
      pixels.setColor(x, y, color);
    }
  }
}
