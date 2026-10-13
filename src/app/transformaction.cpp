//Action annulable qui mémorise la transformation des élements avant et après une modification.


#include "app/transformaction.h"


TransformAction::TransformAction(std::vector<SceneObject *> elements,
		                             std::vector<TransformState> before,
		                             std::vector<TransformState> after)
	: elements(std::move(elements))
	, before(std::move(before))
	, after(std::move(after)) {}

	void TransformAction::undo() { apply(before); }
  void TransformAction::redo() { apply(after); }

  TransformState TransformAction::capture(const SceneObject & element)
  {
		TransformState state;
		state.position = element.getPosition(),
		state.orientation = element.getOrientationQuat(),
		state.scale = element.getScale(),
		state.rotation_z = element.rotation_z;
		state.fill_color = element.getFillColor();
		state.visible = element.visible;
		state.name = element.name;
		return state;
	}

  bool TransformAction::isSame(const TransformState & a, const TransformState & b)
  {
	  return a.position == b.position && 
           a.orientation == b.orientation && 
           a.scale == b.scale && 
           a.rotation_z == b.rotation_z &&
            a.fill_color == b.fill_color &&
            a.visible == b.visible &&
            a.name == b.name;
  }

  void TransformAction::apply(const std::vector<TransformState> & states) 
  {
	  if (states.size() != elements.size())
		  return;

	  for (size_t i = 0; i < elements.size(); i++) {
      SceneObject * element = elements[i];
		  const TransformState & state = states[i];

      element->setPosition(state.position);
		  element->setOrientation(state.orientation);
		  element->setScale(state.scale);
	    element->rotation_z = state.rotation_z;
		  element->setFillColor(state.fill_color);
		  element->visible = state.visible;
		  element->name = state.name;
	  }
  }
  
