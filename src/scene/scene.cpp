#include "scene/scene.h"
#include "scene/2d/image.h"
#include "scene/3d/model.h"
#include "scene/2d/element2d.h"

namespace
{
  void visitChildren(const SceneObject& parent, int depth, const Scene::Visitor& visit, bool visible_only)
  {
    for (const auto& child : parent.getChildren()) {
      if (visible_only && !child->visible)
        continue;

      visit(*child, depth);
      visitChildren(*child, depth + 1, visit, visible_only);
    }
  }
}

void Scene::setup()
{
  offset_vertical = 32;
  offset_horizontal = 32;

  image_width = 256;
  image_height = 256;

  //set up la camera pour regarder vers l'origine de la scène
  camera.setPosition(50, 50, 100);
  camera.lookAt(glm::vec3(0, 0, 0));
}

SceneObject* Scene::add(std::unique_ptr<SceneObject> object, SceneObject* parent)
{
  created_count++;
  if (object->name.empty())
    object->name = object->getTypeName() + " " + ofToString(created_count);

  SceneObject& destination = parent ? *parent : root;
  return destination.addChild(std::move(object));
}

void Scene::deleteSelectedElements()
{
  root.removeSelectedDescendants();
}

std::vector<DeletedEntry> Scene::detachSelection() {
	std::vector<DeletedEntry> entries;
	for (SceneObject * object : getSelection()) {
		SceneObject * parent = object->getParentObject();
		if (!parent)
			continue;

		DeletedEntry entry;
		entry.parent = parent;
		entry.index = parent->indexOfChild(object);
		entry.object = object;
		entry.owned = parent->detachChild(object);
		entries.push_back(std::move(entry));
	}
	return entries;
}

GroupResult Scene::groupSelection()
{
	GroupResult result;
	const std::vector<SceneObject *> selection = getSelection();
	if (selection.size() < 2)
		return result;

	const bool space = selection.front()->screen_space;
	for (SceneObject * object : selection) {
		if (object->screen_space != space) {
			ofLogNotice() << "<group: impossible de melanger 2D et 3D>";
			return result;
		}
	}

	SceneObject * group = add(std::make_unique<Group>());
	group->screen_space = space;
	result.group = group;

	for (SceneObject * object : selection) {
		object->selected = false;
		SceneObject * parent = object->getParentObject();
		result.entries.push_back({ object, parent, parent->indexOfChild(object) });
		group->addChild(parent->detachChild(object));
	}
	group->selected = true;
	return result;
}

std::vector<UngroupedEntry> Scene::ungroupSelection() {
	std::vector<UngroupedEntry> results;

	for (SceneObject * object : getSelection()) {
		Group * group = dynamic_cast<Group *>(object);
		if (!group)
			continue;

		UngroupedEntry entry;
		entry.group = group;
		entry.parent = group->getParentObject();
		entry.group_index = entry.parent->indexOfChild(group);

		while (!group->getChildren().empty()) {
			SceneObject * child = group->getChildren().front().get();
			child->selected = true;
			entry.children.push_back(child);
			entry.parent->addChild(group->detachChild(child));
		}

		entry.owned = entry.parent->detachChild(group);
		results.push_back(std::move(entry));
	}
	return results;
}

std::vector<MoveEntry> Scene::moveSelection(int offset)
{
	std::vector<SceneObject *> selection = getSelection();
	std::vector<MoveEntry> moves;

  if (offset > 0)
		std::reverse(selection.begin(), selection.end());

  for (SceneObject * object : selection)
  {
	  if (!object)
		  continue;
	  SceneObject * parent = object->getParentObject();
	  if (!parent)
		  continue;

    const auto & siblings = parent->getChildren();
	  int index = 0;
	  while (siblings[index].get() != object)
		  index++;

    int target = -1;
	  Element2D * element = dynamic_cast<Element2D *>(object);

    if (element)
    {
		  const ofRectangle bounds = element->getScreenBounds();
		  for (int i = index + offset; i >= 0 && i < static_cast<int>(siblings.size()); i += offset)
      {
			  if (siblings[i]->visible && siblings[i]->isInside(bounds))
        {
				  target = i;
				  break;
			  }
      }
	  }
	  else if (object->screen_space)
    {
	    target = index + offset;
	  }

    if (target != -1) {
		  parent->moveChildTo(object, target);
		  moves.push_back({ parent, object, index, target });
	  }
  }
  return moves;
}

void Scene::forEach(const Visitor& visit) const
{
  visitChildren(root, 0, visit, false);
}

void Scene::forEachVisible(const Visitor& visit) const
{
  visitChildren(root, 0, visit, true);
}

size_t Scene::count() const
{
  size_t total = 0;
  forEach([&total](SceneObject&, int) { total++; });
  return total;
}

std::vector<SceneObject*> Scene::getSelection() const
{
  std::vector<SceneObject*> selection;
  forEach([&selection](SceneObject& object, int) {
    if (object.selected)
      selection.push_back(&object);
  });
  return selection;
}

SceneObject* Scene::getSingleSelection() const
{
  const std::vector<SceneObject*> selection = getSelection();
  return selection.size() == 1 ? selection.front() : nullptr;
}

bool Scene::hasElementAt(int x, int y) const
{
  const ofRectangle point(x, y, 1, 1);
  return root.isInside(point);
}

void Scene::selectInside(const ofRectangle& area)
{
  for (const auto& element : root.getChildren()) {
    if (element->visible && element->isInside(area))
      element->selected = true;
  }
}

void Scene::clearSelection()
{
  forEach([](SceneObject& object, int) { object.selected = false; });
}

SceneObject * Scene::loadModel(const string & file_path)
{
	auto model = std::make_unique<Model>();

	model->model->setScaleNormalization(false);
	if (!model->model->load(file_path))
		return nullptr;

	model->model->setRotation(0, 180, 0, 0, 1);

	glm::vec3 size = model->model->getSceneMax() - model->model->getSceneMin();
	float diagonal = glm::length(size);
	if (diagonal > 0) {
		float f = 50.0f / diagonal;
		model->model->setScale(f, f, f);
	}

	// pose le modele sur le sol (grille, y = 0) : point le plus bas des 8 coins
	// de sa boite englobante, puis on le remonte de -min.y
	const glm::mat4 matrix = model->model->getModelMatrix();
	const glm::vec3 scene_min = model->model->getSceneMin();
	const glm::vec3 scene_max = model->model->getSceneMax();
	float lowest = std::numeric_limits<float>::max();
	for (int i = 0; i < 8; i++) {
		const glm::vec3 corner(
			(i & 1) ? scene_max.x : scene_min.x,
			(i & 2) ? scene_max.y : scene_min.y,
			(i & 4) ? scene_max.z : scene_min.z);
		lowest = std::min(lowest, (matrix * glm::vec4(corner, 1.0f)).y);
	}
	if (std::isfinite(lowest))
		model->setPosition(0.0f, -lowest, 0.0f);

	model->camera = &camera;
	model->name = ofFilePath::getBaseName(file_path);

	return add(std::move(model));
}

void Scene::drawTreeForPicking(const SceneObject & object, bool screen_space, bool behind) const {
	if (!object.visible)
		return;

	// en 2D, on ne dessine que la couche demandee (derriere ou devant la 3D)
	const bool right_layer = !screen_space || object.isBehind3D() == behind;
	if (object.screen_space == screen_space && right_layer)
		object.drawForPicking();

	for (const auto & child : object.getChildren())
		drawTreeForPicking(*child, screen_space, behind);
}

SceneObject * Scene::pickAt(int x, int y) {
	const int width = ofGetWidth();
	const int height = ofGetHeight();
	if (x < 0 || y < 0 || x >= width || y >= height)
		return nullptr;

	if (!pick_fbo.isAllocated() || pick_fbo.getWidth() != width || pick_fbo.getHeight() != height) {
		ofFboSettings settings;
		settings.width = width;
		settings.height = height;
		settings.internalformat = GL_RGBA;
		settings.useDepth = true;
		settings.numSamples = 0;
		pick_fbo.allocate(settings);
	}

	const auto & elements = root.getChildren();

	auto setPickColor = [](int id) {
		ofSetColor((id >> 16) & 255, (id >> 8) & 255, id & 255);
	};

	ofPushStyle();
	ofDisableAlphaBlending();
	ofDisableAntiAliasing();
	ofDisableLighting();
	ofFill();

	pick_fbo.begin();
	ofClear(0, 0, 0, 0);

	// meme ordre que le rendu : 2D derriere, puis 3D, puis 2D devant
	for (size_t i = 0; i < elements.size(); i++) {
		setPickColor(static_cast<int>(i) + 1);
		drawTreeForPicking(*elements[i], true, true);
	}

	camera.begin();
	ofEnableDepthTest();
	for (size_t i = 0; i < elements.size(); i++) {
		setPickColor(static_cast<int>(i) + 1);
		drawTreeForPicking(*elements[i], false);
	}
	ofDisableDepthTest();
	camera.end();

	for (size_t i = 0; i < elements.size(); i++) {
		setPickColor(static_cast<int>(i) + 1);
		drawTreeForPicking(*elements[i], true, false);
	}

	pick_fbo.end();

	ofEnableAntiAliasing();
	ofPopStyle();

	ofPixels pixels;
	pick_fbo.readToPixels(pixels);
	pick_fbo.readToPixels(pixels);
	glPixelStorei(GL_PACK_ALIGNMENT, 4); 
	ofColor color = pixels.getColor(x, y);
	int id = color.r * 256 * 256 + color.g * 256 + color.b;

	if (id <= 0 || id > static_cast<int>(elements.size()))
		return nullptr;
	return elements[id - 1].get();
}
