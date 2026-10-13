#pragma once

#include "ofMain.h"
#include "scene/sceneobject.h"
#include "scene/group.h"

class Scene
{
public:

  using Visitor = std::function<void(SceneObject& object, int depth)>;

  int image_width;
  int image_height;

  int offset_vertical;
  int offset_horizontal;

  ofCamera camera;

  void setup();

  SceneObject* add(std::unique_ptr<SceneObject> object, SceneObject* parent = nullptr);
  void deleteSelectedElements();
  void loadModel(const string& file_path);
  void groupSelection();
  void ungroupSelection();
  void moveSelection(int offset);

  void forEach(const Visitor& visit) const;
  void forEachVisible(const Visitor& visit) const;
  size_t count() const;

  std::vector<SceneObject*> getSelection() const;
  SceneObject* getSingleSelection() const;
  bool hasElementAt(int x, int y) const;
  void selectInside(const ofRectangle& area);
  void clearSelection();

private:

  Group root;
  size_t created_count = 0;
};
