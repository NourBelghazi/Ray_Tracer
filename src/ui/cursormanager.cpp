#include "ui/cursormanager.h"
#include "ofAppGLFWWindow.h"
#include <GLFW/glfw3.h>

namespace
{
  int toGlfwShape(CursorType type)
  {
    switch (type) {
      case CursorType::Arrow:          return GLFW_ARROW_CURSOR;
      case CursorType::Hand:           return GLFW_POINTING_HAND_CURSOR;
      case CursorType::Crosshair:      return GLFW_CROSSHAIR_CURSOR;
      case CursorType::ResizeDiagonal: return GLFW_RESIZE_NWSE_CURSOR;
      case CursorType::Move:           return GLFW_RESIZE_ALL_CURSOR;
      case CursorType::NotAllowed:     return GLFW_NOT_ALLOWED_CURSOR;
    }
    return GLFW_ARROW_CURSOR;
  }

  constexpr std::array<CursorType, 6> all_cursor_types = {
    CursorType::Arrow,
    CursorType::Hand,
    CursorType::Crosshair,
    CursorType::ResizeDiagonal,
    CursorType::Move,
    CursorType::NotAllowed };
}

void CursorManager::setup()
{
  auto* glfw_window = dynamic_cast<ofAppGLFWWindow*>(ofGetWindowPtr());
  if (!glfw_window)
    return;

  window = glfw_window->getGLFWWindow();
  for (CursorType type : all_cursor_types)
    cursors[type] = glfwCreateStandardCursor(toGlfwShape(type));
}

void CursorManager::apply(CursorType type)
{
  if (!window || type == current)
    return;

  glfwSetCursor(window, cursors[type]);
  current = type;
}
