#include "tools/selecttool.h"


void SelectTool::setup(Scene* scene, History* history)
{
  this->scene = scene;
	this->history = history;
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

    transforming_elements.clear();
	  transform_before.clear();
    
    for (auto & element : scene->elements)
    {
		  if (element->selected) 
      {
        transforming_elements.push_back(element.get());
			  transform_before.push_back({ element->getPosition(), 
          element->rotation_z, element->getScale() });
      }
    }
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

    std::vector<TransformState> transform_after;
	  for (auto * element : transforming_elements)
      transform_after.push_back({ element->getPosition(),
        element->rotation_z, element->getScale() });
    
    bool changed = false;
	  for (size_t i = 0; i < transform_before.size(); i++) 
    {
      if (transform_before[i].position != transform_after[i].position || 
        transform_before[i].rotation_z != transform_after[i].rotation_z || 
        transform_before[i].scale != transform_after[i].scale) 
      {
			  changed = true;
		    break;
      }
    }

    if (changed && history)
      history->push(std::make_unique<TransformAction>(transforming_elements, transform_before, transform_after));
	ofLog() << "<changed: " << changed << ", history: " << (history != nullptr) << ", nb elements: " << transforming_elements.size() << ">";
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
