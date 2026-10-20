#include "tools/croptool.h"
#include "app/undoredoactions.h"
#include "scene/3d/model.h"

void CropTool::setup(Scene * scene, Interface * gui, History * history)
{
  this->scene = scene;
  this->gui = gui;
  this->history = history;
  gui->saturation.addListener(this, &CropTool::onSaturationChanged);
}

std::string CropTool::getName() const
{
  return "decoupage (E)";
}

std::string CropTool::getUsageHint() const
{
  return "glisser : copier une zone    ctrl+v : coller    molette : echelle    s + molette : saturation    t : habiller un modele 3D";
}

CursorType CropTool::getCursor(int x, int y) const
{
  if (is_selecting)
    return isCropSizeValid(x, y) ? CursorType::ResizeDiagonal : CursorType::NotAllowed;
  if (draw_copied_image)
    return CursorType::Move;
  return CursorType::Crosshair;
}

void CropTool::activate()
{
  scene->clearSelection();
}

void CropTool::deactivate()
{
  draw_copied_image = false;
  gui->setShowSaturation(false);
}

void CropTool::mousePressed(int x, int y, int button)
{
  if (button != 0)
    return;

  is_selecting = true;
  selection_x = x;
  selection_y = y;
}

void CropTool::mouseReleased(int x, int y, int button)
{
  if (button != 0 || !is_selecting)
    return;

  is_selecting = false;

  if (!isCropSizeValid(ofGetMouseX(), ofGetMouseY()))
    return;

  pending_copy = true;
  gui->setShowSaturation(true);
}

void CropTool::mouseScrolled(int x, int y, float scroll_x, float scroll_y)
{
  if (ofGetKeyPressed('s') || ofGetKeyPressed('S'))
    ajustImageSaturation(scroll_y * 0.03);
  else
    scaleCopiedImage(scroll_y * 0.05);
}

void CropTool::keyReleased(int key) {
	if (ofGetKeyPressed(OF_KEY_CONTROL) && (key == 'v' || key == 'V' || key == 22))
		pasteImage();

	if ((key == 't' || key == 'T') && draw_copied_image)
		pending_dress = true;
}

void CropTool::drawOverlay()
{
	if (pending_dress) {
		pending_dress = false;
		Model * model = dynamic_cast<Model *>(scene->pickAt(ofGetMouseX(), ofGetMouseY()));
		if (model)
			model->setCapturedImage(copied_image.getPixels());
	}
  if (pending_copy) {
    copyImage(ofGetMouseX(), ofGetMouseY());
    pending_copy = false;
  }

  if (draw_copied_image) {
    copied_image.setPosition(ofGetMouseX(), ofGetMouseY(), 0);
    copied_image.draw();
  }

  if (is_selecting) {
    ofPushStyle();
    ofNoFill();
    if (!isCropSizeValid(ofGetMouseX(), ofGetMouseY()))
      ofSetColor(255, 0, 0);
    else
      ofSetColor(255);
    ofDrawRectangle(selection_x, selection_y, ofGetMouseX() - selection_x, ofGetMouseY() - selection_y);
    ofPopStyle();
  }
}

bool CropTool::isCropSizeValid(int x, int y) const
{
  return abs(x - selection_x) >= min_crop_size && abs(y - selection_y) >= min_crop_size;
}

void CropTool::copyImage(int x, int y)
{
  int width = abs(x - selection_x);
  int height = abs(y - selection_y);
  int x0 = std::min(x, selection_x);
  int y0 = std::min(y, selection_y);
  copied_image.setScale(1.0f);
  copied_image.saturation = 1.0f;
  gui->saturation = 1.0f;
  copied_image.grabScreen(x0, y0, width, height);
  draw_copied_image = true;

  ofLog() << "<copied image: " << selection_x << ", " << selection_y << ", " << width << ", " << height << ">";
}

void CropTool::pasteImage()
{
  if (!draw_copied_image || !copied_image.isAllocated())
    return;

  if (copied_image.getWidth() < 1 || copied_image.getHeight() < 1)
    return;

  auto pasted = std::make_unique<Image>(copied_image);
  pasted->setPosition(ofGetMouseX(), ofGetMouseY(), 0);

  SceneObject * added = scene->add(std::move(pasted));
  if (history)
	  history->push(std::make_unique<AddAction>(added));
}

void CropTool::scaleCopiedImage(float amount)
{
  if (draw_copied_image)
    copied_image.setScale(copied_image.getScale().x + amount);
}

void CropTool::ajustImageSaturation(float amount)
{
  if (draw_copied_image)
    gui->saturation = ofClamp(gui->saturation + amount, gui->saturation.getMin(), gui->saturation.getMax());
}

void CropTool::onSaturationChanged(float& value)
{
  if (draw_copied_image)
    copied_image.setSaturation(value);
}
