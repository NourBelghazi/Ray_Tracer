// Outil Formes 2D : de la position de depart (x0, y0) et d'arrivee (x1, y1), avec d = (x1 - x0, y1 - y0) :
//   carre et cercle : cote s = max(|dx|, |dy|), place dans le sens du glissement
//   autres formes   : coin (min(x0, x1), min(y0, y1)) et taille (|dx|, |dy|)
//   ligne montante  : dx et dy de signes opposes
//   point           : disque de diametre max(6, 3 x epaisseur), centre au point de depart
// Une forme trop petite (moins de 3 pixels) n'est pas creee.
// La forme creee est ajoutee a la scene, selectionnee, et peut etre annulee.

#include "tools/vectortool.h"
#include "app/undoredoactions.h"

void VectorTool::setup(Scene* scene, Interface* gui, History* history)
{
  this->scene = scene;
  this->gui = gui;
  this->history = history;
}

std::string VectorTool::getName() const
{
  return "Formes 2D (2)";
}

std::string VectorTool::getUsageHint() const
{
  if (type == VectorType::Point)
    return "Glisser : poser un point   Clic : forme suivante   Couleur et épaisseur : section Dessin 2D";
  return "Glisser : dessiner (" + VectorShape::typeName(type)
    + ")   Clic : forme suivante   Couleurs et épaisseur : section Dessin 2D";
}

CursorType VectorTool::getCursor(int x, int y) const
{
  return CursorType::Crosshair;
}

void VectorTool::deactivate()
{
  dragging = false;
}

void VectorTool::nextType()
{
  const int next = (static_cast<int>(type) + 1) % static_cast<int>(VectorType::Count);
  type = static_cast<VectorType>(next);
}

float VectorTool::pointSize() const
{
  return VectorShape::pointDiameter(gui->stroke_width);
}

void VectorTool::mousePressed(int x, int y, int button)
{
  if (button != OF_MOUSE_BUTTON_LEFT)
    return;

  dragging = true;
  start = glm::vec2(x, y);
  current = start;
}

void VectorTool::mouseDragged(int x, int y, int button)
{
  if (dragging)
    current = glm::vec2(x, y);
}

void VectorTool::mouseReleased(int x, int y, int button)
{
  if (button != OF_MOUSE_BUTTON_LEFT || !dragging)
    return;
  dragging = false;
  current = glm::vec2(x, y);

  const bool is_click = std::abs(current.x - start.x) < 4.0f && std::abs(current.y - start.y) < 4.0f;
  if (is_click) {
    nextType();
    return;
  }
  createShape();
}

void VectorTool::footprint(glm::vec2& corner, glm::vec2& extent, bool& rising) const
{
  const glm::vec2 delta = current - start;
  rising = false;

  if (type == VectorType::Point) {
    const float d = pointSize();
    extent = glm::vec2(d, d);
    corner = start - extent / 2.0f;
    return;
  }

  if (type == VectorType::Square || type == VectorType::Circle) {
    const float side = std::max(std::abs(delta.x), std::abs(delta.y));
    extent = glm::vec2(side, side);
    corner = glm::vec2(delta.x < 0.0f ? start.x - side : start.x, delta.y < 0.0f ? start.y - side : start.y);
    return;
  }

  corner = glm::vec2(std::min(start.x, current.x), std::min(start.y, current.y));
  extent = glm::abs(delta);
  rising = delta.x * delta.y < 0.0f;
}

void VectorTool::createShape()
{
  glm::vec2 corner;
  glm::vec2 extent;
  bool rising = false;
  footprint(corner, extent, rising);

  if (type == VectorType::Line && std::max(extent.x, extent.y) < min_size)
    return;
  if (type != VectorType::Line && type != VectorType::Point && std::min(extent.x, extent.y) < min_size)
    return;

  auto shape = std::make_unique<VectorShape>();
  shape->type = type;
  shape->size = extent;
  shape->line_rising = rising;
  shape->stroke_color = gui->stroke_color.get();
  shape->stroke_width = gui->stroke_width;
  shape->setFillColor(gui->fill_color.get());
  shape->name = VectorShape::typeName(type);
  shape->setPosition(corner.x, corner.y, 0.0f);

  scene->clearSelection();
  SceneObject* added = scene->add(std::move(shape));
  added->selected = true;
  history->push(std::make_unique<AddAction>(added));
}

void VectorTool::drawOverlay()
{
  if (dragging && type != VectorType::Point) {
    glm::vec2 corner;
    glm::vec2 extent;
    bool rising = false;
    footprint(corner, extent, rising);

    ofColor fill = gui->fill_color.get();
    ofColor stroke = gui->stroke_color.get();
    fill.a = 140;
    stroke.a = 200;

    ofPushMatrix();
    ofTranslate(corner.x, corner.y);
    VectorShape::drawShape(type, extent.x, extent.y, rising, fill, stroke, gui->stroke_width);
    ofPopMatrix();

    ofPushStyle();
    ofNoFill();
    ofSetLineWidth(1.0f);
    ofSetColor(0, 170, 255);
    ofDrawRectangle(corner.x, corner.y, extent.x, extent.y);
    ofPopStyle();
  }

  drawIcon(ofGetMouseX() + 4.0f, ofGetMouseY() + 18.0f);
}

void VectorTool::drawIcon(float x, float y) const
{
  const float s = icon_size;
  const bool square = type == VectorType::Square || type == VectorType::Circle || type == VectorType::Point;
  const float w = square ? s : s * 1.4f;
  const float h = type == VectorType::Point ? s * 0.5f : s;
  const float offset = type == VectorType::Point ? s * 0.25f : 0.0f;

  ofPushMatrix();
  ofTranslate(x + offset, y + offset);
  VectorShape::drawShape(type, type == VectorType::Point ? h : w, h, true,
    ofColor(255, 255, 255, 60), ofColor(255), 1.5f);
  ofPopMatrix();
}
