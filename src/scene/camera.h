#pragma once

#include "ofMain.h"
#include <set>

class Camera : public ofCamera
{
public:

  float move_speed = 100.0f;
  float roll_speed = 90.0f;
  float look_sensitivity = 0.2f;

  void update();
  bool keyPressed(int key);
  bool keyReleased(int key);
  void mousePressed(int x, int y, int button);
  void mouseReleased(int x, int y, int button);
  void mouseDragged(int x, int y, int button);
  bool isFlying() const;

private:

  bool flying = false;
  int last_mouse_x = 0;
  int last_mouse_y = 0;
  std::set<int> held_keys;

  bool isHeld(int key) const;
  static int normalizeKey(int key);
};
