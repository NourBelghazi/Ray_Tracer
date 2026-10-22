// Dessin des primitives vectorielles 2D (critere 2.3).
// Triangle : sommets (w / 2, 0), (0, h), (w, h).
// Ligne : de (0, 0) a (w, h), ou de (0, h) a (w, 0) si elle est montante.
// Zone de selection : le rectangle de la forme elargi d'une marge, pour viser facilement une ligne fine.
// Copie : decalee de 20 pixels pour rester visible a cote de l'originale.

#include "scene/2d/vectorshape.h"

std::string VectorShape::typeName(VectorType type)
{
  switch (type) {
  case VectorType::Point: return "Point";
  case VectorType::Line: return "Ligne";
  case VectorType::Square: return "Carré";
  case VectorType::Rectangle: return "Rectangle";
  case VectorType::Triangle: return "Triangle";
  case VectorType::Circle: return "Cercle";
  case VectorType::Ellipse: return "Ellipse";
  default: return "Forme 2D";
  }
}

void VectorShape::drawShape(VectorType type, float w, float h, bool line_rising,
  const ofColor& fill, const ofColor& stroke, float stroke_width)
{
  ofPushStyle();
  ofSetCircleResolution(64);

  if (type == VectorType::Point) {
    ofFill();
    ofSetColor(stroke);
    ofDrawEllipse(w / 2.0f, h / 2.0f, w, h);
    ofPopStyle();
    return;
  }

  if (type == VectorType::Line) {
    ofSetLineWidth(stroke_width);
    ofSetColor(stroke);
    if (line_rising)
      ofDrawLine(0.0f, h, w, 0.0f);
    else
      ofDrawLine(0.0f, 0.0f, w, h);
    ofPopStyle();
    return;
  }

  auto drawGeometry = [&]() {
    switch (type) {
    case VectorType::Square:
    case VectorType::Rectangle:
      ofDrawRectangle(0.0f, 0.0f, w, h);
      break;
    case VectorType::Triangle:
      ofDrawTriangle(w / 2.0f, 0.0f, 0.0f, h, w, h);
      break;
    case VectorType::Circle:
    case VectorType::Ellipse:
      ofDrawEllipse(w / 2.0f, h / 2.0f, w, h);
      break;
    default:
      break;
    }
  };

  ofFill();
  ofSetColor(fill);
  drawGeometry();

  if (stroke_width > 0.0f) {
    ofNoFill();
    ofSetLineWidth(stroke_width);
    ofSetColor(stroke);
    drawGeometry();
  }
  ofPopStyle();
}

float VectorShape::pointDiameter(float stroke_width)
{
  return std::max(6.0f, 3.0f * stroke_width);
}

void VectorShape::setStrokeWidth(float width)
{
  stroke_width = width;
  if (type != VectorType::Point)
    return;

  const glm::vec2 old_size = size;
  const float d = pointDiameter(width);
  size = glm::vec2(d, d);
  const glm::vec3 scale = getScale();
  move((old_size.x - d) / 2.0f * scale.x, (old_size.y - d) / 2.0f * scale.y, 0.0f);
}

std::string VectorShape::getTypeName() const
{
  return typeName(type);
}

float VectorShape::getWidth() const
{
  return size.x * getGlobalScale().x;
}

float VectorShape::getHeight() const
{
  return size.y * getGlobalScale().y;
}

void VectorShape::customDraw(const ofBaseRenderer* renderer) const
{
  drawShape(type, size.x, size.y, line_rising, fill_color, stroke_color, stroke_width);
}

void VectorShape::drawForPicking() const
{
  const float margin = std::max(4.0f, stroke_width / 2.0f);
  ofPushMatrix();
  ofMultMatrix(getGlobalTransformMatrix());
  ofDrawRectangle(-margin, -margin, size.x + 2.0f * margin, size.y + 2.0f * margin);
  ofPopMatrix();
}

std::unique_ptr<SceneObject> VectorShape::clone() const
{
  auto copy = std::make_unique<VectorShape>(*this);
  copy->selected = false;
  copy->name = name + " copie";
  copy->move(20, 20, 0);
  return copy;
}
