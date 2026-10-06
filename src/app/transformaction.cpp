#include "app/transformaction.h"


TransformAction::TransformAction(std::vector<SceneObject *> elements,
		                             std::vector<TransformState> before,
		                             std::vector<TransformState> after)
	: elements(std::move(elements))
	, before(std::move(before))
	, after(std::move(after)) {}

	void TransformAction::undo() { apply(before); }
  void TransformAction::redo() { apply(after); }

  TransformState TransformAction::capture(const SceneObject & element) { 
    return {element.getPosition(), 
            element.getOrientationQuat(), 
            element.getScale(), 
            element.rotation_z
	  };
  }

  bool TransformAction::isSame(const TransformState & a, const TransformState & b)
  {
	  return a.position == b.position && 
      a.orientation == b.orientation && 
      a.scale == b.scale && 
      a.rotation_z == b.rotation_z;
  }

  void TransformAction::apply(const std::vector<TransformState> & states) 
  {
	  for (size_t i = 0; i < elements.size(); i++) {
      SceneObject * element = elements[i];
		  const TransformState & state = states[i];

      element->setPosition(state.position);
		  element->setOrientation(state.orientation);
		  element->setScale(state.scale);
	    element->rotation_z = state.rotation_z;
	  }
  }
  
  