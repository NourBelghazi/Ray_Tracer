// Classe principale de l'application.

#pragma once

#include "ofMain.h"
#include "scene/scene.h"
#include "render/renderer.h"
#include "render/recorder.h"
#include "ui/interface.h"
#include "ui/palettepanel.h"
#include "ui/cursormanager.h"
#include "ui/hierarchypanel.h"
#include "ui/inspectorpanel.h"
#include "ui/histogrampanel.h"
#include "ui/style.h"
#include "color/palette.h"
#include "tools/selecttool.h"
#include "tools/croptool.h"
#include "tools/transformtool.h"
#include "tools/primitivetool.h"
#include "tools/curvetool.h"
#include "render/raytracer.h"
#include "render/raymarcher.h"
#include "tools/vectortool.h"
#include "tools/cameracontroller.h"
#include "app/history.h"
#include "app/undoredoactions.h"
#include "app/edittracker.h"
#include "app/curveanimator.h"
#include <set>

class Application : public ofBaseApp
{
public:

  History history;
	EditTracker edit_tracker;
	CurveAnimator curve_animator;   // courbe d'animation (8.5)
  Scene scene;
  Renderer renderer;
  Recorder recorder;
  Interface gui;
  Palette palette;
  PalettePanel palette_panel;
  CursorManager cursor_manager;
  HierarchyPanel hierarchy_panel;
  InspectorPanel inspector_panel;
  HistogramPanel histogram_panel;

  SelectTool select_tool;
  CropTool crop_tool;
  TransformTool transform_tool;
  PrimitiveTool primitive_tool;
  CurveTool curve_tool;
  RayTracer ray_tracer;
  RayMarcher ray_marcher;
  int ray_marched_version = 0;
  ofImage ray_traced_image;
  bool ray_traced_visible = false;
  glm::mat4 ray_traced_camera;
  int ray_traced_version = 0;
  VectorTool vector_tool;
  CameraController camera_controller;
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
  void onRecordClicked();
  void toggleRecording();
  void updateSceneEffects();
  void onFocusSelectionClicked();
  std::vector<std::string> status_states;   // modes actifs pour la barre d'etat (prepares dans update)
  ofEventListeners status_listeners;
  void announceToggle(ofxToggle& toggle, const std::string& on, const std::string& off);
  void captureScreen();
  float focus_distance = 120.0f;   // distance nette affichee (rejoint la cible en douceur)
  void onDeleteClicked();
  void deleteSelection();
  void onMoveUpClicked();
  void onMoveDownClicked();
  void onRenameClicked();
  void onDuplicateClicked();
  void onVariantClicked();
  void onColorModeClicked();
  void onFinishClicked();
  void cycleFinish();
  void onMaterialClicked();
  void onTextureFilterClicked();
  void cycleTextureFilter();
  void onConvolutionClicked();
  void cycleConvolution();
  void groupSelection();
  void ungroupSelection();
  void onGroupClicked();
  void onUngroupClicked();
  void onCaptureClicked();
  void onViewFrontClicked();
  void onViewSideClicked();
  void onViewTopClicked();
  void onFocusCameraClicked();
  void focusSelection();
  void onNextShapeClicked();
  void onAddTexturedPlaneClicked();
  void onAddCurveClicked();
  void updateMultiLights();
  int multi_light_shown = 0;   // lumiere multiple (7.4) affichee dans le selecteur de couleur
  void onAnimateCurveClicked();
  void onAddBezierSurfaceClicked();
  void onAddTriangulationClicked();
  void onNewPointsClicked();
  void onAddMirrorClicked();
  void onRayTraceClicked();
  void onRayMarchClicked();
  void hideRayMarch(const std::string & message = "Retour à la scène");
  void hideRayTrace(const std::string & message = "Retour à la scène");
  bool cameraMovedSinceRayTrace() const;
  void onHistogramClicked();
  void changeSettings(const std::function<void()> & change);
  void onSkyPresetClicked();
  int sky_preset = -1;   // derniere ambiance choisie
  void renameSelection();
  void finishRename(bool apply);
  void drawRenameBox() const;
  void moveSelection(int offset);
  void duplicateSelection();
  void cycleVariant();
  void cycleColorMode();

  bool renaming = false;
  std::string rename_buffer;
  std::set<int> keys_typed_while_renaming;
  std::set<int> keys_pressed_with_ctrl;
  static int letterOf(int key);
  void syncModifierKeys();
  bool syncing_keys = false;
  void onVectorNextClicked();
  void onStrokeColorChanged(ofColor& color);
  void onStrokeWidthChanged(float& width);
  SceneObject * rename_target = nullptr;
  void undo();
  void redo();
  string askForFilePath();

  StatusReport buildStatusReport() const;
  bool isOverInterface(int x, int y) const;
  void layoutSidePanels();
  void setupWindow();
  void onToolSelected(Tool*& tool);
  void onPaletteFillPicked(const ofColor& color);
  void onFillColorChanged(ofColor & color);
  void onPaletteBackgroundPicked(const ofColor& color);
};
