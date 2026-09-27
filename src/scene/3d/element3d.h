#pragma once

#include "ofMain.h"
#include "scene/sceneobject.h"

class Element3D : public SceneObject
{
public:

  Element3D()
  {
    screen_space = false;
  }
};
