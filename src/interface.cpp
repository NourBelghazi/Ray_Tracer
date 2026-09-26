#include "interface.h"

void Interface::setup()
{
  panel.setup("Paramètres");
  saturation.setup("saturation", 1.0f, 0.0f, 2.0f);
  crop_mode.setup("crop mode", false);

  strokeWidth.setup("epaisseur contour", 2.0f, 0.5f, 20.0f);

  ofColor strokeInitial = ofColor::black;
  ofColor fillInitial = ofColor::white;
  ofColor backgroundInitial = ofColor(31);

  strokeColor.setup("couleur contour", strokeInitial, ofColor(0), ofColor(255));
  fillColor.setup("couleur remplissage", fillInitial, ofColor(0), ofColor(255));
  backgroundColor.setup("couleur fond", backgroundInitial, ofColor(0), ofColor(255));
  hsbMode.setup("mode HSB", false);
  importButton.setup("Importer une image");

  strokeHue.setup("teinte contour",strokeInitial.getHue(), 0.0f, 255.0f);
  strokeSat.setup("saturation contour", strokeInitial.getSaturation(), 0.0f, 255.0f);
  strokeBri.setup("luminosite contour", strokeInitial.getBrightness(), 0.0f, 255.0f);

  fillHue.setup("teinte remplissage", fillInitial.getHue(), 0.0f, 255.0f);
  fillSat.setup("saturation remplissage", fillInitial.getSaturation(), 0.0f, 255.0f);
  fillBri.setup("luminosite remplissage", fillInitial.getBrightness(), 0.0f, 255.0f);

  backgroundHue.setup("teinte fond", backgroundInitial.getHue(), 0.0f, 255.0f);
  backgroundSat.setup("saturation fond", backgroundInitial.getSaturation(), 0.0f, 255.0f);
  backgroundBri.setup("luminosite fond", backgroundInitial.getBrightness(), 0.0f, 255.0f);

  strokeColor.getParameter().cast<ofColor>().addListener(this, &Interface::onStrokeColorChanged);
  fillColor.getParameter().cast<ofColor>().addListener(this, &Interface::onFillColorChanged);
  backgroundColor.getParameter().cast<ofColor>().addListener(this, &Interface::onBackgroundColorChanged);

  strokeHue.addListener(this, &Interface::onStrokeHsbChanged);
  strokeSat.addListener(this, &Interface::onStrokeHsbChanged);
  strokeBri.addListener(this, &Interface::onStrokeHsbChanged);
  fillHue.addListener(this, &Interface::onFillHsbChanged);
  fillSat.addListener(this, &Interface::onFillHsbChanged);
  fillBri.addListener(this, &Interface::onFillHsbChanged);
  backgroundHue.addListener(this, &Interface::onBackgroundHsbChanged);
  backgroundSat.addListener(this, &Interface::onBackgroundHsbChanged);
  backgroundBri.addListener(this, &Interface::onBackgroundHsbChanged);

  hsbMode.addListener(this, &Interface::onHsbModeChanged);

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
  if (show == showSaturation)
    return;

  showSaturation = show;
  rebuildPanel();
}

void Interface::rebuildPanel()
{
  panel.clear();
  if (showSaturation)
    panel.add(&saturation);
  panel.add(&crop_mode);
  panel.add(&importButton);

  panel.add(&strokeWidth);
  panel.add(&hsbMode);

  if (hsbMode) {
	  panel.add(&strokeHue);
	  panel.add(&strokeSat);
	  panel.add(&strokeBri);
	  panel.add(&fillHue);
	  panel.add(&fillSat);
	  panel.add(&fillBri);
	  panel.add(&backgroundHue);
	  panel.add(&backgroundSat);
	  panel.add(&backgroundBri);
  } else {
	  panel.add(&strokeColor);
	  panel.add(&fillColor);
	  panel.add(&backgroundColor);
  }
}

void Interface::onStrokeColorChanged(ofColor& color) {
	if (updatingFromCode) return;
	updatingFromCode = true;
	strokeHue = color.getHue();
	strokeSat = color.getSaturation();
	strokeBri = color.getBrightness();
	updatingFromCode = false;
}

void Interface::onFillColorChanged(ofColor& color) {
	if (updatingFromCode) return;
	updatingFromCode = true;
	fillHue = color.getHue();
	fillSat = color.getSaturation();
	fillBri = color.getBrightness();
	updatingFromCode = false;
}

void Interface::onBackgroundColorChanged(ofColor & color) {
	if (updatingFromCode) return;
	updatingFromCode = true;
	backgroundHue = color.getHue();
	backgroundSat = color.getSaturation();
	backgroundBri = color.getBrightness();
	updatingFromCode = false;
}

void Interface::onStrokeHsbChanged(float& value) {
	if (updatingFromCode) return;
	updatingFromCode = true;
	ofColor c;
	c.setHsb(strokeHue, strokeSat, strokeBri);
	strokeColor = c;
	updatingFromCode = false;
}

void Interface::onFillHsbChanged(float & value) {
	if (updatingFromCode) return;
	updatingFromCode = true;
	ofColor c;
	c.setHsb(fillHue, fillSat, fillBri);
	fillColor = c;
	updatingFromCode = false;
}

void Interface::onBackgroundHsbChanged(float& value) {
	if (updatingFromCode) return;
	updatingFromCode = true;
	ofColor c;
	c.setHsb(backgroundHue, backgroundSat, backgroundBri);
	backgroundColor = c;
	updatingFromCode = false;
}

void Interface::onHsbModeChanged(bool& enabled) {
	rebuildPanel();
}
