#pragma once

#include "ofMain.h"
#include "ui/cursortype.h"

struct GLFWwindow;
struct GLFWcursor;

class CursorManager
{
public:

  void setup();
  void apply(CursorType type);

private:

  GLFWwindow* window = nullptr;
  std::map<CursorType, GLFWcursor*> cursors;
  CursorType current = CursorType::Arrow;
};
