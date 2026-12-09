#include "render/raytracer.h"
#include "scene/3d/primitive.h"
#include "scene/3d/texturedplane.h"
#include "scene/3d/parametriccurve.h"
#include "scene/3d/beziersurface.h"
#include "scene/3d/triangulation.h"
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
      if (primitive->material_preset > 0)
        targets.back().color = Model::getMaterialColor(primitive->material_preset);
      if (primitive->finish == 3)
        targets.back().reflectivity = 0.85f;
      else if (primitive->finish == 4)
        targets.back().transparency = 0.92f;
    } else if (const Model * model = dynamic_cast<const Model *>(&object)) {
      if (model->mirror_mesh >= 0) {
        for (unsigned int m = 0; m < model->model->getNumMeshes(); m++) {
          addTarget(Kind::Mesh, object, world * model->getLocalMatrix());
          targets.back().triangles = model->collectMeshTriangles(m);
          if (static_cast<int>(m) == model->mirror_mesh)
            targets.back().reflectivity = 0.9f;
        }
      } else {
        addTarget(Kind::Mesh, object, world * model->getLocalMatrix());
        Target & target = targets.back();
        std::vector<ofFloatColor> colors;
        target.triangles = model->collectTriangles(&colors);
        if (model->material_preset > 0)
          target.color = Model::getMaterialColor(model->material_preset);   // materiau (7.2)
        else if (model->color_mode != 2 && colors.size() == target.triangles.size()) {
          const ofFloatColor fill = model->getFillColor();
          for (size_t i = 0; i + 2 < colors.size(); i += 3) {
            ofFloatColor color = (colors[i] + colors[i + 1] + colors[i + 2]) / 3.0f;
            if (model->color_mode == 1)
              color *= fill;
            target.triangle_colors.push_back(ofColor(color));
          }
        }
      }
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
    } else if (const BezierSurface * surface = dynamic_cast<const BezierSurface *>(&object)) {
      addTarget(Kind::Mesh, object, world);
      const ofMesh mesh = surface->buildMesh();
      for (ofIndexType index : mesh.getIndices())
        targets.back().triangles.push_back(mesh.getVertex(index));
    } else if (const Triangulation * triangulation = dynamic_cast<const Triangulation *>(&object)) {
      addTarget(Kind::Mesh, object, world);
      for (const std::array<int, 3> & triangle : triangulation->triangles)
        for (int corner : triangle)
          targets.back().triangles.push_back(triangulation->points[corner]);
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
    buildBvh(target);
  }
}

void RayTracer::buildBvh(Target & target)
{
  target.nodes.clear();
  const int count = static_cast<int>(target.triangles.size() / 3);
  if (count == 0)
    return;

  std::vector<int> order(count);
  std::vector<glm::vec3> centers(count);
  for (int i = 0; i < count; i++) {
    order[i] = i;
    centers[i] = (target.triangles[i * 3] + target.triangles[i * 3 + 1] + target.triangles[i * 3 + 2]) / 3.0f;
  }

  buildNode(target, order, centers, 0, count);

  std::vector<glm::vec3> sorted;
  sorted.reserve(count * 3);
  for (int i = 0; i < count; i++)
    for (int k = 0; k < 3; k++)
      sorted.push_back(target.triangles[order[i] * 3 + k]);
  target.triangles = sorted;

  if (static_cast<int>(target.triangle_colors.size()) == count) {
    std::vector<ofColor> sorted_colors;
    sorted_colors.reserve(count);
    for (int i = 0; i < count; i++)
      sorted_colors.push_back(target.triangle_colors[order[i]]);
    target.triangle_colors = sorted_colors;
  }
}

int RayTracer::buildNode(Target & target, std::vector<int> & order, const std::vector<glm::vec3> & centers, int first, int count)
{
  const int index = static_cast<int>(target.nodes.size());
  target.nodes.push_back(BvhNode());

  glm::vec3 low = target.triangles[order[first] * 3];
  glm::vec3 high = low;
  glm::vec3 center_low = centers[order[first]];
  glm::vec3 center_high = center_low;
  for (int i = first; i < first + count; i++) {
    for (int k = 0; k < 3; k++) {
      low = glm::min(low, target.triangles[order[i] * 3 + k]);
      high = glm::max(high, target.triangles[order[i] * 3 + k]);
    }
    center_low = glm::min(center_low, centers[order[i]]);
    center_high = glm::max(center_high, centers[order[i]]);
  }
  target.nodes[index].low = low;
  target.nodes[index].high = high;

  if (count <= 4) {
    target.nodes[index].first = first;
    target.nodes[index].count = count;
    return index;
  }

  const glm::vec3 size = center_high - center_low;
  int axis = 0;
  if (size.y > size[axis])
    axis = 1;
  if (size.z > size[axis])
    axis = 2;

  const int half = count / 2;
  std::nth_element(order.begin() + first, order.begin() + first + half, order.begin() + first + count,
    [&centers, axis](int a, int b) { return centers[a][axis] < centers[b][axis]; });

  const int left = buildNode(target, order, centers, first, half);
  const int right = buildNode(target, order, centers, first + half, count - half);
  target.nodes[index].left = left;
  target.nodes[index].right = right;
  return index;
}

bool RayTracer::hitsBounds(const Ray & ray, const glm::vec3 & low, const glm::vec3 & high, float max_t)
{
  float t_near = 0.0f;
  float t_far = max_t;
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
    t_near = std::max(t_near, t1);
    t_far = std::min(t_far, t2);
    if (t_near > t_far)
      return false;
  }
  return true;
}

bool RayTracer::intersectTarget(const Target & target, const Ray & world_ray, float & t, glm::vec3 & normal, glm::vec3 & local_point, int & triangle, bool & front_face) const
{
  triangle = -1;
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
    if (target.nodes.empty())
      return false;
    float best = std::numeric_limits<float>::max();
    int pending[64];
    int stack_size = 0;
    pending[stack_size++] = 0;
    while (stack_size > 0) {
      const BvhNode & node = target.nodes[pending[--stack_size]];
      if (!hitsBounds(ray, node.low, node.high, best))
        continue;
      if (node.left < 0) {
        for (int k = node.first; k < node.first + node.count; k++) {
          float candidate;
          glm::vec3 candidate_normal;
          if (intersectTriangle(ray, target.triangles[k * 3], target.triangles[k * 3 + 1], target.triangles[k * 3 + 2], candidate, candidate_normal)
            && candidate < best) {
            best = candidate;
            local_normal = candidate_normal;
            triangle = k;
            found = true;
          }
        }
      } else if (stack_size + 2 <= 64) {
        pending[stack_size++] = node.left;
        pending[stack_size++] = node.right;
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
    // la normale exterieure fait face au rayon quand il entre dans l'objet (utile pour la refraction)
    front_face = glm::dot(normal, world_ray.direction) <= 0.0f;
    if (!front_face)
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
    int triangle;
    bool front_face;
    if (intersectTarget(target, ray, t, normal, local_point, triangle, front_face) && t < hit.t) {
      hit.t = t;
      hit.point = ray.origin + t * ray.direction;
      hit.normal = normal;
      hit.object = target.object;
      hit.reflectivity = target.reflectivity;
      hit.transparency = target.transparency;
      hit.front_face = front_face;
      if (target.pixels) {
        hit.color = sampleTexture(target, local_point);
        hit.lit = false;
      } else if (triangle >= 0 && triangle < static_cast<int>(target.triangle_colors.size())) {
        hit.color = target.triangle_colors[triangle];
        hit.lit = true;
      } else {
        hit.color = target.color;
        hit.lit = true;
      }
      found = true;
    }
  }

  // sol (9.4) : plan y = 0 en damier, pour recevoir les ombres
  float t;
  if (floor_enabled && intersectPlane(ray, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), t) && t < hit.t) {
    hit.t = t;
    hit.point = ray.origin + t * ray.direction;
    hit.normal = ray.direction.y < 0.0f ? glm::vec3(0.0f, 1.0f, 0.0f) : glm::vec3(0.0f, -1.0f, 0.0f);
    hit.object = nullptr;
    hit.reflectivity = 0.0f;
    hit.transparency = 0.0f;
    hit.front_face = true;
    const bool dark = (static_cast<int>(std::floor(hit.point.x / 40.0f)) + static_cast<int>(std::floor(hit.point.z / 40.0f))) & 1;
    hit.color = dark ? floor_color * 0.8f : floor_color;
    hit.lit = true;
    found = true;
  }
  return found;
}

float RayTracer::visibility(const glm::vec3 & point, const glm::vec3 & normal) const
{
  // fraction de la lumiere visible depuis le point (1 : eclaire, 0 : ombre complete).
  // La lumiere est un disque de rayon light_radius, face au point : chaque echantillon
  // lance un rayon d'ombre vers un point du disque. Un rayon bloque avant d'atteindre
  // la lumiere ne compte pas ; les objets en verre laissent passer une partie de la lumiere.
  if (!shadows)
    return 1.0f;

  const glm::vec3 origin = point + normal * 0.05f;
  const glm::vec3 axis = glm::normalize(light_position - origin);
  const glm::vec3 helper = std::abs(axis.y) < 0.9f ? glm::vec3(0.0f, 1.0f, 0.0f) : glm::vec3(1.0f, 0.0f, 0.0f);
  const glm::vec3 u = glm::normalize(glm::cross(axis, helper));
  const glm::vec3 v = glm::cross(axis, u);

  const int samples = light_radius > 0.0f ? std::max(1, shadow_samples) : 1;
  // rotation pseudo-aleatoire du motif d'echantillons pour chaque point : du bruit fin plutot que des bandes
  const float jitter = glm::fract(std::sin(glm::dot(point, glm::vec3(12.9898f, 78.233f, 37.719f))) * 43758.5453f) * TWO_PI;
  const float golden_angle = 2.39996323f;

  float lit = 0.0f;
  for (int i = 0; i < samples; i++) {
    glm::vec3 target = light_position;
    if (samples > 1) {
      const float r = light_radius * std::sqrt((i + 0.5f) / samples);   // repartition uniforme sur le disque
      const float angle = jitter + i * golden_angle;
      target += u * (r * std::cos(angle)) + v * (r * std::sin(angle));
    }
    Ray shadow_ray;
    shadow_ray.origin = origin;
    const glm::vec3 to_target = target - origin;
    const float distance = glm::length(to_target);
    shadow_ray.direction = to_target / distance;

    RayHit blocker;
    blocker.t = distance;   // seuls les objets entre le point et la lumiere comptent
    if (!trace(shadow_ray, blocker) || blocker.t >= distance)
      lit += 1.0f;
    else if (blocker.transparency > 0.0f)
      lit += 0.6f * blocker.transparency;
  }
  return lit / samples;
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

      pixels.setColor(x, y, shade(ray, 0));
    }
  }
}

ofColor RayTracer::shade(const Ray & ray, int depth) const
{
  RayHit hit;
  if (!trace(ray, hit))
    return background;

  const glm::vec3 to_light = glm::normalize(light_position - hit.point);
  const float diffuse = std::max(0.0f, glm::dot(hit.normal, to_light));
  // ombrage (9.4) : la part diffuse est multipliee par la fraction visible de la lumiere ;
  // les surfaces non eclairees (images) sont seulement assombries dans l'ombre
  const float shadow = (diffuse > 0.0f || !hit.lit) ? visibility(hit.point, hit.normal) : 0.0f;
  const float intensity = hit.lit ? 0.2f + 0.8f * diffuse * shadow : 0.4f + 0.6f * shadow;
  ofColor color(hit.color.r * intensity, hit.color.g * intensity, hit.color.b * intensity);

  if (hit.reflectivity > 0.0f && depth < max_depth) {
    Ray bounce;
    bounce.direction = glm::normalize(glm::reflect(ray.direction, hit.normal));
    bounce.origin = hit.point + hit.normal * 0.05f;
    const ofColor reflected = shade(bounce, depth + 1);
    color = color.getLerped(reflected, hit.reflectivity);
  }

  if (hit.transparency > 0.0f && depth < max_depth) {
    // le verre est legerement teinte par sa couleur : 70 % blanc, 30 % couleur de l'objet
    const ofColor through = refract(ray, hit, depth);
    const glm::vec3 tint = glm::mix(glm::vec3(1.0f), glm::vec3(hit.color.r, hit.color.g, hit.color.b) / 255.0f, 0.3f);
    ofColor glass(through.r * tint.r, through.g * tint.g, through.b * tint.b);

    // petit reflet speculaire (Blinn-Phong) pour qu'on devine la surface du verre
    if (hit.front_face) {
      const glm::vec3 half_vector = glm::normalize(to_light - ray.direction);
      const float specular = std::pow(std::max(0.0f, glm::dot(hit.normal, half_vector)), 80.0f);
      glass = ofColor(
        std::min(255.0f, glass.r + 255.0f * specular),
        std::min(255.0f, glass.g + 255.0f * specular),
        std::min(255.0f, glass.b + 255.0f * specular));
    }
    color = color.getLerped(glass, hit.transparency);
  }
  return color;
}

ofColor RayTracer::refract(const Ray & ray, const RayHit & hit, int depth) const
{
  // rapport des indices n1 / n2 : de l'air (1) vers le verre en entrant, du verre vers l'air en sortant
  const float eta = hit.front_face ? 1.0f / glass_ior : glass_ior;
  const glm::vec3 & n = hit.normal;   // toujours tournee vers le rayon incident
  const float cos_i = std::min(1.0f, -glm::dot(ray.direction, n));
  const float sin2_t = eta * eta * (1.0f - cos_i * cos_i);   // loi de Snell : sin t = eta sin i

  Ray mirror_ray;
  mirror_ray.direction = glm::normalize(glm::reflect(ray.direction, n));
  mirror_ray.origin = hit.point + n * 0.05f;

  // reflexion totale interne : au-dela de l'angle critique, aucune lumiere ne traverse
  if (sin2_t > 1.0f)
    return shade(mirror_ray, depth + 1);

  const float cos_t = std::sqrt(1.0f - sin2_t);
  Ray refracted_ray;
  refracted_ray.direction = glm::normalize(eta * ray.direction + (eta * cos_i - cos_t) * n);
  refracted_ray.origin = hit.point - n * 0.05f;   // on repart de l'autre cote de la surface
  const ofColor transmitted = shade(refracted_ray, depth + 1);

  // Fresnel (approximation de Schlick), avec l'angle du cote de l'air
  const float r0 = std::pow((1.0f - glass_ior) / (1.0f + glass_ior), 2.0f);
  const float cos_air = hit.front_face ? cos_i : cos_t;
  const float fresnel = r0 + (1.0f - r0) * std::pow(1.0f - cos_air, 5.0f);

  // les reflets faibles en profondeur coutent cher et se voient a peine
  if (depth >= 2 && fresnel < 0.1f)
    return transmitted;

  const ofColor reflected = shade(mirror_ray, depth + 1);
  return transmitted.getLerped(reflected, fresnel);
}
