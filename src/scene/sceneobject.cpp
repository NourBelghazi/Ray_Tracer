#include "scene/sceneobject.h"

SceneObject::SceneObject(const SceneObject& other)
  : ofNode(other),
    name(other.name),
    selected(other.selected),
    visible(other.visible),
    screen_space(other.screen_space),
    fill_color(other.fill_color)
{
}

void SceneObject::setFillColor(const ofColor& color)
{
  fill_color = color;
}

const ofColor & SceneObject::getFillColor() const
{
  return fill_color;
}

SceneObject* SceneObject::addChild(std::unique_ptr<SceneObject> child)
{
  child->setParent(*this, true);
  children.push_back(std::move(child));
  return children.back().get();
}

std::unique_ptr<SceneObject> SceneObject::detachChild(SceneObject* child)
{
  auto found = std::find_if(children.begin(), children.end(),
    [child](const std::unique_ptr<SceneObject>& candidate) { return candidate.get() == child; });

  if (found == children.end())
    return nullptr;

  std::unique_ptr<SceneObject> detached = std::move(*found);
  children.erase(found);
  detached->clearParent(true);
  return detached;
}

void SceneObject::moveChildTo(SceneObject * child, int new_index)
{
	auto found = std::find_if(children.begin(), children.end(),
		[child](const std::unique_ptr<SceneObject> & candidate) { return candidate.get() == child; });

  if (found == children.end())
		return;
  if (new_index < 0 || new_index >= static_cast<int>(children.size()))
	  return;

  std::unique_ptr<SceneObject> moving = std::move(*found);
  children.erase(found);
  children.insert(children.begin() + new_index, std::move(moving));
}

void SceneObject::insertChild(std::unique_ptr<SceneObject> child, int index) {
	child->setParent(*this, true);
	index = std::max(0, std::min(index, static_cast<int>(children.size())));
	children.insert(children.begin() + index, std::move(child));
}

int SceneObject::indexOfChild(const SceneObject * child) const {
	for (size_t i = 0; i < children.size(); i++)
		if (children[i].get() == child)
			return static_cast<int>(i);
	return -1;
}

void SceneObject::removeSelectedDescendants()
{
  children.erase(
    std::remove_if(children.begin(), children.end(),
      [](const std::unique_ptr<SceneObject>& child) { return child->selected; }),
    children.end());

  for (auto& child : children)
    child->removeSelectedDescendants();
}

SceneObject* SceneObject::getParentObject() const
{
  return dynamic_cast<SceneObject*>(getParent());
}

const std::vector<std::unique_ptr<SceneObject>>& SceneObject::getChildren() const
{
  return children;
}
