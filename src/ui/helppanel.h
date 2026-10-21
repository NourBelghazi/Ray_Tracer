#pragma once

#include "ofMain.h"

// Aide : liste des groupes a gauche ; le groupe survole s'affiche a droite
class HelpPanel
{
public:

  void setup();
  void place(const glm::vec2& bottom_left);
  void update(int x, int y);
  void draw() const;
  bool contains(int x, int y) const;
  ofRectangle getShape() const;

private:

  struct Entry
  {
    std::string key;    // touche ou geste, ex. "Ctrl+Z"
    std::string text;   // ce que ca fait
  };

  struct Group
  {
    std::string title;
    std::vector<Entry> entries;
  };

  std::vector<Group> groups;
  int current = 0;
  glm::vec2 bottom_left;
  float list_width = 0.0f;
  float key_width = 0.0f;
  float text_width = 0.0f;
  size_t max_entries = 0;
  const float row_height = 22.0f;

  void add(const std::string& title, const std::vector<Entry>& entries);
  ofRectangle getGroupShape(int index) const;
  ofRectangle getContentShape() const;
};
