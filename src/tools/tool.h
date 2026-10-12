#pragma once

#include "ofMain.h"
#include "ui/cursortype.h"

class Tool
{
public:

  virtual ~Tool() = default;

  virtual std::string getName() const = 0;
  virtual std::string getUsageHint() const = 0;
  virtual CursorType getCursor(int x, int y) const = 0;

  virtual void activate() {}
  virtual void deactivate() {}
  virtual void mousePressed(int x, int y, int button) {}
  virtual void mouseReleased(int x, int y, int button) {}
  virtual void mouseScrolled(int x, int y, float scroll_x, float scroll_y) {}
  virtual void mouseDragged(int x, int y, int button) {}
  virtual void keyReleased(int key) {}
  virtual void drawOverlay() {}
};
