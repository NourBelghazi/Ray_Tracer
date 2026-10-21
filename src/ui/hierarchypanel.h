#pragma once

#include "ofMain.h"
#include "scene/scene.h"

class HierarchyPanel
{
public:

  void setup(Scene& scene);
  void place(const glm::vec2& top_left, float width);
  void draw() const;
  bool contains(int x, int y) const;
  void mousePressed(int x, int y, int button);
  ofRectangle getShape() const;

private:

  struct Row
  {
    SceneObject* object;
    int depth;
  };

  static constexpr float header_height = 18.0f;
  static constexpr float row_height = 16.0f;
  static constexpr float indent = 12.0f;

  const std::vector<std::string> usage_hints = {
    "Clic : sélectionner",
    "Clic droit : masquer",
    "G : grouper la sélection",
    "    (éléments de même type)",
    "U : dégrouper" };

  Scene* scene = nullptr;
  glm::vec2 top_left;
  float width = 200.0f;

  std::vector<Row> collectRows() const;
  ofRectangle getRowRect(size_t index) const;
  std::optional<Row> findRowAt(int x, int y) const;
  std::string describe(const Row& row) const;
  void drawHeader() const;
  void drawRows(const std::vector<Row>& rows) const;
};
