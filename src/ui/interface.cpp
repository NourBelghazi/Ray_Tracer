#include "ui/interface.h"

void Interface::setup(const std::vector<Tool*>& tools)
{
  panel.setup("Parametres");
  toolbar.setup(tools);

  import_image_button.setup("Importer une image");
  import_model_button.setup("Importer un modele 3D");
  undo_button.setup("Annuler");
  redo_button.setup("Retablir");

  camera_group.setup("camera");
  camera_group.add(camera_active_name.setup("active", "camera 1"));
  camera_group.add(camera_next_button.setup("camera suivante (K)"));
  camera_group.add(camera_add_button.setup("ajouter une camera"));
  camera_group.add(camera_show_others.setup("voir les autres cameras (O)", false));
  camera_group.add(camera_fov.setup("champ de vision", 60.0f, 20.0f, 120.0f));
  camera_group.add(camera_near.setup("plan avant", 1.0f, 0.1f, 500.0f));
  camera_group.add(camera_far.setup("plan arriere", 5000.0f, 10.0f, 10000.0f));
  camera_group.add(camera_fly.setup("mode vol (Tab)", false));
  camera_group.add(camera_grid.setup("grille", true));
  camera_group.add(camera_ortho.setup("orthogonale", false));
  camera_group.add(camera_touchpad.setup("pave tactile (P)", false));
  camera_group.add(camera_gizmo.setup("repere XYZ (A)", true));
  camera_group.add(camera_reset_button.setup("reinitialiser (0)"));
  camera_group.minimize();


  dof_group.setup("profondeur de champ");
  dof_group.add(dof_enabled.setup("actif (D)", false));
  dof_group.add(dof_follow_target.setup("net sur le point vise", true));
  dof_group.add(dof_focus.setup("distance nette", 120.0f, 1.0f, 3000.0f));
  dof_group.add(dof_range.setup("plage nette", 40.0f, 1.0f, 500.0f));
  dof_group.add(dof_blur.setup("flou max (px)", 8.0f, 0.0f, 25.0f));
  dof_group.add(dof_show_focus.setup("voir la mise au point", false));
  dof_group.add(dof_focus_selection.setup("net sur la selection"));
  dof_group.add(scene_filter.setup("filtre (0-3)", 0, 0, 3));
  dof_group.minimize();
  record_button.setup("Enregistrer une sequence (R)");
  record_duration.setup("duree (s)", 3.0f, 1.0f, 10.0f);
  record_frame_rate.setup("images par seconde", 15, 5, 30);
  delete_button.setup("Supprimer");
  move_up_button.setup("Monter");
  move_down_button.setup("Descendre");
  rename_button.setup("Renommer");
  duplicate_button.setup("Dupliquer");
  variant_button.setup("Variante suivante (3D)");
  color_mode_button.setup("Mode de couleur (3D)");
  finish_button.setup("Finition suivante (F)");
  saturation.setup("saturation", 1.0f, 0.0f, 2.0f);
  stroke_width.setup("epaisseur contour", 2.0f, 0.5f, 20.0f);
  hsb_mode.setup("mode HSB", false);

  translate_mode.setup("translation", false);
  rotate_x_mode.setup("rotation X", false);
  rotate_y_mode.setup("rotation Y", false);
  rotate_z_mode.setup("rotation Z", false);
  scale.setup("echelle", 1.0f, 0.05f, 5.0f);

  stroke_color.setup("contour", ofColor::black);
  fill_color.setup("remplissage", ofColor::white);
  background_color.setup("fond", ofColor(31));

  // groupes repliables du panneau (crees apres les controles qu'ils contiennent)
  object_group.setup("objet");
  object_group.add(&delete_button);
  object_group.add(&duplicate_button);
  object_group.add(&move_up_button);
  object_group.add(&move_down_button);
  object_group.add(&rename_button);
  object_group.add(&variant_button);
  object_group.add(&color_mode_button);
  object_group.add(&finish_button);
  object_group.minimize();

  file_group.setup("fichiers");
  file_group.add(&import_image_button);
  file_group.add(&import_model_button);
  file_group.add(&record_button);
  file_group.add(&record_duration);
  file_group.add(&record_frame_rate);
  file_group.minimize();

  drawing_group.setup("dessin");
  drawing_group.minimize();

  accordion_groups = { &object_group, &file_group, &drawing_group, &camera_group, &dof_group };
  accordion_was_open.assign(accordion_groups.size(), false);

  hsb_mode.addListener(this, &Interface::onHsbModeChanged);
  translate_mode.addListener(this, &Interface::onTranslateModeChanged);
  rotate_x_mode.addListener(this, &Interface::onRotateXModeChanged);
  rotate_y_mode.addListener(this, &Interface::onRotateYModeChanged);
  rotate_z_mode.addListener(this, &Interface::onRotateZModeChanged);
}

void Interface::draw(const StatusReport& report)
{
  if (panel_needs_rebuild)
    rebuildPanel();

  panel.draw();
  status_bar.draw(report);
}

void Interface::update()
{

  // un groupe qui vient d'etre ouvert referme tous les autres
  int opened = -1;
  for (size_t i = 0; i < accordion_groups.size(); i++) {
    const bool open = !accordion_groups[i]->isMinimized();
    if (open && !accordion_was_open[i])
      opened = static_cast<int>(i);
  }

  if (opened >= 0)
    for (size_t i = 0; i < accordion_groups.size(); i++)
      if (static_cast<int>(i) != opened && !accordion_groups[i]->isMinimized())
        accordion_groups[i]->minimize();

  for (size_t i = 0; i < accordion_groups.size(); i++)
    accordion_was_open[i] = !accordion_groups[i]->isMinimized();
}

ofRectangle Interface::getPanelShape() const
{
  return panel.getShape();
}

bool Interface::contains(int x, int y) const
{
  return panel.getShape().inside(x, y) || status_bar.getShape().inside(x, y);
}

void Interface::setShowSaturation(bool show)
{
  if (show == show_saturation)
    return;

  show_saturation = show;
  panel_needs_rebuild = true;
}

void Interface::setShowTransform(bool show)
{
	if (show == show_transform)
		return;

	show_transform = show;
	panel_needs_rebuild = true;
}

void Interface::rebuildPanel()
{
  panel.clear();
  toolbar.addTo(panel);
  if (show_saturation)
    panel.add(&saturation);
  if (show_transform)
  {
    panel.add(&translate_mode);
    panel.add(&rotate_x_mode);
    panel.add(&rotate_y_mode);
    panel.add(&rotate_z_mode);
    panel.add(&scale);
  }
  panel.add(&undo_button);
  panel.add(&redo_button);
  panel.add(&object_group);
  panel.add(&file_group);

  // dessin (2.2) : epaisseur, mode HSB et les 3 couleurs, selon le mode choisi
  drawing_group.clear();
  drawing_group.add(&stroke_width);
  drawing_group.add(&hsb_mode);
  const ColorMode mode = hsb_mode ? ColorMode::Hsb : ColorMode::Rgb;
  stroke_color.addTo(drawing_group, mode);
  fill_color.addTo(drawing_group, mode);
  background_color.addTo(drawing_group, mode);
  panel.add(&drawing_group);

  panel.add(&camera_group);
  panel.add(&dof_group);

  panel_needs_rebuild = false;
}

void Interface::onHsbModeChanged(bool& enabled)
{
  panel_needs_rebuild = true;
}

void Interface::onTranslateModeChanged(bool& enabled) {
  if (!enabled) return;
  rotate_x_mode = false;
  rotate_y_mode = false;
  rotate_z_mode = false;
}

void Interface::onRotateXModeChanged(bool& enabled) {
  if (!enabled) return;
  translate_mode = false;
  rotate_y_mode = false;
  rotate_z_mode = false;
}

void Interface::onRotateYModeChanged(bool& enabled) {
  if (!enabled) return;
  translate_mode = false;
  rotate_x_mode = false;
  rotate_z_mode = false;
}

void Interface::onRotateZModeChanged(bool& enabled) {
  if (!enabled) return;
  translate_mode = false;
  rotate_x_mode = false;
  rotate_y_mode = false;
}
