#include "tools/selecttool.h"

void SelectTool::setup(Scene* scene)
{
  this->scene = scene;
}

std::string SelectTool::getName() const
{
  return "selection";
}

std::string SelectTool::getUsageHint() const
{
  return "glisser : selectionner    g : grouper    u : degrouper    retour : supprimer    i : importer";
}

CursorType SelectTool::getCursor(int x, int y) const
{
  if (is_selecting)
    return CursorType::ResizeDiagonal;
  if (scene->hasElementAt(x, y))
    return CursorType::Hand;
  return CursorType::Arrow;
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

  scene->selectInside(selection);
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
