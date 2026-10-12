#include "ui/inspectorpanel.h"

void InspectorPanel::setup()
{
  panel.setup("Inspecteur", "inspector.xml");
  panel.add(target_name.setup("objet", ""));

  attributes.add(
    position_x.set("position x", 0.0f, 0.0f, ofGetScreenWidth()),
    position_y.set("position y", 0.0f, 0.0f, ofGetScreenHeight()),
    rotation.set("rotation", 0.0f, -180.0f, 180.0f),
    scale.set("echelle", 1.0f, 0.1f, 3.0f),
    visible.set("visible", true));

  panel.add(position_x);
  panel.add(position_y);
  panel.add(rotation);
  panel.add(scale);
  panel.add(visible);

  attributes_listener = attributes.parameterChangedE().newListener([this](ofAbstractParameter&) { applyToTarget(); });
}

void InspectorPanel::inspect(SceneObject* target)
{
  this->target = target;
  if (target)
    loadFromTarget();
}

void InspectorPanel::place(const glm::vec2& top_left)
{
  if (panel.getPosition() != glm::vec3(top_left, 0.0f))
    panel.setPosition(top_left.x, top_left.y);
}

void InspectorPanel::draw()
{
  if (target)
    panel.draw();
}

bool InspectorPanel::contains(int x, int y) const
{
  return target && panel.getShape().inside(x, y);
}

void InspectorPanel::loadFromTarget()
{
  loading_from_target = true;
  if (target_name.getParameter().toString() != target->name)
    target_name = target->name;
  position_x = target->getPosition().x;
  position_y = target->getPosition().y;
  rotation = target->getOrientationEulerDeg().z;
  scale = target->getScale().x;
  visible = target->visible;
  loading_from_target = false;
}

void InspectorPanel::applyToTarget()
{
  if (loading_from_target || !target)
    return;

  target->setPosition(position_x, position_y, target->getPosition().z);
  target->setOrientation(glm::vec3(0.0f, 0.0f, rotation));
  target->setScale(scale);
  target->visible = visible;
}
