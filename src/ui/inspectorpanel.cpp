#include "ui/inspectorpanel.h"
#include "scene/3d/model.h"
#include "scene/3d/primitive.h"

void InspectorPanel::setup()
{
  panel.setup("Inspecteur", "inspector.xml");
  target_name.setup("objet", "");
  variant_name.setup("variante", "-");
  color_mode_name.setup("couleur", "-");
  finish_name.setup("finition", "satine");

  attributes.add(
    position_x.set("position x", 0.0f, -ofGetScreenWidth(), ofGetScreenWidth()),
    position_y.set("position y", 0.0f, -ofGetScreenHeight(), ofGetScreenHeight()),
    rotation.set("rotation", 0.0f, -180.0f, 180.0f),
    scale.set("echelle", 1.0f, 0.05f, 5.0f),
    visible.set("visible", true),
    opacity.set("opacite", 0.55f, 0.05f, 1.0f),
    behind_3d.set("derriere la 3D", false));

  rebuildPanel(TargetKind::Other);

  attributes_listener = attributes.parameterChangedE().newListener(
    [this](ofAbstractParameter& changed) { applyToTarget(changed); });
}

void InspectorPanel::inspect(SceneObject* target)
{
  this->target = target;
  if (!target)
    return;

  // le panneau change de contenu seulement quand le type d'objet change
  const TargetKind kind = kindOf(target);
  if (kind != shown_kind)
    rebuildPanel(kind);

  loadFromTarget();
}

InspectorPanel::TargetKind InspectorPanel::kindOf(const SceneObject* target)
{
  if (!target)
    return TargetKind::None;
  if (dynamic_cast<const Primitive*>(target))
    return TargetKind::Primitive3D;
  if (dynamic_cast<const Model*>(target))
    return TargetKind::Model3D;
  if (target->screen_space)
    return TargetKind::Element2D;
  return TargetKind::Other;
}

void InspectorPanel::rebuildPanel(TargetKind kind)
{
  panel.clear();
  panel.add(&target_name);
  panel.add(position_x);
  panel.add(position_y);
  panel.add(rotation);
  panel.add(scale);
  panel.add(visible);

  // 2D : choix de la couche (devant ou derriere les elements 3D)
  if (kind == TargetKind::Element2D)
    panel.add(behind_3d);

  // modeles 3D : opacite, variante et mode de couleur (4.4)
  if (kind == TargetKind::Model3D || kind == TargetKind::Primitive3D) {
    panel.add(opacity);
    panel.add(&variant_name);
    panel.add(&color_mode_name);
  }

  // formes creees dans l'application (2.2) : finition mat / satine / brillant
  // (les modeles importes gardent les reglages de leur fichier)
  if (kind == TargetKind::Primitive3D)
    panel.add(&finish_name);

  shown_kind = kind;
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

ofRectangle InspectorPanel::getShape() const
{
  // rien n'est affiche sans objet selectionne
  return target ? panel.getShape() : ofRectangle();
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
  rotation = ofWrapDegrees(target->rotation_z);
  scale = target->getScale().x;
  visible = target->visible;
  behind_3d = target->behind_3d;
  auto setText = [](ofxLabel & label, const std::string & text) {
	  if (label.getParameter().toString() != text)
		  label = text;
  };
  Model * model = dynamic_cast<Model *>(target);
  if (model) {
	  opacity = model->opacity;
	  setText(variant_name, Model::getVariantName(model->variant));
	  setText(color_mode_name, Model::getColorModeName(model->color_mode));
	  setText(finish_name, Model::getFinishName(model->finish));
  } else {
	  setText(variant_name, "-");
	  setText(color_mode_name, "-");
  }
  loading_from_target = false;
}

void InspectorPanel::applyToTarget(const ofAbstractParameter& changed)
{
  if (loading_from_target || !target)
    return;

  const std::string name = changed.getName();

  if (name == position_x.getName() || name == position_y.getName())
  {
	  target->setPosition(position_x, position_y, target->getPosition().z);
  }
  else if (name == rotation.getName())
  {
	  float delta = rotation - ofWrapDegrees(target->rotation_z);
	  target->rotateDeg(delta, glm::vec3(0.0f, 0.0f, 1.0f));
	  target->rotation_z += delta;
  }
  else if (name == scale.getName())
  {
		target->setScale(scale);
  }
  else if (name == visible.getName())
  {
		target->visible = visible;
  } else if (name == behind_3d.getName()) {
	  target->behind_3d = behind_3d;
  } else if (name == opacity.getName()) {
	  Model * model = dynamic_cast<Model *>(target);
	  if (model)
		  model->opacity = opacity;
  }
}
