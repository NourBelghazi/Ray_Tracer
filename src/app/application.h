// IFT3100A26_Triptyque/application.h
// Classe principale de l'application.

#pragma once

#include "ofMain.h"
#include "scene/scene.h"
#include "render/renderer.h"
#include "ui/interface.h"
#include "ui/palettepanel.h"
#include "ui/cursormanager.h"
#include "ui/hierarchypanel.h"
#include "ui/inspectorpanel.h"
#include "ui/style.h"
#include "color/palette.h"
#include "tools/selecttool.h"
#include "tools/croptool.h"

class Application : public ofBaseApp
{
public:

  Scene scene;
  Renderer renderer;
  Interface gui;
  Palette palette;
  PalettePanel palette_panel;
  CursorManager cursor_manager;
  HierarchyPanel hierarchy_panel;
  InspectorPanel inspector_panel;

  SelectTool select_tool;
  CropTool crop_tool;
  Tool* active_tool = nullptr;

  void setup();
  void update();
  void draw();
  void exit();
  void keyReleased(int key);
  void mousePressed(int x, int y, int button);
  void mouseReleased(int x, int y, int button);
  void mouseScrolled(int x, int y, float scroll_x, float scroll_y);

  void setTool(Tool* tool);
  void importImage();

private:

  StatusReport buildStatusReport() const;
  bool isOverInterface(int x, int y) const;
  void layoutSidePanels();
  void onToolSelected(Tool*& tool);
  void onImportClicked();
  void onPaletteFillPicked(const ofColor& color);
  void onPaletteBackgroundPicked(const ofColor& color);
};
