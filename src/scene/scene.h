#pragma once

#include "ofMain.h"
#include "scene/sceneobject.h"

class Scene
{
public:

  int image_width;
  int image_height;

  int offset_vertical;
  int offset_horizontal;

  std::vector<std::unique_ptr<SceneObject>> elements;
  ofCamera camera;

  void setup();
  void clearSelection();
  void deleteSelectedElements();
  void loadModel(const string& file_path);
};
