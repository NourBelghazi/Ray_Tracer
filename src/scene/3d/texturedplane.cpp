#include "scene/3d/texturedplane.h"
#include <algorithm>
#include <cmath>

void TexturedPlane::setup(const std::string & texture_file)
{
  ofDisableArbTex();

  const std::string files[3] = { texture_file, "plane_checker.png", "plane_spiral.png" };
  textures.resize(5);
  for (int i = 0; i < 3; i++)
    textures[i].load(files[i]);
  rebuildProcedural();

  plane.set(width, height, 2, 2);
  plane.setPosition(0, 0, 0);

  base_uv = plane.getMesh().getTexCoords();
}

void TexturedPlane::rebuildProcedural() const
{
  if (textures.size() < 5)
    textures.resize(5);
  buildNoise();
  buildBricks();
}

void TexturedPlane::buildNoise() const
{
  const int res = 128;
  ofPixels pix;
  pix.allocate(res, res, OF_IMAGE_COLOR);
  const int octaves = 1 + static_cast<int>(noise_detail * 5.0f);
  for (int j = 0; j < res; j++) {
    for (int i = 0; i < res; i++) {
      const float x = static_cast<float>(i) / res;
      const float y = static_cast<float>(j) / res;
      float total = 0.0f, amp = 1.0f, freq = 4.0f, norm = 0.0f;
      for (int o = 0; o < octaves; o++) {
        total += amp * ofNoise(x * freq, y * freq);
        norm += amp;
        amp *= 0.5f;
        freq *= 2.0f;
      }
      const float n = norm > 0.0f ? total / norm : 0.0f;
      const float k = 0.15f + 0.85f * n;
      ofColor c;
      c.r = static_cast<unsigned char>(noise_color.r * k);
      c.g = static_cast<unsigned char>(noise_color.g * k);
      c.b = static_cast<unsigned char>(noise_color.b * k);
      pix.setColor(i, j, c);
    }
  }
  textures[3].setFromPixels(pix);
}

void TexturedPlane::buildBricks() const
{
  const int res = 256;
  ofPixels pix;
  pix.allocate(res, res, OF_IMAGE_COLOR);
  const ofColor mortar(
    static_cast<unsigned char>(brick_color.r * 0.35f),
    static_cast<unsigned char>(brick_color.g * 0.35f),
    static_cast<unsigned char>(brick_color.b * 0.35f));
  const float bw = ofLerp(28.0f, 96.0f, brick_scale);
  const float bh = bw * 0.5f;
  const float m = std::max(2.0f, bw * 0.08f);
  for (int j = 0; j < res; j++) {
    for (int i = 0; i < res; i++) {
      const int row = static_cast<int>(std::floor(j / bh));
      const float offset = (row % 2) ? bw * 0.5f : 0.0f;
      const float lx = std::fmod(static_cast<float>(i) + offset, bw);
      const float ly = std::fmod(static_cast<float>(j), bh);
      const bool is_mortar = (lx < m) || (ly < m);
      pix.setColor(i, j, is_mortar ? mortar : brick_color);
    }
  }
  textures[4].setFromPixels(pix);
}

std::string TexturedPlane::getTypeName() const
{
  return "Plan texturé";
}

int TexturedPlane::wrapMode() const
{
  switch (wrap) {
  case 1: return GL_CLAMP_TO_EDGE;
  case 2: return GL_MIRRORED_REPEAT;
  default: return GL_REPEAT;
  }
}

int TexturedPlane::filterMode() const
{
  return filter == 0 ? GL_NEAREST : GL_LINEAR;
}

void TexturedPlane::applyTexCoords() const
{
  const float t = ofGetElapsedTimef();
  glm::vec2 offset = scroll * t;
  offset -= glm::floor(offset);
  const float angle = spin * t;
  const float c = std::cos(angle);
  const float s = std::sin(angle);
  const glm::mat2 rot(c, s, -s, c);
  ofMesh & mesh = plane.getMesh();
  for (size_t i = 0; i < base_uv.size(); i++) {
    const glm::vec2 p = rot * (base_uv[i] - glm::vec2(0.5f));
    mesh.setTexCoord(static_cast<ofIndexType>(i), p * tile + glm::vec2(0.5f) + offset);
  }
}

void TexturedPlane::customDraw(const ofBaseRenderer * renderer) const
{
  if (textures.empty())
    return;
  const int index = ofClamp(texture_index, 0, static_cast<int>(textures.size()) - 1);
  if (!textures[index].isAllocated())
    return;

  applyTexCoords();

  ofTexture & tex = textures[index].getTexture();
  tex.setTextureWrap(wrapMode(), wrapMode());
  tex.setTextureMinMagFilter(filterMode(), filterMode());

  ofPushStyle();
  ofDisableLighting();
  ofSetColor(255);
  tex.bind();
  plane.getMesh().draw();
  tex.unbind();
  ofEnableLighting();
  ofPopStyle();
}

void TexturedPlane::drawForPicking() const
{
  ofPushMatrix();
  ofMultMatrix(getGlobalTransformMatrix());
  plane.getMesh().draw();
  ofPopMatrix();
}

void TexturedPlane::drawSelection() const
{
  ofPushMatrix();
  ofMultMatrix(getGlobalTransformMatrix());
  ofPushStyle();
  ofSetColor(0, 170, 255);
  glEnable(GL_POLYGON_OFFSET_LINE);
  glPolygonOffset(-1.0f, -1.0f);
  plane.getMesh().drawWireframe();
  glDisable(GL_POLYGON_OFFSET_LINE);
  ofPopStyle();
  ofPopMatrix();
}

bool TexturedPlane::isInside(const ofRectangle & area) const
{
  if (!camera)
    return false;

  const glm::mat4 matrix = getGlobalTransformMatrix();
  const float hx = width / 2.0f;
  const float hy = height / 2.0f;
  const glm::vec3 corners[4] = {
    { -hx, -hy, 0.0f }, { hx, -hy, 0.0f }, { hx, hy, 0.0f }, { -hx, hy, 0.0f } };

  for (const glm::vec3 & corner : corners) {
    const glm::vec3 world = glm::vec3(matrix * glm::vec4(corner, 1.0f));
    const glm::vec3 screen = camera->worldToScreen(world);
    if (area.inside(screen.x, screen.y))
      return true;
  }
  return false;
}

std::unique_ptr<SceneObject> TexturedPlane::clone() const
{
  auto copy = std::make_unique<TexturedPlane>();
  copy->tile = tile;
  copy->scroll = scroll;
  copy->wrap = wrap;
  copy->filter = filter;
  copy->texture_index = texture_index;
  copy->spin = spin;
  copy->noise_detail = noise_detail;
  copy->noise_color = noise_color;
  copy->brick_scale = brick_scale;
  copy->brick_color = brick_color;
  copy->camera = camera;
  copy->width = width;
  copy->height = height;
  copy->textures = textures;
  copy->plane.set(width, height, 2, 2);
  copy->base_uv = base_uv;
  copy->selected = false;
  copy->name = name + " copie";
  copy->setPosition(getPosition() + glm::vec3(width * 0.3f, 0.0f, 0.0f));
  return copy;
}
