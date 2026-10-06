#include "ui/interface.h"

void Interface::setup()
{
  panel.setup("Paramètres");
  saturation.setup("saturation", 1.0f, 0.0f, 2.0f);
  crop_mode.setup("crop mode", false);
  transform_mode.setup("transform mode", false);
  translate_mode.setup("translation", false);
  rotate_x_mode.setup("rotation X", false);
  rotate_y_mode.setup("rotation Y", false);
  rotate_z_mode.setup("rotation Z", false);
  scale.setup("echelle", 1.0f, 0.05f, 5.0f);

  stroke_width.setup("epaisseur contour", 2.0f, 0.5f, 20.0f);

  ofColor stroke_initial = ofColor::black;
  ofColor fill_initial = ofColor::white;
  ofColor background_initial = ofColor(31);

  stroke_color.setup("couleur contour", stroke_initial, ofColor(0), ofColor(255));
  fill_color.setup("couleur remplissage", fill_initial, ofColor(0), ofColor(255));
  background_color.setup("couleur fond", background_initial, ofColor(0), ofColor(255));
  hsb_mode.setup("mode HSB", false);
  import_image_button.setup("Importer une image");
  import_model_button.setup("Importer un modele 3D");
  undo_button.setup("Annuler");
  redo_button.setup("Retablir");

  stroke_hue.setup("teinte contour",stroke_initial.getHue(), 0.0f, 255.0f);
  stroke_sat.setup("saturation contour", stroke_initial.getSaturation(), 0.0f, 255.0f);
  stroke_bri.setup("luminosite contour", stroke_initial.getBrightness(), 0.0f, 255.0f);

  fill_hue.setup("teinte remplissage", fill_initial.getHue(), 0.0f, 255.0f);
  fill_sat.setup("saturation remplissage", fill_initial.getSaturation(), 0.0f, 255.0f);
  fill_bri.setup("luminosite remplissage", fill_initial.getBrightness(), 0.0f, 255.0f);

  background_hue.setup("teinte fond", background_initial.getHue(), 0.0f, 255.0f);
  background_sat.setup("saturation fond", background_initial.getSaturation(), 0.0f, 255.0f);
  background_bri.setup("luminosite fond", background_initial.getBrightness(), 0.0f, 255.0f);

  stroke_color.getParameter().cast<ofColor>().addListener(this, &Interface::onStrokeColorChanged);
  fill_color.getParameter().cast<ofColor>().addListener(this, &Interface::onFillColorChanged);
  background_color.getParameter().cast<ofColor>().addListener(this, &Interface::onBackgroundColorChanged);

  stroke_hue.addListener(this, &Interface::onStrokeHsbChanged);
  stroke_sat.addListener(this, &Interface::onStrokeHsbChanged);
  stroke_bri.addListener(this, &Interface::onStrokeHsbChanged);
  fill_hue.addListener(this, &Interface::onFillHsbChanged);
  fill_sat.addListener(this, &Interface::onFillHsbChanged);
  fill_bri.addListener(this, &Interface::onFillHsbChanged);
  background_hue.addListener(this, &Interface::onBackgroundHsbChanged);
  background_sat.addListener(this, &Interface::onBackgroundHsbChanged);
  background_bri.addListener(this, &Interface::onBackgroundHsbChanged);

  hsb_mode.addListener(this, &Interface::onHsbModeChanged);
  transform_mode.addListener(this, &Interface::onTransformModeChanged);
  translate_mode.addListener(this, &Interface::onTranslateModeChanged);
  rotate_x_mode.addListener(this, &Interface::onRotateXModeChanged);
  rotate_y_mode.addListener(this, &Interface::onRotateYModeChanged);
  rotate_z_mode.addListener(this, &Interface::onRotateZModeChanged);

  rebuildPanel();
}

void Interface::draw()
{
  panel.draw();
}

bool Interface::isClickOnPanel(int x,int y)
{
  return panel.getShape().inside(x, y);
}

void Interface::setShowSaturation(bool show)
{
  if (show == show_saturation)
    return;

  show_saturation = show;
  rebuildPanel();
}

void Interface::rebuildPanel()
{
  panel.clear();
  if (show_saturation)
    panel.add(&saturation);
  panel.add(&crop_mode);
  panel.add(&transform_mode);
  panel.add(&undo_button);
  panel.add(&redo_button);
  if (transform_mode) {
    panel.add(&translate_mode);
    panel.add(&rotate_x_mode);
    panel.add(&rotate_y_mode);
    panel.add(&rotate_z_mode);
    panel.add(&scale);
  }
  panel.add(&import_image_button);
  panel.add(&import_model_button);

  panel.add(&stroke_width);
  panel.add(&hsb_mode);

  if (hsb_mode) {
    panel.add(&stroke_hue);
    panel.add(&stroke_sat);
    panel.add(&stroke_bri);
    panel.add(&fill_hue);
    panel.add(&fill_sat);
    panel.add(&fill_bri);
    panel.add(&background_hue);
    panel.add(&background_sat);
    panel.add(&background_bri);
  } else {
    panel.add(&stroke_color);
    panel.add(&fill_color);
    panel.add(&background_color);
  }
}

void Interface::onStrokeColorChanged(ofColor& color) {
  if (updating_from_code) return;
  updating_from_code = true;
  stroke_hue = color.getHue();
  stroke_sat = color.getSaturation();
  stroke_bri = color.getBrightness();
  updating_from_code = false;
}

void Interface::onFillColorChanged(ofColor& color) {
  if (updating_from_code) return;
  updating_from_code = true;
  fill_hue = color.getHue();
  fill_sat = color.getSaturation();
  fill_bri = color.getBrightness();
  updating_from_code = false;
}

void Interface::onBackgroundColorChanged(ofColor & color) {
  if (updating_from_code) return;
  updating_from_code = true;
  background_hue = color.getHue();
  background_sat = color.getSaturation();
  background_bri = color.getBrightness();
  updating_from_code = false;
}

void Interface::onStrokeHsbChanged(float& value) {
  if (updating_from_code) return;
  updating_from_code = true;
  ofColor c;
  c.setHsb(stroke_hue, stroke_sat, stroke_bri);
  stroke_color = c;
  updating_from_code = false;
}

void Interface::onFillHsbChanged(float & value) {
  if (updating_from_code) return;
  updating_from_code = true;
  ofColor c;
  c.setHsb(fill_hue, fill_sat, fill_bri);
  fill_color = c;
  updating_from_code = false;
}

void Interface::onBackgroundHsbChanged(float& value) {
  if (updating_from_code) return;
  updating_from_code = true;
  ofColor c;
  c.setHsb(background_hue, background_sat, background_bri);
  background_color = c;
  updating_from_code = false;
}

void Interface::onHsbModeChanged(bool& enabled) {
  rebuildPanel();
}

void Interface::onTransformModeChanged(bool& enabled) {
  rebuildPanel();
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
