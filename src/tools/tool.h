#pragma once

#include "ofMain.h"

class Tool
{
public:

  virtual ~Tool() = default;

  virtual void activate() {}
  virtual void deactivate() {}
  virtual void mousePressed(int x, int y, int button) {}
  virtual void mouseReleased(int x, int y, int button) {}
  virtual void mouseScrolled(int x, int y, float scroll_x, float scroll_y) {}
  virtual void mouseDragged(int x, int y, int button) {}
  virtual void keyReleased(int key) {}
  virtual void drawOverlay() {}
};
