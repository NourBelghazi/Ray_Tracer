// IFT3100A26_Triptyque/application.h
// Classe principale de l'application.

#pragma once

#include "ofMain.h"
#include "scene/scene.h"
#include "render/renderer.h"
#include "ui/interface.h"
#include "tools/selecttool.h"
#include "tools/croptool.h"
#include "tools/transformtool.h"
#include "app/history.h"

class Application : public ofBaseApp
{
public:

  History history;
  Scene scene;
  Renderer renderer;
  Interface gui;

  SelectTool select_tool;
  CropTool crop_tool;
  TransformTool transform_tool;
  Tool* active_tool = nullptr;

  void setup();
  void draw();
  void exit();
  void keyReleased(int key);
  void keyPressed(int key);
  void mousePressed(int x, int y, int button);
  void mouseReleased(int x, int y, int button);
  void mouseScrolled(int x, int y, float scroll_x, float scroll_y);
  void mouseDragged(int x, int y, int button);

  void setTool(Tool* tool);
  void importImage();
  void update();

private:

  void onCropModeChanged(bool& enabled);
  void onTransformModeChanged(bool& enabled);
  void onImportImageClicked();
  void onImportModelClicked();
  void onUndoClicked();
  void onRedoClicked();
  void undo();
  void redo();
  string askForFilePath();
};
