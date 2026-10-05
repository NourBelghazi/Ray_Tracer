#include "transformaction.h"


TransformAction::TransformAction(std::vector<SceneObject *> elements,
		                             std::vector<TransformState> before,
		                             std::vector<TransformState> after)
	: elements(std::move(elements))
	, before(std::move(before))
	, after(std::move(after)) {}

	void TransformAction::undo() { apply(before); }
  void TransformAction::redo() { apply(after); }

  void TransformAction::apply(const std::vector<TransformState> & states) 
  {
	  for (size_t i = 0; i < elements.size(); i++) {
      SceneObject * element = elements[i];
		  const TransformState & state = states[i];

      element->setPosition(state.position);
		  element->setScale(state.scale);

      float delta = state.rotation_z - element->rotation_z;
		  element->rotateDeg(delta, glm::vec3(0, 0, 1));
	    element->rotation_z = state.rotation_z;
	  }
  }
  
  