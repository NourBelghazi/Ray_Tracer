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
#include "tools/transformtool.h"
#include "app/history.h"
#include "app/transformaction.h"

class Application : public ofBaseApp
{
public:

  History history;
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
  TransformTool transform_tool;
  Tool* active_tool = nullptr;

  void setup();
  void update();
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

private:

  void onImportImageClicked();
  void onImportModelClicked();
  void onUndoClicked();
  void onRedoClicked();
  void onDeleteClicked();
  void deleteSelection();
  void onMoveUpClicked();
  void onMoveDownClicked();
  void onRenameClicked();
  void renameSelection();
  void finishRename(bool apply);
  void drawRenameBox() const;
  void takeSnapshot();
  void commitInterfaceEdit();

  std::vector<SceneObject *> snapshot_elements;
  std::vector<TransformState> snapshot_states;
  int snapshot_version = 0;
  bool interface_edit = false;
  bool commit_requested = false;
  bool renaming = false;
  std::string rename_buffer;
  SceneObject * rename_target = nullptr;
  void undo();
  void redo();
  string askForFilePath();

  StatusReport buildStatusReport() const;
  bool isOverInterface(int x, int y) const;
  void layoutSidePanels();
  void onToolSelected(Tool*& tool);
  void onPaletteFillPicked(const ofColor& color);
  void onFillColorChanged(ofColor & color);
  void onPaletteBackgroundPicked(const ofColor& color);
};
