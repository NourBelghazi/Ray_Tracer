#pragma once

#include "ofMain.h"
#include "scene/sceneobject.h"
#include "scene/group.h"
#include "scene/camera.h"

struct DeletedEntry {
	SceneObject * parent = nullptr; 
	int index = 0; 
	SceneObject * object = nullptr; 
	std::unique_ptr<SceneObject> owned; 
};

struct MoveEntry {
	SceneObject * parent = nullptr;
	SceneObject * object = nullptr;
	int from = 0; 
	int to = 0; 
};

struct GroupedEntry {
	SceneObject * object = nullptr;
	SceneObject * old_parent = nullptr;
	int old_index = 0;
};

struct GroupResult {
	SceneObject * group = nullptr; 
	std::vector<GroupedEntry> entries;
};

struct UngroupedEntry {
	SceneObject * group = nullptr;
	SceneObject * parent = nullptr; 
	int group_index = 0; 
	std::unique_ptr<SceneObject> owned; 
	std::vector<SceneObject *> children; 
};

class Scene
{
public:

  using Visitor = std::function<void(SceneObject& object, int depth)>;

  int image_width;
  int image_height;

  int offset_vertical;
  int offset_horizontal;

  Camera camera;

  void setup();

  SceneObject* add(std::unique_ptr<SceneObject> object, SceneObject* parent = nullptr);
  void deleteSelectedElements();
  std::vector<DeletedEntry> detachSelection();
  SceneObject * loadModel(const string & file_path);
  GroupResult groupSelection();
  std::vector<UngroupedEntry> ungroupSelection();
  std::vector<MoveEntry> moveSelection(int offset);
  void forEach(const Visitor& visit) const;
  void forEachVisible(const Visitor& visit) const;
  size_t count() const;

  std::vector<SceneObject*> getSelection() const;
  SceneObject* getSingleSelection() const;
  SceneObject * pickAt(int x, int y);
  bool hasElementAt(int x, int y) const;
  void selectInside(const ofRectangle& area);
  void clearSelection();

private:

  Group root;
  size_t created_count = 0;
  ofFbo pick_fbo;
  void drawTreeForPicking(const SceneObject & object, bool screen_space, bool behind = false) const;
};
