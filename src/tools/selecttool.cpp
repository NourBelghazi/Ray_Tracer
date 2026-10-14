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
	return "clic : selectionner    ctrl+clic : ajouter/retirer    glisser : rectangle    g : grouper    u : degrouper    i / m : importer image / modele 3d     v : variante    c : couleur";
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
	if (button != 0 || !is_selecting)
		return;

	is_selecting = false;

	const bool ctrl = ofGetKeyPressed(OF_KEY_LEFT_CONTROL) || ofGetKeyPressed(OF_KEY_RIGHT_CONTROL);
	if (!ctrl)
		scene->clearSelection();

	const bool is_click = std::abs(x - selection_x) < 4 && std::abs(y - selection_y) < 4;
	if (is_click) {
		pending_pick = true;
		pick_x = x;
		pick_y = y;
		pick_ctrl = ctrl;
		return;
	}

	ofRectangle selection(glm::vec2(selection_x, selection_y), glm::vec2(x, y));
	scene->selectInside(selection);
}

void SelectTool::drawOverlay() {
	if (pending_pick) {
		pending_pick = false;
		SceneObject * picked = scene->pickAt(pick_x, pick_y);
		if (picked)
			picked->selected = pick_ctrl ? !picked->selected : true;
	}

	if (!is_selecting)
		return;

	ofPushStyle();
	ofNoFill();
	ofSetColor(255);
	ofDrawRectangle(selection_x, selection_y, ofGetMouseX() - selection_x, ofGetMouseY() - selection_y);
	ofPopStyle();
}
