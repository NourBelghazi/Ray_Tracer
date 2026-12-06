#include "tools/selecttool.h"
#include "scene/3d/beziersurface.h"

void SelectTool::setup(Scene* scene, History* history)
{
  this->scene = scene;
  this->history = history;
}

BezierSurface* SelectTool::surfacePointAt(int x, int y, int & index) const
{
  for (SceneObject* object : scene->getSelection()) {
    BezierSurface* surface = dynamic_cast<BezierSurface*>(object);
    if (!surface || !surface->visible)
      continue;
    index = surface->controlPointAt(x, y);
    if (index >= 0)
      return surface;
  }
  index = -1;
  return nullptr;
}

std::string SelectTool::getName() const
{
  return "Sélection (Q)";
}

std::string SelectTool::getUsageHint() const
{
	return "Clic : sélectionner   Ctrl+clic : ajouter à la sélection   Glisser : rectangle de sélection   Glisser un point : déformer la surface";
}

CursorType SelectTool::getCursor(int x, int y) const
{
  if (is_selecting)
    return CursorType::ResizeDiagonal;
  int index = -1;
  if (dragged_surface || surfacePointAt(x, y, index))
    return CursorType::Hand;
  if (scene->hasElementAt(x, y))
    return CursorType::Hand;
  return CursorType::Arrow;
}

void SelectTool::mousePressed(int x, int y, int button)
{
  if (button != 0)
    return;

  int index = -1;
  BezierSurface* surface = surfacePointAt(x, y, index);
  if (surface) {
    dragged_surface = surface;
    dragged_point = index;
    drag_anchor = surface->getPointWorld(index);
    drag_before = TransformAction::capture(*surface);
    return;
  }

  is_selecting = true;
  selection_x = x;
  selection_y = y;
}

void SelectTool::mouseDragged(int x, int y, int button)
{
	if (!dragged_surface)
		return;

	const ofCamera & camera = scene->camera;
	const glm::vec3 p0 = camera.screenToWorld(glm::vec3(x, y, -1.0f));
	const glm::vec3 p1 = camera.screenToWorld(glm::vec3(x, y, 1.0f));
	const glm::vec3 direction = p1 - p0;
	const glm::vec3 normal = camera.getLookAtDir();

	const float denominator = glm::dot(direction, normal);
	if (std::abs(denominator) < 1e-6f)
		return;

	const float t = glm::dot(drag_anchor - p0, normal) / denominator;
	dragged_surface->setPointWorld(dragged_point, p0 + t * direction);
}

void SelectTool::mouseReleased(int x, int y, int button)
{
	if (dragged_surface) {
		if (button == 0) {
			TransformState after = TransformAction::capture(*dragged_surface);
			if (!TransformAction::isSame(drag_before, after))
				history->push(std::make_unique<TransformAction>(
					std::vector<SceneObject *> { dragged_surface },
					std::vector<TransformState> { drag_before },
					std::vector<TransformState> { after }));
			dragged_surface = nullptr;
			dragged_point = -1;
		}
		return;
	}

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
