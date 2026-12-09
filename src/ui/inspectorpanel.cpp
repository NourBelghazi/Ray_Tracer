#include "ui/inspectorpanel.h"
#include "ui/style.h"
#include "scene/3d/model.h"
#include "scene/3d/primitive.h"
#include "scene/3d/texturedplane.h"
#include "scene/3d/parametriccurve.h"
#include "scene/2d/image.h"
#include "color/convolution.h"

void InspectorPanel::setup()
{
  using style::label;
  panel.setup(label("Inspecteur"), "inspector.xml");
  target_name.setup(label("Objet"), "");
  variant_name.setup(label("Variante"), "-");
  color_mode_name.setup(label("Mode de couleur"), "-");
  finish_name.setup(label("Finition"), label("Satiné"));
  material_name.setup(label("Matériau"), label("Aucun"));
  texture_filter_name.setup(label("Filtrage"), label("Bilinéaire"));
  convolution_name.setup(label("Convolution"), label("Aucune"));
  texture_name.setup(label("Type"), label("Brique"));
  change_texture_button.setup(label("Changer de texture"));
  change_texture_button.addListener(this, &InspectorPanel::onChangeTextureClicked);
  wrap_name.setup(label("Enveloppement"), label("Répétition"));
  change_wrap_button.setup(label("Changer d'enveloppement"));
  change_wrap_button.addListener(this, &InspectorPanel::onChangeWrapClicked);
  curve_name.setup(label("Courbe"), label("Bézier"));
  new_points_button.setup(label("Points au hasard"));
  new_points_button.addListener(this, &InspectorPanel::onNewPointsClicked);
  change_curve_button.setup(label("Changer de courbe"));
  change_curve_button.addListener(this, &InspectorPanel::onChangeCurveClicked);

  attributes.add(
    position_x.set(label("Position X"), 0.0f, -ofGetScreenWidth(), ofGetScreenWidth()),
    position_y.set(label("Position Y"), 0.0f, -ofGetScreenHeight(), ofGetScreenHeight()),
    rotation.set(label("Rotation"), 0.0f, -180.0f, 180.0f),
    scale.set(label("Échelle"), 1.0f, 0.05f, 5.0f),
    visible.set(label("Visible"), true),
    opacity.set(label("Opacité"), 0.55f, 0.05f, 1.0f),
    behind_3d.set(label("Derrière la 3D"), false),
    tile.set(label("Tuilage"), 3.0f, 0.1f, 8.0f),
    scroll_x.set(label("Défilement X"), 0.04f, -0.5f, 0.5f),
    scroll_y.set(label("Défilement Y"), 0.0f, -0.5f, 0.5f),
    wrap.set(label("Enveloppement"), 0, 0, 2),
    filter.set(label("Lissage"), true),
    texture_index.set(label("Texture"), 0, 0, 4),
    spin.set(label("Rotation texture"), 0.0f, -2.0f, 2.0f),
    noise_detail.set(label("Détail"), 0.6f, 0.0f, 1.0f),
    noise_color.set(label("Couleur nuage"), ofColor(120, 170, 235)),
    brick_scale.set(label("Taille briques"), 0.5f, 0.0f, 1.0f),
    brick_color.set(label("Couleur briques"), ofColor(170, 85, 60)),
    curve_resolution.set(label("Résolution"), 60, 4, 120),
    curve_color.set(label("Couleur courbe"), ofColor(255, 190, 60)),
    curve_thickness.set(label("Épaisseur"), 1.2f, 0.3f, 5.0f),
    curve_show_points.set(label("Afficher les points"), true));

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
  bool rebuild = (kind != shown_kind);
  if (kind == TargetKind::TexturedPlane) {
    const TexturedPlane * textured = dynamic_cast<const TexturedPlane *>(target);
    if (textured && textured->texture_index != shown_texture_index)
      rebuild = true;
  }
  if (rebuild)
    rebuildPanel(kind);

  loadFromTarget();
}

InspectorPanel::TargetKind InspectorPanel::kindOf(const SceneObject* target)
{
  if (!target)
    return TargetKind::None;
  if (dynamic_cast<const TexturedPlane*>(target))
    return TargetKind::TexturedPlane;
  if (dynamic_cast<const ParametricCurve*>(target))
    return TargetKind::Curve;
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
  if (kind == TargetKind::Element2D) {
    panel.add(behind_3d);
    panel.add(&convolution_name);
  }

  // modeles 3D : opacite, variante et mode de couleur (4.4)
  if (kind == TargetKind::Model3D || kind == TargetKind::Primitive3D) {
    panel.add(opacity);
    panel.add(&variant_name);
    panel.add(&material_name);
    panel.add(&color_mode_name);
    panel.add(&texture_filter_name);
    panel.add(&convolution_name);
  }

  // formes creees dans l'application (2.2) : finition mat / satine / brillant
  // (les modeles importes gardent les reglages de leur fichier)
  if (kind == TargetKind::Primitive3D)
    panel.add(&finish_name);

  // plan texture (6.1) : reglage interactif des coordonnees de texture
  if (kind == TargetKind::TexturedPlane) {
    panel.add(&change_texture_button);
    panel.add(&texture_name);
    panel.add(tile);
    panel.add(scroll_x);
    panel.add(scroll_y);
    panel.add(spin);
    panel.add(&change_wrap_button);
    panel.add(&wrap_name);
    panel.add(filter);
    const TexturedPlane * textured = dynamic_cast<const TexturedPlane *>(target);
    const int ti = textured ? textured->texture_index : 0;
    if (ti == 3) {
      panel.add(noise_detail);
      panel.add(noise_color);
    } else if (ti == 4) {
      panel.add(brick_scale);
      panel.add(brick_color);
    }
    shown_texture_index = ti;
  }

  if (kind == TargetKind::Curve) {
    panel.add(&change_curve_button);
    panel.add(&curve_name);
    panel.add(curve_resolution);
    panel.add(curve_thickness);
    panel.add(curve_color);
    panel.add(curve_show_points);
    panel.add(&new_points_button);
  }

  shown_kind = kind;
}

void InspectorPanel::place(const glm::vec2& top_left)
{
  if (panel.getPosition() != glm::vec3(top_left, 0.0f))
    panel.setPosition(top_left.x, top_left.y);
}

void InspectorPanel::draw()
{
  if (!target)
    return;

  ofRectangle back = panel.getShape();
  back.growToInclude(back.getTopLeft() - glm::vec3(3.0f, 3.0f, 0.0f));
  back.growToInclude(back.getBottomRight() + glm::vec3(3.0f, 3.0f, 0.0f));
  style::drawMatteBox(back);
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
	  setText(variant_name, style::label(Model::getVariantName(model->variant)));
	  setText(color_mode_name, style::label(Model::getColorModeName(model->color_mode)));
	  setText(finish_name, style::label(Model::getFinishName(model->finish)));
	  setText(material_name, style::label(Model::getMaterialName(model->material_preset)));
	  setText(texture_filter_name, style::label(Model::getTextureFilterName(model->texture_filter)));
	  setText(convolution_name, style::label(getConvolutionName(model->convolution)));
  } else {
	  setText(variant_name, "-");
	  setText(color_mode_name, "-");
	  Image * image = dynamic_cast<Image *>(target);
	  if (image)
		  setText(convolution_name, style::label(getConvolutionName(image->convolution)));
	  else
		  setText(convolution_name, "-");
  }
  TexturedPlane * textured = dynamic_cast<TexturedPlane *>(target);
  if (textured) {
	  tile = textured->tile;
	  scroll_x = textured->scroll.x;
	  scroll_y = textured->scroll.y;
	  wrap = textured->wrap;
	  filter = (textured->filter == 1);
	  texture_index = textured->texture_index;
	  spin = textured->spin;
	  noise_detail = textured->noise_detail;
	  noise_color = textured->noise_color;
	  brick_scale = textured->brick_scale;
	  brick_color = textured->brick_color;
	  const char * texture_names[5] = { "Brique", "Damier", "Spirale",
		  "Nuages (procédurale)", "Briques (procédurale)" };
	  const int ti = ofClamp(textured->texture_index, 0, 4);
	  setText(texture_name, style::label(texture_names[ti]));
	  const char * wrap_names[3] = { "Répétition", "Bord étiré", "Miroir" };
	  setText(wrap_name, style::label(wrap_names[static_cast<int>(ofClamp(textured->wrap, 0, 2))]));
  }
  ParametricCurve * curve = dynamic_cast<ParametricCurve *>(target);
  if (curve) {
	  curve_resolution = curve->resolution;
	  curve_color = curve->getFillColor();
	  curve_thickness = curve->thickness;
	  curve_show_points = curve->show_points;
	  setText(curve_name, style::label(ParametricCurve::getCurveName(curve->type)));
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
  } else if (name == tile.getName() || name == scroll_x.getName() || name == scroll_y.getName()
	  || name == wrap.getName() || name == filter.getName() || name == texture_index.getName()
	  || name == spin.getName() || name == noise_detail.getName() || name == noise_color.getName()
	  || name == brick_scale.getName() || name == brick_color.getName()) {
	  TexturedPlane * textured = dynamic_cast<TexturedPlane *>(target);
	  if (textured) {
		  textured->tile = tile;
		  textured->scroll = glm::vec2(scroll_x, scroll_y);
		  textured->wrap = wrap;
		  textured->filter = filter ? 1 : 0;
		  textured->texture_index = texture_index;
		  textured->spin = spin;
		  textured->noise_detail = noise_detail;
		  textured->noise_color = noise_color;
		  textured->brick_scale = brick_scale;
		  textured->brick_color = brick_color;
		  const bool procedural = (name == noise_detail.getName() || name == noise_color.getName()
			  || name == brick_scale.getName() || name == brick_color.getName());
		  if (procedural)
			  textured->rebuildProcedural();
	  }
  } else if (name == curve_resolution.getName() || name == curve_color.getName()
	  || name == curve_thickness.getName() || name == curve_show_points.getName()) {
	  ParametricCurve * curve = dynamic_cast<ParametricCurve *>(target);
	  if (curve) {
		  curve->resolution = curve_resolution;
		  curve->setFillColor(curve_color);
		  curve->thickness = curve_thickness;
		  curve->show_points = curve_show_points;
	  }
  }
}

void InspectorPanel::onNewPointsClicked()
{
  ParametricCurve * curve = dynamic_cast<ParametricCurve *>(target);
  if (curve)
    curve->randomize();
}

void InspectorPanel::onChangeTextureClicked()
{
  TexturedPlane * textured = dynamic_cast<TexturedPlane *>(target);
  if (textured)
    textured->texture_index = (textured->texture_index + 1) % 5;
}

void InspectorPanel::onChangeWrapClicked()
{
  TexturedPlane * textured = dynamic_cast<TexturedPlane *>(target);
  if (textured)
    textured->wrap = (textured->wrap + 1) % 3;
}

void InspectorPanel::onChangeCurveClicked()
{
  ParametricCurve * curve = dynamic_cast<ParametricCurve *>(target);
  if (curve)
    curve->type = (curve->type + 1) % 2;
}
