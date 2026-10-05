#pragma once

#include "ofMain.h"
#include "action.h"
#include "scene/sceneobject.h"
#include <vector>

struct TransformState 
{
	glm::vec3 position;
	float rotation_z;
	glm::vec3 scale;
};

class TransformAction : public Action 
{
public:
	TransformAction(std::vector<SceneObject *> elements,
		std::vector<TransformState> before,
		std::vector<TransformState> after);

  void undo() override;
	void redo() override;

private:
	std::vector<SceneObject *> elements;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

  void apply(const std::vector<TransformState> & states);
};