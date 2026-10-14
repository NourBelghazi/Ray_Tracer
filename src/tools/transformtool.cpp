#include "tools/transformtool.h"
#include "scene/2d/element2d.h"

void TransformTool::setup(Scene* scene, Interface* gui, History* history)
{
  this->scene = scene;
  this->gui = gui;
  this->history = history;
  gui->scale.addListener(this, &TransformTool::onScaleChanged);
}

std::string TransformTool::getName() const
{
	return "transformation";
}

std::string TransformTool::getUsageHint() const
{
	return "glisser : deplacer   r + glisser : rotation   s + glisser : echelle   ctrl+z / ctrl+y : annuler / retablir";
}

CursorType TransformTool::getCursor(int x, int y) const
{
	if (is_transforming)
		return CursorType::Move;
	if (gui->translate_mode && hitTestGizmo(x, y) != -1)
		return CursorType::Hand;
	return CursorType::Move;
}

	void TransformTool::activate()
{
  syncScaleSlider();
}

void TransformTool::mousePressed(int x, int y, int button)
{
  if (button != 0)
    return;

  last_mouse_x = x;
  last_mouse_y = y;

  if (gui->translate_mode) {
    active_axis = hitTestGizmo(x, y);
    is_transforming = active_axis != -1;
    transform_mode = TransformMode::TranslateAxis;
    if (is_transforming)
      beginHistory();
    return;
  }

  is_transforming = true;
  beginHistory();

  rotate_axis = glm::vec3(0, 0, 1);

  if (gui->rotate_x_mode) {
    transform_mode = TransformMode::Rotate;
    rotate_axis = glm::vec3(1, 0, 0);
  }
  else if (gui->rotate_y_mode) {
    transform_mode = TransformMode::Rotate;
    rotate_axis = glm::vec3(0, 1, 0);
  }
  else if (gui->rotate_z_mode)
    transform_mode = TransformMode::Rotate;
  else if (ofGetKeyPressed('r') || ofGetKeyPressed('R'))
    transform_mode = TransformMode::Rotate;
  else if (ofGetKeyPressed('s') || ofGetKeyPressed('S'))
    transform_mode = TransformMode::Scale;
  else
    transform_mode = TransformMode::Translate;
}

void TransformTool::mouseDragged(int x, int y, int button)
{
  if (!is_transforming)
    return;

  float dx = x - last_mouse_x;
  float dy = y - last_mouse_y;

  applyTransform(dx, dy);

  last_mouse_x = x;
  last_mouse_y = y;
}

void TransformTool::mouseReleased(int x, int y, int button)
{
  if (button != 0)
    return;

  if (is_transforming)
	  commitHistory();

  is_transforming = false;
  active_axis = -1;
}

void TransformTool::drawOverlay()
{
  if (!gui->translate_mode)
    return;

  ofPushStyle();
  ofSetLineWidth(3);

  const std::vector<SceneObject *> selection = scene->getSelection();

  scene->camera.begin();
  for (SceneObject* element : selection) {
    if (element->screen_space)
      continue;

    glm::vec3 pos = element->getGlobalPosition();
    for (int axis = 0; axis < 3; axis++) {
      ofSetColor(axisColor(axis));
      ofDrawArrow(pos, pos + axisVector(axis) * gizmo_length, gizmo_length * 0.1f);
    }
  }
  scene->camera.end();

  for (SceneObject* element : selection) {
    if (!element->screen_space)
      continue;

    glm::vec3 pos = element->getGlobalPosition();
    pos.z = 0;
    for (int axis = 0; axis < 2; axis++) {
      ofSetColor(axisColor(axis));
      ofDrawArrow(pos, pos + axisVector(axis) * gizmo_length_2d, 10.0f);
    }
  }

  ofPopStyle();
}

glm::vec3 TransformTool::axisVector(int axis) const
{
  if (axis == 0)
    return glm::vec3(1, 0, 0);
  if (axis == 1)
    return glm::vec3(0, 1, 0);
  return glm::vec3(0, 0, 1);
}

void TransformTool::update()
{
	if (!is_transforming)
		syncScaleSlider();
}

void TransformTool::syncScaleSlider()
{
	SceneObject * element = scene->getSingleSelection();
	if (!element)
  {
		const std::vector<SceneObject *> selection = scene->getSelection();
		if (selection.empty())
			return;
		element = selection.front();
	}

    updating_scale_slider = true;
    gui->scale = element->getScale().x;
	  last_scale_value = gui->scale;
    updating_scale_slider = false;
}

void TransformTool::onScaleChanged(float & value)
{
	if (updating_scale_slider || last_scale_value <= 0)
		return;

	float factor = value / last_scale_value;
	for (SceneObject * element : scene->getSelection())
		element->setScale(element->getScale() * factor);

	last_scale_value = value;
}

ofColor TransformTool::axisColor(int axis) const
{
  if (axis == 0)
    return ofColor(230, 50, 50);
  if (axis == 1)
    return ofColor(50, 200, 50);
  return ofColor(50, 100, 240);
}

bool TransformTool::getAxisOnScreen(const SceneObject & element, int axis, glm::vec2 & start, glm::vec2 & end) const
{
  if (element.screen_space) {
    if (axis == 2)
      return false;

    glm::vec3 pos = element.getGlobalPosition();
    start = glm::vec2(pos.x, pos.y);
    end = start + glm::vec2(axisVector(axis)) * gizmo_length_2d;
    return true;
  }

  glm::vec3 pos = element.getGlobalPosition();
  glm::vec3 to_element = pos - scene->camera.getGlobalPosition();
  if (glm::dot(to_element, scene->camera.getLookAtDir()) <= 0)
    return false;

  start = glm::vec2(scene->camera.worldToScreen(pos));
  end = glm::vec2(scene->camera.worldToScreen(pos + axisVector(axis) * gizmo_length));
  return true;
}

int TransformTool::hitTestGizmo(int x, int y) const
{
  glm::vec2 mouse(x, y);
  int best_axis = -1;
  float best_distance = gizmo_pick_radius;

  for (SceneObject* element : scene->getSelection())
  {
    for (int axis = 0; axis < 3; axis++) {
      glm::vec2 start;
      glm::vec2 end;
      if (!getAxisOnScreen(*element, axis, start, end))
        continue;

      glm::vec2 segment = end - start;
      float length_squared = glm::dot(segment, segment);
      if (length_squared < 1.0f)
        continue;

      float t = glm::dot(mouse - start, segment) / length_squared;
      t = ofClamp(t, 0.0f, 1.0f);
      float distance = glm::distance(mouse, start + segment * t);

      if (distance <= best_distance) {
        best_distance = distance;
        best_axis = axis;
      }
    }
  }

  return best_axis;
}

void TransformTool::translateAlongAxis(SceneObject & element, float dx, float dy)
{
  glm::vec2 start;
  glm::vec2 end;
  if (!getAxisOnScreen(element, active_axis, start, end))
    return;

  glm::vec2 segment = end - start;
  float length_squared = glm::dot(segment, segment);
  if (length_squared < 1.0f)
    return;

  float length = element.screen_space ? gizmo_length_2d : gizmo_length;
  float amount = glm::dot(glm::vec2(dx, dy), segment) / length_squared * length;
  element.setPosition(element.getPosition() + axisVector(active_axis) * amount);
}

void TransformTool::applyTransform(float dx, float dy)
{
  for (SceneObject* element : scene->getSelection())
  {
    switch (transform_mode) {
	    case TransformMode::Translate: {
		    if (element->screen_space) {
			    glm::vec3 pos = element->getPosition();
			    element->setPosition(pos.x + dx, pos.y + dy, pos.z);
		    } else {
			    glm::vec3 screen = scene->camera.worldToScreen(element->getGlobalPosition());
			    glm::vec3 target = scene->camera.screenToWorld(glm::vec3(screen.x + dx, screen.y + dy, screen.z));
			    element->setGlobalPosition(target);
		    }
		    break;
	    }

      case TransformMode::TranslateAxis:
        translateAlongAxis(*element, dx, dy);
        break;

      case TransformMode::Rotate:
        element->rotateDeg(dx * rotate_speed, rotate_axis);
        if (rotate_axis.z != 0)
          element->rotation_z += dx * rotate_speed;
        break;

      case TransformMode::Scale: {
        glm::vec3 scale = element->getScale();
        float factor = 1.0f + dx * scale_speed;
        glm::vec3 new_scale = scale * factor;
        new_scale.x = std::max(new_scale.x, min_scale);
        new_scale.y = std::max(new_scale.y, min_scale);
        new_scale.z = std::max(new_scale.z, min_scale);
        element->setScale(new_scale);
        break;
      }
    }
  }
}

void TransformTool::beginHistory() 
{
	transforming_elements.clear();
	transform_before.clear();

  for (SceneObject* element : scene->getSelection()) 
  {
		transforming_elements.push_back(element);
		transform_before.push_back(TransformAction::capture(*element));
  }
}

void TransformTool::commitHistory() 
{
	if (!history || transforming_elements.empty())
		return;

  std::vector<TransformState> transform_after;
	bool changed = false;

  for (size_t i = 0; i < transforming_elements.size(); i++) 
  { 
    TransformState state = TransformAction::capture(*transforming_elements[i]);
	  if (!TransformAction::isSame(state, transform_before[i]))
		  changed = true;
	  transform_after.push_back(state);
  }
	
  if (changed)
	  history->push(std::make_unique<TransformAction>
      (transforming_elements, transform_before, transform_after));
}
