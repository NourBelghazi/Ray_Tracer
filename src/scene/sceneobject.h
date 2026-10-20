#pragma once

#include "ofMain.h"

class SceneObject : public ofNode
{
public:

  std::string name;
  bool selected = false;
  bool visible = true;
  bool screen_space = true;
  bool behind_3d = false;   // elements 2D : dessines derriere les elements 3D
  float rotation_z = 0.0f;

  SceneObject() = default;
  SceneObject(const SceneObject& other);
  SceneObject& operator=(const SceneObject& other) = delete;
  virtual ~SceneObject() = default;

  virtual std::string getTypeName() const = 0;
  virtual void drawSelection() const = 0;
  virtual bool isInside(const ofRectangle& area) const = 0;
  virtual std::unique_ptr<SceneObject> clone() const { return nullptr; }
  virtual void drawForPicking() const { draw(); }
  virtual void setFillColor(const ofColor& color);
  bool isBehind3D() const;
  const ofColor & getFillColor() const;

  SceneObject* addChild(std::unique_ptr<SceneObject> child);
  std::unique_ptr<SceneObject> detachChild(SceneObject* child);

  void moveChildTo(SceneObject * child, int new_index);
  void insertChild(std::unique_ptr<SceneObject> child, int index);
  int indexOfChild(const SceneObject * child) const;
  void removeSelectedDescendants();
  void setParentKeepGlobal(ofNode & new_parent);

  SceneObject* getParentObject() const;
  const std::vector<std::unique_ptr<SceneObject>>& getChildren() const;

protected:

  ofColor fill_color = ofColor::white;

private:

  std::vector<std::unique_ptr<SceneObject>> children;
};
