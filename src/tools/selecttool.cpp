#include "tools/selecttool.h"

void SelectTool::setup(Scene* scene)
{
  this->scene = scene;
}

void SelectTool::mousePressed(int x, int y, int button)
{
  if (button != 0)
    return;

  is_selecting = true;
  selection_x = x;
  selection_y = y;
}

void SelectTool::mouseReleased(int x, int y, int button)
{
  if (button != 0)
    return;

  if (!is_selecting)
    return;

  is_selecting = false;

  scene->clearSelection();

  ofRectangle selection(glm::vec2(selection_x, selection_y), glm::vec2(ofGetMouseX(), ofGetMouseY()));

  for (auto& element : scene->elements) {
    if (element->isInside(selection))
      element->selected = true;
  }
}

void SelectTool::drawOverlay()
{
  if (!is_selecting)
    return;

  ofPushStyle();
  ofNoFill();
  ofSetColor(255);
  ofDrawRectangle(selection_x, selection_y, ofGetMouseX() - selection_x, ofGetMouseY() - selection_y);
  ofPopStyle();
}
