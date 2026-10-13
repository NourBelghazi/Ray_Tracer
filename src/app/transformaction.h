//Action annulable qui mémorise la transformation des élements avant et après une modification.

#pragma once

#include "ofMain.h"
#include "app/action.h"
#include "scene/sceneobject.h"
#include <vector>

struct TransformState
{
	glm::vec3 position;
	glm::quat orientation;
	glm::vec3 scale;
	float rotation_z;
	ofColor fill_color;
	bool visible;
	std::string name;
};

class TransformAction : public Action 
{

public:
	TransformAction(std::vector<SceneObject *> elements,
		              std::vector<TransformState> before,
		              std::vector<TransformState> after);

  void undo() override;
	void redo() override;

  static TransformState capture(const SceneObject & element);
	static bool isSame(const TransformState & a, const TransformState & b);

private:
	void apply(const std::vector<TransformState> & states);

	std::vector<SceneObject *> elements;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

};
