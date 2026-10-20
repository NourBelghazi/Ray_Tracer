#include "scene/camera.h"

void Camera::update()
{
  if (!flying)
    return;

  const float delta = ofGetLastFrameTime();
  const float step = move_speed * delta;

  glm::vec3 direction(0, 0, 0);
  if (isHeld('w'))
    direction += getLookAtDir();
  if (isHeld('s'))
    direction -= getLookAtDir();
  if (isHeld('d'))
    direction += getSideDir();
  if (isHeld('a'))
    direction -= getSideDir();
  if (isHeld('r'))
    direction += getUpDir();
  if (isHeld('f'))
    direction -= getUpDir();

  if (glm::length(direction) > 0)
    move(glm::normalize(direction) * step);

  if (isHeld('q'))
    rollDeg(roll_speed * delta);
  if (isHeld('e'))
    rollDeg(-roll_speed * delta);
}

bool Camera::keyPressed(int key)
{
  if (!flying)
    return false;

  held_keys.insert(normalizeKey(key));
  return true;
}

bool Camera::keyReleased(int key)
{
  return held_keys.erase(normalizeKey(key)) > 0;
}

void Camera::mousePressed(int x, int y, int button)
{
  if (button != OF_MOUSE_BUTTON_RIGHT)
    return;

  flying = true;
  last_mouse_x = x;
  last_mouse_y = y;
}

void Camera::mouseReleased(int x, int y, int button)
{
  if (button != OF_MOUSE_BUTTON_RIGHT)
    return;

  flying = false;
}

void Camera::mouseDragged(int x, int y, int button)
{
  if (!flying || button != OF_MOUSE_BUTTON_RIGHT)
    return;

  const float dx = x - last_mouse_x;
  const float dy = y - last_mouse_y;

  panDeg(-dx * look_sensitivity);
  tiltDeg(-dy * look_sensitivity);

  last_mouse_x = x;
  last_mouse_y = y;
}

bool Camera::isFlying() const
{
  return flying;
}

bool Camera::isHeld(int key) const
{
  return held_keys.count(key) > 0;
}

int Camera::normalizeKey(int key)
{
  if (key >= 'A' && key <= 'Z')
    return key - 'A' + 'a';
  return key;
}
