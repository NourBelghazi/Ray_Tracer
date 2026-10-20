#include "ui/interface.h"

void Interface::setup(const std::vector<Tool*>& tools)
{
  panel.setup("Parametres");
  toolbar.setup(tools);

  import_image_button.setup("Importer une image");
  import_model_button.setup("Importer un modele 3D");
  undo_button.setup("Annuler");
  redo_button.setup("Retablir");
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
  panel.add(&delete_button);
  panel.add(&duplicate_button);
  panel.add(&move_up_button);
  panel.add(&move_down_button);
  panel.add(&rename_button);
  panel.add(&variant_button);
  panel.add(&color_mode_button);
  panel.add(&import_image_button);
  panel.add(&import_model_button);
  panel.add(&record_button);
  panel.add(&record_duration);
  panel.add(&record_frame_rate);
  panel.add(&stroke_width);
  panel.add(&hsb_mode);

  const ColorMode mode = hsb_mode ? ColorMode::Hsb : ColorMode::Rgb;
  stroke_color.addTo(panel, mode);
  fill_color.addTo(panel, mode);
  background_color.addTo(panel, mode);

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
