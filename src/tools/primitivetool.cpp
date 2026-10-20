#include "tools/primitivetool.h"
#include "app/undoredoactions.h"

void PrimitiveTool::setup(Scene* scene, Interface* gui, History* history)
{
  this->scene = scene;
  this->gui = gui;
  this->history = history;
}

std::string PrimitiveTool::getName() const
{
  return "formes 3D (B)";
}

std::string PrimitiveTool::getUsageHint() const
{
  return "glisser sur le sol : dessiner " + Primitive::getShapeName(shape)
    + "   clic : forme suivante (cube, pyramide, sphere, cylindre)";
}

CursorType PrimitiveTool::getCursor(int x, int y) const
{
  return CursorType::Crosshair;
}

void PrimitiveTool::mousePressed(int x, int y, int button)
{
  if (button != OF_MOUSE_BUTTON_LEFT)
    return;

  dragging = true;
  press_x = x;
  press_y = y;
  has_start = groundPointAt(x, y, start_point);
  current_point = start_point;
}

void PrimitiveTool::mouseDragged(int x, int y, int button)
{
  if (!dragging)
    return;

  glm::vec3 point;
  if (groundPointAt(x, y, point))
    current_point = point;
}

void PrimitiveTool::mouseReleased(int x, int y, int button)
{
  if (button != OF_MOUSE_BUTTON_LEFT || !dragging)
    return;
  dragging = false;

  // clic sans glisser : on change de forme
  const bool is_click = std::abs(x - press_x) < 4 && std::abs(y - press_y) < 4;
  if (is_click) {
    nextShape();
    return;
  }

  if (has_start)
    createPrimitive();
}

void PrimitiveTool::drawOverlay()
{
  if (dragging && has_start)
    drawPreview();

  // petite icone de la forme courante pres du curseur
  drawShapeIcon(ofGetMouseX() + 16.0f, ofGetMouseY() + 16.0f);
}

bool PrimitiveTool::groundPointAt(int x, int y, glm::vec3& point) const
{
  // intersection rayon-plan : rayon p(t) = p0 + t (p1 - p0) sous la souris,
  // sol = plan y = 0  =>  t = -p0.y / (p1.y - p0.y)
  const ofCamera& camera = scene->camera;
  const glm::vec3 p0 = camera.screenToWorld(glm::vec3(x, y, -1.0f));   // plan avant
  const glm::vec3 p1 = camera.screenToWorld(glm::vec3(x, y, 1.0f));    // plan arriere
  const glm::vec3 direction = p1 - p0;

  // camera a l'horizontale : le rayon ne touche jamais le sol
  if (std::abs(direction.y) < 1e-6f)
    return false;

  const float t = -p0.y / direction.y;
  if (t < 0.0f || t > 1.0f)
    return false;

  point = p0 + t * direction;
  return true;
}

void PrimitiveTool::footprint(glm::vec3& center, float& size) const
{
  // carre de cote max(|dx|, |dz|) a partir du coin de depart, dans le sens du glissement
  const glm::vec3 delta = current_point - start_point;
  size = std::max(std::abs(delta.x), std::abs(delta.z));
  const float sx = delta.x >= 0.0f ? 1.0f : -1.0f;
  const float sz = delta.z >= 0.0f ? 1.0f : -1.0f;
  center = glm::vec3(start_point.x + sx * size / 2.0f, size / 2.0f, start_point.z + sz * size / 2.0f);
}

void PrimitiveTool::nextShape()
{
  // ordre : cube -> pyramide -> sphere -> cylindre -> cube
  switch (shape) {
  case PrimitiveShape::Cube: shape = PrimitiveShape::Pyramid; break;
  case PrimitiveShape::Pyramid: shape = PrimitiveShape::Sphere; break;
  case PrimitiveShape::Sphere: shape = PrimitiveShape::Cylinder; break;
  default: shape = PrimitiveShape::Cube; break;
  }
}

void PrimitiveTool::createPrimitive()
{
  glm::vec3 center;
  float size = 0.0f;
  footprint(center, size);
  if (size < min_size)
    return;

  auto primitive = std::make_unique<Primitive>(shape, size);
  primitive->camera = &scene->camera;
  primitive->setFillColor(gui->fill_color.get());
  primitive->finish = 1;   // satine par defaut ; modifiable dans l'inspecteur
  primitive->setPosition(center);   // posee sur le sol : centre a y = cote / 2

  scene->clearSelection();
  SceneObject* added = scene->add(std::move(primitive));
  added->selected = true;
  history->push(std::make_unique<AddAction>(added));
}

void PrimitiveTool::drawPreview() const
{
  // apercu en fil de fer pendant le glissement
  glm::vec3 center;
  float size = 0.0f;
  footprint(center, size);
  if (size < min_size)
    return;

  // la vraie forme (cube, pyramide, sphere ou cylindre) en fil de fer
  const Primitive preview(shape, size);
  scene->camera.begin();
  ofPushStyle();
  ofPushMatrix();
  ofTranslate(center);
  ofSetColor(0, 170, 255);
  preview.drawShapeWireframe();
  ofPopMatrix();
  ofPopStyle();
  scene->camera.end();
}

void PrimitiveTool::drawShapeIcon(float x, float y) const
{
  const float s = icon_size;
  ofPushStyle();
  ofNoFill();
  ofSetLineWidth(1.5f);
  ofSetColor(255);

  switch (shape) {
  case PrimitiveShape::Cube:
    ofDrawRectangle(x, y, s, s);
    break;
  case PrimitiveShape::Pyramid:
    ofDrawTriangle(x, y + s, x + s, y + s, x + s / 2.0f, y);
    break;
  case PrimitiveShape::Sphere:
    ofDrawCircle(x + s / 2.0f, y + s / 2.0f, s / 2.0f);
    break;
  case PrimitiveShape::Cylinder:
    ofDrawEllipse(x + s / 2.0f, y + 2.0f, s, 4.0f);
    ofDrawLine(x, y + 2.0f, x, y + s - 2.0f);
    ofDrawLine(x + s, y + 2.0f, x + s, y + s - 2.0f);
    ofDrawEllipse(x + s / 2.0f, y + s - 2.0f, s, 4.0f);
    break;
  }
  ofPopStyle();
}
