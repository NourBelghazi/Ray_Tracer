// IFT3100A26_Triptyque/application.h
// Classe principale de l'application.

#pragma once

#include "ofMain.h"
#include "renderer.h"

class Application : public ofBaseApp
{
public:

  Renderer renderer;

  bool is_ctrl_pressed = false;

  bool is_copying_image = false;
  bool s_key_pressed = false;

  void setup();
  void draw();
  void exit();
  void keyReleased(int key);
  void keyPressed(int key);
  void mousePressed(int x, int y, int button);
  void mouseReleased(int x, int y, int button);
  void mouseScrolled(int x, int y, float scrollX, float scrollY);
};
