#include "tools/selecttool.h"
#include "scene/2d/element2d.h"

void SelectTool::setup(Scene* scene)
{
  this->scene = scene;
}

void SelectTool::mousePressed(int x, int y, int button)
{
  if (button != 0)
    return;

  last_mouse_x = x;
  last_mouse_y = y;

  SceneObject * hit = hitTest(x, y);

  if (hit && hit->selected) {
	  is_transforming = true;

    if (ofGetKeyPressed('r') || ofGetKeyPressed('R'))
		  transform_mode = TransformMode::Rotate;
	  else if (ofGetKeyPressed('s') || ofGetKeyPressed('S'))
		  transform_mode = TransformMode::Scale;
	  else
		  transform_mode = TransformMode::Translate;
  } 
  else {
    is_selecting = true;
    selection_x = x;
    selection_y = y;
  }
}

void SelectTool::mouseDragged(int x, int y, int button) 
{ 
  if (!is_transforming)
		return;

  float dx = x - last_mouse_x;
  float dy = y - last_mouse_y;

  applyTransform(dx, dy);

  last_mouse_x = x;
  last_mouse_y = y;
}

void SelectTool::mouseReleased(int x, int y, int button)
{
  if (button != 0)
    return;

  if (is_transforming) { 
    is_transforming = false;
	  return;
  }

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

SceneObject * SelectTool::hitTest(int x, int y) const { 
  for (auto it = scene->elements.rbegin(); it != scene->elements.rend(); ++it) {
		if (auto * el2d = dynamic_cast<Element2D *>(it->get())) {
      if (el2d->containsPoint(glm::vec2(x, y)))
		  return it->get();
		}
  }
  return nullptr;
}

void SelectTool::applyTransform(float dx, float dy) {
	for (auto & element : scene->elements) { 
    if (!element->selected)
			continue;

    switch (transform_mode) {
      case TransformMode::Translate: {
        glm::vec3 pos = element->getPosition();
        element->setPosition(pos.x + dx, pos.y + dy, pos.z);
        break;
	    }

      case TransformMode::Rotate:
        element->rotateDeg(dx * rotate_speed, glm::vec3(0, 0, 1));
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
