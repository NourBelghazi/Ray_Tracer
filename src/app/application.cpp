#include "app/application.h"
#include "app/history.h"
#include "scene/3d/model.h"
#include "scene/3d/primitive.h"
#include "scene/3d/texturedplane.h"
#include "scene/3d/parametriccurve.h"
#include "scene/3d/beziersurface.h"
#include "scene/3d/triangulation.h"
#include "scene/2d/image.h"
#include "color/convolution.h"
#include "ofAppGLFWWindow.h"
#include <GLFW/glfw3.h>


void Application::setup()
{

  ofSetWindowTitle("Ray_Tracer");
	ofSetEscapeQuitsApp(false);
  setupWindow();
  style::setupTheme();   // police lisible et couleurs des panneaux, avant de les creer

  ofLog() << "<app::setup>";

  renderer.setup();
  ray_marcher.setup();
  recorder.setup();
  cursor_manager.setup();
  gui.setup({ &select_tool, &crop_tool, &transform_tool, &primitive_tool, &vector_tool, &curve_tool });
  scene.setup();
  SceneObject * tree = scene.loadModel(ofToDataPath("tree/Lowpoly_tree_sample.obj"));
  if (tree) {
    tree->setPosition(0, 0, 0);
    tree->visible = false;   // masque au demarrage : clic droit dans le panneau Scene pour l'afficher
  }

  select_tool.setup(&scene, &history);
  crop_tool.setup(&scene, &gui, &history);
  transform_tool.setup(&scene, &gui, &history);
  primitive_tool.setup(&scene, &gui, &history);
  curve_tool.setup(&scene, &gui, &history);
  vector_tool.setup(&scene, &gui, &history);
  camera_controller.setup(&scene, &gui);
  edit_tracker.setup(&scene, &gui, &palette, &history);
  edit_tracker.ignore = [this](const SceneObject * object) { return curve_animator.isAnimated(object); };

  ofAddListener(gui.toolbar.tool_selected, this, &Application::onToolSelected);
  gui.import_image_button.addListener(this, &Application::onImportImageClicked);
  gui.import_model_button.addListener(this, &Application::onImportModelClicked);
  gui.undo_button.addListener(this, &Application::onUndoClicked);
  gui.redo_button.addListener(this, &Application::onRedoClicked);
  gui.dof_focus_selection.addListener(this, &Application::onFocusSelectionClicked);
  gui.record_button.addListener(this, &Application::onRecordClicked);
  gui.delete_button.addListener(this, &Application::onDeleteClicked);
  gui.move_up_button.addListener(this, &Application::onMoveUpClicked);
  gui.move_down_button.addListener(this, &Application::onMoveDownClicked);
  gui.rename_button.addListener(this, &Application::onRenameClicked);
  gui.duplicate_button.addListener(this, &Application::onDuplicateClicked);
  gui.variant_button.addListener(this, &Application::onVariantClicked);
  gui.color_mode_button.addListener(this, &Application::onColorModeClicked);
  gui.texture_filter_button.addListener(this, &Application::onTextureFilterClicked);
  gui.convolution_button.addListener(this, &Application::onConvolutionClicked);
  gui.finish_button.addListener(this, &Application::onFinishClicked);
  gui.material_button.addListener(this, &Application::onMaterialClicked);
  gui.group_button.addListener(this, &Application::onGroupClicked);
  gui.ungroup_button.addListener(this, &Application::onUngroupClicked);
  gui.capture_button.addListener(this, &Application::onCaptureClicked);
  gui.view_front_button.addListener(this, &Application::onViewFrontClicked);
  gui.view_side_button.addListener(this, &Application::onViewSideClicked);
  gui.view_top_button.addListener(this, &Application::onViewTopClicked);
  gui.camera_focus_button.addListener(this, &Application::onFocusCameraClicked);
  gui.next_shape_button.addListener(this, &Application::onNextShapeClicked);
  gui.add_textured_plane_button.addListener(this, &Application::onAddTexturedPlaneClicked);
  gui.add_curve_button.addListener(this, &Application::onAddCurveClicked);
  gui.animate_curve_button.addListener(this, &Application::onAnimateCurveClicked);
  gui.add_bezier_surface_button.addListener(this, &Application::onAddBezierSurfaceClicked);
  gui.add_triangulation_button.addListener(this, &Application::onAddTriangulationClicked);
  gui.new_points_button.addListener(this, &Application::onNewPointsClicked);
  gui.add_mirror_button.addListener(this, &Application::onAddMirrorClicked);
  gui.ray_trace_button.addListener(this, &Application::onRayTraceClicked);
  gui.ray_march_button.addListener(this, &Application::onRayMarchClicked);
  gui.histogram_button.addListener(this, &Application::onHistogramClicked);
  gui.vector_next_button.addListener(this, &Application::onVectorNextClicked);
  gui.sky_preset_button.addListener(this, &Application::onSkyPresetClicked);

  // messages courts quand un mode change (touche, clic ou annulation)
  announceToggle(gui.camera_touchpad,
    "Pavé tactile : 2 doigts pour tourner, pincer pour zoomer (P : revenir à la souris)",
    "Souris : clic droit pour tourner, molette pour zoomer (P : pavé tactile)");
  announceToggle(gui.camera_fly,
    "Mode vol : maintenez le clic droit, puis souris pour regarder, W A S D avancer, R / F monter, Q / E pencher (Tab : quitter)",
    "Mode orbite : clic droit + glisser pour tourner autour de la scène");
  announceToggle(gui.dof_enabled,
    "Profondeur de champ activée (Alt+clic : mise au point)", "Profondeur de champ désactivée");
  announceToggle(gui.camera_ortho, "Projection orthogonale", "Projection en perspective");
  announceToggle(gui.camera_show_others, "Autres caméras affichées", "Autres caméras masquées");
  announceToggle(gui.camera_gizmo, "Repère XYZ affiché", "Repère XYZ masqué");
  announceToggle(gui.camera_grid, "Grille affichée", "Grille masquée");
  announceToggle(gui.background_gradient, "Fond en dégradé : ciel en haut, couleur de fond à l'horizon", "Fond uni");
  announceToggle(gui.camera_floor, "Sol affiché (J), couleur et transparence dans Caméra", "Sol masqué (J)");
  announceToggle(gui.show_bounding_box, "Boîtes de délimitation affichées (L)", "Boîtes de délimitation masquées (L)");
  announceToggle(gui.light_ambient, "Lumière ambiante allumée", "Lumière ambiante éteinte");
  announceToggle(gui.light_directional, "Lumière directionnelle allumée", "Lumière directionnelle éteinte");
  announceToggle(gui.light_point, "Lumière ponctuelle allumée", "Lumière ponctuelle éteinte");
  announceToggle(gui.light_spot, "Projecteur allumé", "Projecteur éteint");

  palette.replaceWith(generateHarmony(ofColor(230, 90, 60), Harmony::Analogous));
  palette_panel.setup(palette, gui.fill_color.getParameter());
  gui.fill_color.getParameter().addListener(this, &Application::onFillColorChanged);
  gui.stroke_color.getParameter().addListener(this, &Application::onStrokeColorChanged);
  gui.stroke_width.addListener(this, &Application::onStrokeWidthChanged);
  ofAddListener(palette_panel.fill_color_picked, this, &Application::onPaletteFillPicked);
  ofAddListener(palette_panel.background_color_picked, this, &Application::onPaletteBackgroundPicked);

  hierarchy_panel.setup(scene);
  inspector_panel.setup();
  histogram_panel.setup(scene, renderer);

  gui.toolbar.select(&select_tool);
}

void Application::update()
{
  syncModifierKeys();
  gui.setVectorTypeName(VectorShape::typeName(vector_tool.type));
  const int x = ofGetMouseX();
  const int y = ofGetMouseY();
  CursorType cursor = isOverInterface(x, y) ? CursorType::Arrow : active_tool->getCursor(x, y);
  if (camera_controller.isDragging())
    cursor = CursorType::Move;
  cursor_manager.apply(cursor);

  // mode vol (Sasha) : W/A/S/D deplacent la camera ; mode orbite : CameraController
  scene.camera.update();
  camera_controller.update();
  if (ray_traced_visible && cameraMovedSinceRayTrace())
    hideRayTrace();
  else if (ray_traced_visible && history.getVersion() != ray_traced_version)
    hideRayTrace("Scène modifiée : relancez le lancer de rayons pour voir le nouveau rendu");
  if (ray_marcher.visible && history.getVersion() != ray_marched_version)
    hideRayMarch("Scène modifiée : retour à la scène");
  updateSceneEffects();
  renderer.show_grid = gui.camera_grid;
  renderer.show_floor = gui.camera_floor;
  renderer.background_gradient = gui.background_gradient;
  renderer.sky_color = gui.sky_color.get();
  renderer.floor_color = gui.floor_color;
  renderer.light_ambient_on = gui.light_ambient;
  renderer.light_directional_on = gui.light_directional;
  renderer.light_point_on = gui.light_point;
  renderer.light_spot_on = gui.light_spot;
  updateMultiLights();
  renderer.shading_model = gui.getShadingModel();
  renderer.deferred_on = gui.deferred;
  renderer.deferred_light_count = gui.deferred_lights;
  renderer.deferred_show_buffers = gui.deferred_buffers;
  renderer.environment_index = gui.environment_map;
  renderer.environment_exposure = gui.environment_exposure;
  const std::string environment_label = style::label(renderer.getEnvironmentName());
  if (gui.environment_name.getParameter().toString() != environment_label)
    gui.environment_name = environment_label;
  transform_tool.update();
  curve_animator.duration = gui.animate_duration;
  curve_animator.update(scene);

  inspector_panel.inspect(scene.getSingleSelection());
  gui.update();
  layoutSidePanels();

  histogram_panel.setPointerOverScene(!isOverInterface(x, y));
  edit_tracker.update(isOverInterface(x, y));  
}

void Application::draw()
{
  ofSetBackgroundColor(gui.background_color.get());

  renderer.show_bounding_box = gui.show_bounding_box;

  renderer.draw(scene);
  if (ray_traced_visible) {
    ofPushStyle();
    ofDisableDepthTest();
    ofDisableLighting();
    ofSetColor(255);
    ray_traced_image.draw(0, 0, ofGetWidth(), ofGetHeight());
    ofPopStyle();
  }
  if (ray_marcher.visible)
    ray_marcher.draw(scene.camera);
  recorder.capture(); // capture la scene seulement, avant l'interface
  histogram_panel.capture();
  active_tool->drawOverlay();
  camera_controller.drawOverlay();
  gui.draw(buildStatusReport());
  palette_panel.draw();
  hierarchy_panel.draw();
  inspector_panel.draw();
  histogram_panel.draw();
  if (renaming)
	  drawRenameBox();
}

void Application::exit()
{
  recorder.exit();
  ofLog() << "<app::exit>";
}

void Application::setTool(Tool* tool)
{
  if (tool == active_tool)
    return;

  if (active_tool)
    active_tool->deactivate();
  active_tool = tool;
  active_tool->activate();

  gui.setShowTransform(active_tool == &transform_tool);
}

void Application::keyPressed(int key) 
{
	if (renaming) {
		keys_typed_while_renaming.insert(key);
		if (key == OF_KEY_RETURN)
			finishRename(true);
		else if (key == OF_KEY_ESC)
			finishRename(false);
		else if (key == OF_KEY_BACKSPACE) {
			if (!rename_buffer.empty())
				rename_buffer.pop_back();
		} else if (key >= 32 && key <= 126)
			rename_buffer += static_cast<char>(key);
		return;
	}

  if (scene.camera.keyPressed(key))
    return;

  bool ctrl = ofGetKeyPressed(OF_KEY_LEFT_CONTROL) || ofGetKeyPressed(OF_KEY_RIGHT_CONTROL);
	if (!ctrl)
		return;

  keys_pressed_with_ctrl.insert(letterOf(key));

  int letter = key;
	if (key >= 1 && key <= 26)
		letter = 'a' + key - 1;
	else if (key >= 'A' && key <= 'Z')
		letter = key - 'A' + 'a';

  if (letter == 'z' && ray_traced_visible)
  {
	  hideRayTrace();
  }
  else if (letter == 'z' && ray_marcher.visible)
  {
	  hideRayMarch();
  }
  else if (letter == 'z') 
  {
	  undo();
  } 
  else if (letter == 'y') 
  {
	  redo();
  }
  else if (letter == 'd')
  {
	  duplicateSelection();
  }

}

void Application::keyReleased(int key) {

  if (renaming || keys_typed_while_renaming.erase(key))
		return;

  if (keys_pressed_with_ctrl.erase(letterOf(key))) {
    active_tool->keyReleased(key);
    return;
  }

  if (scene.camera.keyReleased(key))
    return;

  if (key == ' ')
    captureScreen();

  if (key == OF_KEY_DEL || (key == OF_KEY_BACKSPACE && active_tool != &curve_tool)) {
	  deleteSelection();
  }

  if (key == OF_KEY_UP)
	  moveSelection(+1);

  if (key == OF_KEY_DOWN)
	  moveSelection(-1);

  if (key == 'r' || key == 'R')
    toggleRecording();

  if (key == 'h' || key == 'H')
    histogram_panel.toggle();

  // vues de la camera : 1 face, 3 cote, 7 dessus, 0 reinitialiser
  if (key == '1')
    camera_controller.setView(0.0f, 0.0f);
  if (key == '3')
    camera_controller.setView(90.0f, 0.0f);
  if (key == '7')
    camera_controller.setView(0.0f, 89.0f);
  if (key == '0')
    camera_controller.reset();
  if (key == '.')
    focusSelection();
  if (key == 'a' || key == 'A')
    gui.camera_gizmo = !gui.camera_gizmo;
  if (key == 'p' || key == 'P')
    gui.camera_touchpad = !gui.camera_touchpad;
  if (key == OF_KEY_TAB)
    gui.camera_fly = !gui.camera_fly;
  if (key == 'k' || key == 'K')
    camera_controller.nextCamera();
  if (key == 'o' || key == 'O')
    gui.camera_show_others = !gui.camera_show_others;
  if (key == 'j' || key == 'J')
    changeSettings([this] { gui.camera_floor = !gui.camera_floor; });
  if ((key == 'd' || key == 'D') && !ofGetKeyPressed(OF_KEY_CONTROL))
    changeSettings([this] { gui.dof_enabled = !gui.dof_enabled; });

  // raccourcis d'outils : Q selection, W transformation, E decoupage, echap selection
  if (key == OF_KEY_ESC && ray_traced_visible)
    hideRayTrace();
  if (key == OF_KEY_ESC && ray_marcher.visible)
    hideRayMarch();
  if (key == 'q' || key == 'Q' || key == OF_KEY_ESC)
    gui.toolbar.select(&select_tool);
  if (key == 'b' || key == 'B')
    gui.toolbar.select(&primitive_tool);
  if (key == 'w' || key == 'W')
    gui.toolbar.select(&transform_tool);
  if (key == 'e' || key == 'E')
    gui.toolbar.select(&crop_tool);

  if (key == 'i' || key == 'I') {
    importImage();
  }

  if (key == 'm' || key == 'M') {
	  onImportModelClicked();
  }

  if (key == 'v' || key == 'V') {
	  cycleVariant();
  }

  if (key == 'f' || key == 'F')
    cycleFinish();

  if (key == 'c' || key == 'C') {
	  cycleColorMode();
  }

  if (key == 'g' || key == 'G')
    groupSelection();

  if (key == 'u' || key == 'U')
    ungroupSelection();

  if (key == 'n' || key == 'N')
    renameSelection();

  if (key == '2')
    gui.toolbar.select(&vector_tool);

  if (key == '4')
    gui.toolbar.select(&curve_tool);

  if (key == 'l' || key == 'L') {
	  gui.show_bounding_box = !gui.show_bounding_box;
  }


  inspector_panel.inspect(scene.getSingleSelection());

  active_tool->keyReleased(key);
}

void Application::mousePressed(int x, int y, int button) {

  if (renaming)
  {
		finishRename(true);
	  return;
  }

  // barre de gauche : ouvre / epingle une section
  if (gui.mousePressed(x, y, button))
    return;

  if (palette_panel.contains(x, y))
    palette_panel.mousePressed(x, y, button);
  else if (hierarchy_panel.contains(x, y))
    hierarchy_panel.mousePressed(x, y, button);
  else if (histogram_panel.contains(x, y))
    histogram_panel.mousePressed(x, y, button);
  else if (!isOverInterface(x, y)) {
    // alt + clic : mise au point sur le point clique (profondeur de champ)
    if (button == OF_MOUSE_BUTTON_LEFT && ofGetKeyPressed(OF_KEY_ALT)) {
      float distance = 0.0f;
      if (renderer.readDistanceAt(x, y, scene.camera, distance)) {
        changeSettings([this, distance] {
          gui.dof_follow_target = false;
          gui.dof_focus = distance;
        });
      }
      return;
    }

    // clic droit : camera de vol (mode vol) ou orbite ; milieu : panoramique ; gauche : outil actif
    if (button == OF_MOUSE_BUTTON_RIGHT && gui.camera_fly)
      scene.camera.mousePressed(x, y, button);
    else if (button == OF_MOUSE_BUTTON_RIGHT || button == OF_MOUSE_BUTTON_MIDDLE)
      camera_controller.mousePressed(x, y, button);
    else
      active_tool->mousePressed(x, y, button);
  }
}

void Application::mouseReleased(int x, int y, int button)
{
  camera_controller.mouseReleased();
  scene.camera.mouseReleased(x, y, button);

	active_tool->mouseReleased(x, y, button);
}

void Application::mouseScrolled(int x, int y, float scroll_x, float scroll_y) {
  // dans l'outil decoupage, la molette garde son role (echelle / saturation)
  if (active_tool == &crop_tool)
    active_tool->mouseScrolled(x, y, scroll_x, scroll_y);
  else if (!isOverInterface(x, y))
    camera_controller.mouseScrolled(x, y, scroll_x, scroll_y);
}

void Application::mouseDragged(int x, int y, int button) {
	if (scene.camera.isFlying())
		scene.camera.mouseDragged(x, y, button);
	else if (camera_controller.isDragging())
		camera_controller.mouseDragged(x, y);
	else
		active_tool->mouseDragged(x, y, button);
}

void Application::importImage() {
	string file_path = askForFilePath();
	if (file_path.empty())
		return;

  auto imported = std::make_unique<Image>();
  if (imported->load(file_path)) {
	  const float max_pixels = 1024.0f;
	  float largest = std::max(imported->getWidth(), imported->getHeight());
    if (largest > max_pixels)
    {
      const float factor = max_pixels / largest;
      imported->resize(
			  static_cast<int>(imported->getWidth() * factor),
        static_cast<int>(imported->getHeight() * factor));
	  }
		const float display_size = std::max(scene.image_width, scene.image_height);
		largest = std::max(imported->getWidth(), imported->getHeight());
		if (largest > display_size)
			imported->setScale(display_size / largest);

    imported->setPosition(ofGetMouseX(), ofGetMouseY(), 0);
	  imported->name = ofFilePath::getBaseName(file_path);
	  SceneObject * added = scene.add(std::move(imported));
	  history.push(std::make_unique<AddAction>(added));
  }
}

StatusReport Application::buildStatusReport() const {
	StatusReport report;
	report.tool_name = active_tool->getName();
	report.tool_hint = active_tool->getUsageHint();
	report.element_count = scene.count();
	report.selection_count = scene.getSelection().size();
	report.camera_info = camera_controller.describe();
	report.states = status_states;
	report.recording = recorder.isRecording();
	report.record_elapsed = recorder.getElapsed();
	report.record_duration = recorder.duration;
	report.record_frames = recorder.getFrameCount();
	return report;
}

bool Application::isOverInterface(int x, int y) const {
	return gui.contains(x, y)
		|| palette_panel.contains(x, y)
		|| hierarchy_panel.contains(x, y)
		|| inspector_panel.contains(x, y)
		|| histogram_panel.contains(x, y);
}

void Application::layoutSidePanels() {
	const float column_left = ofGetWidth() - palette_panel.getShape().getWidth() - style::margin;
	palette_panel.place(glm::vec2(column_left, style::margin));

	const ofRectangle palette_shape = palette_panel.getShape();
	hierarchy_panel.place(glm::vec2(column_left, palette_shape.getBottom() + style::panel_gap), palette_shape.getWidth());

	const ofRectangle hierarchy_shape = hierarchy_panel.getShape();
	inspector_panel.place(glm::vec2(column_left, hierarchy_shape.getBottom() + style::panel_gap));

	// histogramme : coin en bas a droite, au-dessus de la barre d'etat
	// (symetrique du repere XYZ en bas a gauche)
	const ofRectangle histogram_shape = histogram_panel.getShape();
	glm::vec2 histogram_position(
		ofGetWidth() - histogram_shape.getWidth() - style::margin,
		ofGetHeight() - style::status_bar_height - histogram_shape.getHeight() - style::margin);

	// s'il touche l'inspecteur (fenetre basse), il se place a gauche de la colonne de droite
	const ofRectangle inspector_shape = inspector_panel.getShape();
	const ofRectangle wanted(histogram_position, histogram_shape.getWidth(), histogram_shape.getHeight());
	if (inspector_shape.getArea() > 0 && wanted.intersects(inspector_shape))
		histogram_position.x = column_left - histogram_shape.getWidth() - style::panel_gap;

	histogram_panel.place(histogram_position);
}

void Application::setupWindow()
{
	// fenetre de depart : 85 % de l'ecran, centree (au lieu de 1280 x 720 fixe)
	const int screen_width = ofGetScreenWidth();
	const int screen_height = ofGetScreenHeight();
	const int width = static_cast<int>(screen_width * 0.85f);
	const int height = static_cast<int>(screen_height * 0.85f);
	ofSetWindowShape(width, height);
	ofSetWindowPosition((screen_width - width) / 2, (screen_height - height) / 2);

	// taille minimale : 1280 x 720, ou un peu moins si l'ecran est plus petit
	auto * glfw_window = dynamic_cast<ofAppGLFWWindow *>(ofGetWindowPtr());
	if (glfw_window) {
		const int min_width = std::min(1280, static_cast<int>(screen_width * 0.9f));
		const int min_height = std::min(720, static_cast<int>(screen_height * 0.9f));
		glfwSetWindowSizeLimits(glfw_window->getGLFWWindow(), min_width, min_height, GLFW_DONT_CARE, GLFW_DONT_CARE);
	}
}

void Application::undo() {
	history.undo();
	transform_tool.syncScaleSlider();
}

void Application::redo() {
	history.redo();
	transform_tool.syncScaleSlider();
}

string Application::askForFilePath() {
	ofFileDialogResult result = ofSystemLoadDialog("Choisir un fichier");
	if (!result.bSuccess)
		return "";

	return result.getPath();
}

void Application::onToolSelected(Tool*& tool) {
  setTool(tool);
}

void Application::onImportImageClicked() {
  importImage();
}

void Application::onImportModelClicked() {
	string file_path = askForFilePath();
	if (file_path.empty())
		return;

  SceneObject * added = scene.loadModel(file_path);
	if (added)
		history.push(std::make_unique<AddAction>(added));
}

void Application::onUndoClicked() {
	undo();
}

void Application::onRedoClicked() {
	redo();
}

void Application::onRecordClicked() {
	toggleRecording();
}

void Application::toggleRecording() {
	recorder.duration = gui.record_duration;
	recorder.frame_rate = gui.record_frame_rate;
	recorder.toggle();
}

void Application::onPaletteFillPicked(const ofColor& color) {
  gui.fill_color.set(color);
}

void Application::onPaletteBackgroundPicked(const ofColor& color) {
  gui.background_color.set(color);
}

void Application::onFillColorChanged(ofColor & color) {
	for (SceneObject * element : scene.getSelection())
		element->setFillColor(color);
}

void Application::onStrokeColorChanged(ofColor& color) {
	for (SceneObject* element : scene.getSelection())
		if (VectorShape* shape = dynamic_cast<VectorShape*>(element))
			shape->stroke_color = color;
}

void Application::onStrokeWidthChanged(float& width) {
	for (SceneObject* element : scene.getSelection())
		if (VectorShape* shape = dynamic_cast<VectorShape*>(element))
			shape->setStrokeWidth(width);
}

void Application::onDeleteClicked()
{
	deleteSelection();
}

void Application::deleteSelection() {
	if (renaming)
		finishRename(false);

	std::vector<DeletedEntry> entries = scene.detachSelection();
	if (entries.empty())
		return;

	crop_tool.draw_copied_image = false;
	history.push(std::make_unique<DeleteAction>(std::move(entries)));
}

void Application::onMoveUpClicked() {
	moveSelection(+1);
}

void Application::onMoveDownClicked() {
	moveSelection(-1);
}

void Application::onRenameClicked() {
	renameSelection();
}

void Application::onDuplicateClicked() {
	duplicateSelection();
}

void Application::onVariantClicked() {
	cycleVariant();
}

void Application::onColorModeClicked() {
	cycleColorMode();
}

void Application::onFinishClicked() {
	cycleFinish();
}

void Application::onTextureFilterClicked() {
	cycleTextureFilter();
}

void Application::onConvolutionClicked() {
	cycleConvolution();
}

void Application::groupSelection() {
	const size_t count = scene.getSelection().size();
	if (count < 2) {
		gui.showMessage("Grouper : sélectionnez au moins 2 éléments (Ctrl+clic)", true);
		return;
	}

	GroupResult result = scene.groupSelection();
	if (!result.group) {
		gui.showMessage("Grouper : choisissez des éléments de même type (2D ou 3D)", true);
		return;
	}

	history.push(std::make_unique<GroupAction>(result.group, std::move(result.entries)));
	gui.showMessage("Groupe créé (" + ofToString(count) + " éléments)");
}

void Application::ungroupSelection() {
	std::vector<UngroupedEntry> entries = scene.ungroupSelection();
	if (entries.empty()) {
		gui.showMessage("Dégrouper : sélectionnez un groupe", true);
		return;
	}

	history.push(std::make_unique<UngroupAction>(std::move(entries)));
	gui.showMessage("Groupe défait");
}

void Application::onGroupClicked() {
	groupSelection();
}

void Application::onUngroupClicked() {
	ungroupSelection();
}

void Application::onCaptureClicked() {
	captureScreen();
}

void Application::captureScreen() {
	renderer.imageExport("render", "png");
	gui.showMessage("Capture d'écran enregistrée dans bin/data");
}

void Application::announceToggle(ofxToggle& toggle, const std::string& on, const std::string& off) {
	// message court dans la barre d'etat, que le mode change par touche, par clic ou par annulation
	status_listeners.push(toggle.getParameter().cast<bool>().newListener([this, on, off](bool& enabled) {
		gui.showMessage(enabled ? on : off);
	}));
}

void Application::onViewFrontClicked() {
	camera_controller.setView(0.0f, 0.0f);
}

void Application::onViewSideClicked() {
	camera_controller.setView(90.0f, 0.0f);
}

void Application::onViewTopClicked() {
	camera_controller.setView(0.0f, 89.0f);
}

void Application::onFocusCameraClicked() {
	focusSelection();
}

void Application::focusSelection()
{
  // focus automatique (5.4) : boite englobante de tous les modeles selectionnes
  // (groupes compris), puis la camera se centre dessus et recule pour tout voir
  glm::vec3 min(std::numeric_limits<float>::max());
  glm::vec3 max(std::numeric_limits<float>::lowest());
  int count = 0;

  std::function<void(const SceneObject*)> include = [&](const SceneObject* object) {
    if (!object->visible)
      return;
    if (const Model* model = dynamic_cast<const Model*>(object)) {
      glm::vec3 model_min;
      glm::vec3 model_max;
      model->getWorldBounds(model_min, model_max);
      min = glm::min(min, model_min);
      max = glm::max(max, model_max);
      count++;
    }
    for (const auto& child : object->getChildren())
      include(child.get());
  };
  for (SceneObject* object : scene.getSelection())
    include(object);

  if (count == 0) {
    gui.showMessage("Cadrer : sélectionnez au moins un élément 3D", true);
    return;
  }

  camera_controller.focusOn(min, max);
  gui.showMessage(count == 1 ? "Caméra cadrée sur la sélection"
    : "Caméra cadrée sur la sélection (" + ofToString(count) + " éléments 3D)");
}

void Application::onNextShapeClicked() {
	primitive_tool.nextShape();
}

void Application::onAddTexturedPlaneClicked() {
	auto surface = std::make_unique<TexturedPlane>();
	surface->camera = &scene.camera;
	surface->setup("Texturelabs_Brick_159S.jpg");
	surface->setPosition(0, 40, 0);
	SceneObject * added = scene.add(std::move(surface));
	history.push(std::make_unique<AddAction>(added));
}

void Application::updateMultiLights() {
	// lumieres multiples (7.4) : reglages du panneau Rendu vers le rendu
	renderer.multi_lights_on = gui.multi_lights;
	renderer.multi_lights_orbit = gui.multi_lights_orbit;
	renderer.multi_lights_radius = gui.multi_lights_radius;
	renderer.multi_lights_height = gui.multi_lights_height;
	renderer.multi_lights_attenuation = gui.multi_lights_attenuation;

	// le selecteur choisit la lumiere ; la couleur affichee est la sienne, et la modifier la change
	const int index = ofClamp(static_cast<int>(gui.multi_light_index) - 1, 0, Renderer::multi_light_count - 1);
	if (index != multi_light_shown) {
		multi_light_shown = index;
		gui.multi_light_color = renderer.multi_light_colors[index];
	} else {
		renderer.multi_light_colors[index] = gui.multi_light_color;
	}
	renderer.updateMultiLights(static_cast<float>(ofGetLastFrameTime()));
}

void Application::onAddCurveClicked() {
	auto curve = std::make_unique<ParametricCurve>();
	curve->camera = &scene.camera;
	curve->setup();
	curve->setPosition(0, 40, 0);
	SceneObject * added = scene.add(std::move(curve));
	history.push(std::make_unique<AddAction>(added));
}

void Application::onAnimateCurveClicked() {
	if (curve_animator.isRunning()) {
		curve_animator.stop();
		gui.showMessage("Animation arrêtée : les objets reprennent leur place");
		return;
	}

	// la courbe : celle de la selection, sinon la premiere de la scene
	ParametricCurve * curve = nullptr;
	std::vector<SceneObject *> riders;
	for (SceneObject * object : scene.getSelection()) {
		if (ParametricCurve * selected = dynamic_cast<ParametricCurve *>(object)) {
			if (!curve)
				curve = selected;
		} else if (dynamic_cast<Element3D *>(object)) {
			riders.push_back(object);
		}
	}
	if (!curve)
		scene.forEach([&curve](SceneObject & object, int) {
			if (!curve)
				curve = dynamic_cast<ParametricCurve *>(&object);
		});
	if (!curve) {
		gui.showMessage("Ajoutez d'abord une courbe (Créer en 3D : Ajouter une courbe)", true);
		return;
	}

	// aucun objet choisi : une petite pyramide suit la courbe
	if (riders.empty()) {
		auto pyramid = std::make_unique<Primitive>(PrimitiveShape::Pyramid, 14.0f);
		pyramid->camera = &scene.camera;
		pyramid->finish = 2;
		SceneObject * added = scene.add(std::move(pyramid));
		history.push(std::make_unique<AddAction>(added));
		riders.push_back(added);
	}

	curve_animator.start(curve, riders);
	gui.showMessage(ofToString(riders.size()) + " objet(s) suivent la courbe (re-cliquer pour arrêter)");
}

void Application::onAddMirrorClicked() {
	SceneObject * added = scene.loadModel(ofToDataPath("mirror/mirror.obj"));
	if (!added) {
		gui.showMessage("Miroir : impossible de charger mirror/mirror.obj", true);
		return;
	}
	Model * mirror = dynamic_cast<Model *>(added);
	if (mirror)
		mirror->mirror_mesh = 0;
	history.push(std::make_unique<AddAction>(added));
}

void Application::onAddTriangulationClicked() {
	auto triangulation = std::make_unique<Triangulation>();
	triangulation->camera = &scene.camera;
	triangulation->setup();
	SceneObject * added = scene.add(std::move(triangulation));
	history.push(std::make_unique<AddAction>(added));
	const Triangulation * created = static_cast<Triangulation *>(added);
	gui.showMessage("Triangulation de Delaunay : " + ofToString(created->points.size()) + " points, "
		+ ofToString(created->triangles.size()) + " triangles");
}

void Application::onNewPointsClicked() {
	// nouveau nuage de points pour les triangulations selectionnees (ou la premiere de la scene)
	std::vector<Triangulation *> targets;
	for (SceneObject * object : scene.getSelection())
		if (Triangulation * triangulation = dynamic_cast<Triangulation *>(object))
			targets.push_back(triangulation);
	if (targets.empty())
		scene.forEach([&targets](SceneObject & object, int) {
			if (targets.empty())
				if (Triangulation * triangulation = dynamic_cast<Triangulation *>(&object))
					targets.push_back(triangulation);
		});
	if (targets.empty()) {
		gui.showMessage("Ajoutez d'abord une triangulation de Delaunay", true);
		return;
	}
	std::vector<SceneObject *> changed;
	std::vector<TransformState> before;
	std::vector<TransformState> after;
	for (Triangulation * triangulation : targets) {
		changed.push_back(triangulation);
		before.push_back(TransformAction::capture(*triangulation));
		triangulation->generate();
		after.push_back(TransformAction::capture(*triangulation));
	}
	history.push(std::make_unique<TransformAction>(changed, before, after));
	gui.showMessage("Nouveaux points : " + ofToString(targets.front()->triangles.size()) + " triangles");
}

void Application::onAddBezierSurfaceClicked() {
	auto surface = std::make_unique<BezierSurface>();
	surface->camera = &scene.camera;
	surface->setup();
	surface->setPosition(0, 40, 0);
	SceneObject * added = scene.add(std::move(surface));
	history.push(std::make_unique<AddAction>(added));
}

void Application::onRayTraceClicked() {
	if (ray_traced_visible) {
		hideRayTrace();
		return;
	}

	ray_marcher.visible = false;
	const uint64_t start = ofGetElapsedTimeMillis();
	ray_tracer.glass_ior = gui.glass_ior;
	ray_tracer.shadows = gui.ray_shadows;
	ray_tracer.light_radius = gui.ray_light_size;
	// la lumiere tourne autour de la scene a hauteur fixe ; 59 degres redonne la position d'origine (150, 200, 250)
	const float light_angle = ofDegToRad(gui.ray_light_angle);
	const float light_distance = std::sqrt(150.0f * 150.0f + 250.0f * 250.0f);
	ray_tracer.light_position = glm::vec3(light_distance * std::cos(light_angle), 200.0f, light_distance * std::sin(light_angle));
	ray_tracer.floor_enabled = gui.camera_floor;   // le sol (J) recoit les ombres
	const ofColor floor_color = gui.floor_color;
	ray_tracer.floor_color = ofColor(floor_color.r, floor_color.g, floor_color.b);
	ray_tracer.collect(scene);
	ofPixels pixels;
	ray_tracer.render(scene.camera, std::max(1, ofGetWidth() / 4), std::max(1, ofGetHeight() / 4), pixels);
	ray_traced_image.setFromPixels(pixels);
	ray_traced_camera = scene.camera.getGlobalTransformMatrix();
	ray_traced_version = history.getVersion();
	ray_traced_visible = true;

	const float seconds = (ofGetElapsedTimeMillis() - start) / 1000.0f;
	gui.showMessage("Lancer de rayons : " + ofToString(ray_tracer.getTargetCount()) + " objet(s), "
		+ ofToString(seconds, 1) + " s (Échap, Ctrl+Z ou bouger la caméra pour revenir)");
}

bool Application::cameraMovedSinceRayTrace() const {
	const glm::mat4 now = scene.camera.getGlobalTransformMatrix();
	for (int column = 0; column < 4; column++)
		for (int row = 0; row < 4; row++)
			if (std::abs(now[column][row] - ray_traced_camera[column][row]) > 0.001f)
				return true;
	return false;
}

void Application::hideRayTrace(const std::string & message) {
	ray_traced_visible = false;
	gui.showMessage(message);
}

void Application::onRayMarchClicked() {
	if (ray_marcher.visible) {
		hideRayMarch();
		return;
	}
	ray_traced_visible = false;
	ray_marched_version = history.getVersion();
	ray_marcher.visible = true;
	gui.showMessage("Raymarching : sphère, boîte et tore définis par SDF (Échap ou Ctrl+Z pour revenir)");
}

void Application::hideRayMarch(const std::string & message) {
	ray_marcher.visible = false;
	gui.showMessage(message);
}

void Application::syncModifierKeys() {
	GLFWwindow* window = static_cast<ofAppGLFWWindow*>(ofGetWindowPtr())->getGLFWWindow();
	if (!window)
		return;

	struct Modifier { int generic; int left; int right; int glfw_left; int glfw_right; };
	const Modifier modifiers[] = {
		{ OF_KEY_ALT, OF_KEY_LEFT_ALT, OF_KEY_RIGHT_ALT, GLFW_KEY_LEFT_ALT, GLFW_KEY_RIGHT_ALT },
		{ OF_KEY_CONTROL, OF_KEY_LEFT_CONTROL, OF_KEY_RIGHT_CONTROL, GLFW_KEY_LEFT_CONTROL, GLFW_KEY_RIGHT_CONTROL },
		{ OF_KEY_SHIFT, OF_KEY_LEFT_SHIFT, OF_KEY_RIGHT_SHIFT, GLFW_KEY_LEFT_SHIFT, GLFW_KEY_RIGHT_SHIFT },
		{ OF_KEY_SUPER, OF_KEY_LEFT_SUPER, OF_KEY_RIGHT_SUPER, GLFW_KEY_LEFT_SUPER, GLFW_KEY_RIGHT_SUPER } };

	for (const Modifier& m : modifiers) {
		if (glfwGetKey(window, m.glfw_left) == GLFW_PRESS || glfwGetKey(window, m.glfw_right) == GLFW_PRESS)
			continue;
		for (int key : { m.left, m.right, m.generic })
			if (ofGetKeyPressed(key))
				ofEvents().notifyKeyReleased(key);
	}
}

int Application::letterOf(int key) {
	if (key >= 1 && key <= 26)
		return 'a' + key - 1;
	if (key >= 'A' && key <= 'Z')
		return key - 'A' + 'a';
	return key;
}

void Application::onVectorNextClicked() {
	vector_tool.nextType();
	gui.toolbar.select(&vector_tool);
}

void Application::onSkyPresetClicked() {
	// ambiances : couleur du ciel (haut) et de l'horizon (couleur de fond)
	struct SkyPreset { const char* name; ofColor sky; ofColor horizon; };
	static const SkyPreset presets[] = {
		{ "Jour", ofColor(70, 130, 205), ofColor(190, 220, 240) },
		{ "Coucher de soleil", ofColor(40, 40, 95), ofColor(245, 140, 70) },
		{ "Soirée", ofColor(20, 25, 60), ofColor(125, 75, 125) },
		{ "Nuit", ofColor(4, 6, 18), ofColor(28, 36, 62) } };
	const int count = sizeof(presets) / sizeof(presets[0]);

	sky_preset = (sky_preset + 1) % count;
	const SkyPreset& preset = presets[sky_preset];
	changeSettings([this, &preset] {
		gui.background_gradient = true;
		gui.sky_color.set(preset.sky);
		gui.background_color.set(preset.horizon);
	});
	gui.showMessage(std::string("Ambiance : ") + preset.name + " (Dessin : Ambiance suivante)");
}

void Application::onHistogramClicked() {
	histogram_panel.toggle();
}

void Application::changeSettings(const std::function<void()> & change) {
	// changement de reglage fait au clavier ou dans la scene (pas dans le panneau) :
	// on memorise avant / apres pour qu'il soit annulable comme les autres
	const SceneSettings before = SettingsAction::capture(gui, palette);
	change();
	const SceneSettings after = SettingsAction::capture(gui, palette);
	if (!SettingsAction::isSame(before, after))
		history.push(std::make_unique<SettingsAction>(&gui, &palette, before, after));
}

void Application::cycleFinish() {
	// finition (2.2) : seulement pour les formes creees dans l'application
	std::vector<SceneObject *> changed;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

	for (SceneObject * object : scene.getSelection()) {
		Primitive * primitive = dynamic_cast<Primitive *>(object);
		if (!primitive)
			continue;
		changed.push_back(primitive);
		before.push_back(TransformAction::capture(*primitive));
		primitive->finish = (primitive->finish + 1) % Model::finish_count;
		after.push_back(TransformAction::capture(*primitive));
	}

	if (!changed.empty())
		history.push(std::make_unique<TransformAction>(changed, before, after));
}

void Application::onMaterialClicked() {
	// materiaux (7.2) : formes creees et modeles importes de la selection
	std::vector<SceneObject *> changed;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

	for (SceneObject * object : scene.getSelection()) {
		Model * model = dynamic_cast<Model *>(object);
		if (!model)
			continue;
		changed.push_back(model);
		before.push_back(TransformAction::capture(*model));
		model->material_preset = (model->material_preset + 1) % Model::material_count;
		after.push_back(TransformAction::capture(*model));
	}

	if (changed.empty()) {
		gui.showMessage("Sélectionnez une forme ou un modèle 3D", true);
		return;
	}
	history.push(std::make_unique<TransformAction>(changed, before, after));
	if (changed.size() == 1)
		gui.showMessage("Matériau : " + Model::getMaterialName(static_cast<Model *>(changed.front())->material_preset));
}

void Application::renameSelection() {
	SceneObject * target = scene.getSingleSelection();
	if (!target)
		return;

  rename_target = target;
	rename_buffer = target->name;
  renaming = true;
}

void Application::finishRename(bool apply) {
	if (apply && rename_target && !rename_buffer.empty())
		edit_tracker.rename(*rename_target, rename_buffer);

	renaming = false;
	rename_target = nullptr;
}

void Application::drawRenameBox() const {
	const float width = 360.0f;
	const float height = 90.0f;
	const float x = (ofGetWidth() - width) / 2.0f;
	const float y = (ofGetHeight() - height) / 2.0f;

	ofPushStyle();
	ofFill();
	ofSetColor(0, 0, 0, 120); 
	ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());
	ofSetColor(style::panel_background);
	ofDrawRectangle(x, y, width, height);
	ofSetColor(style::header_background);
	ofDrawRectangle(x, y, width, 22);
	ofNoFill();
	ofSetColor(style::selection_highlight);
	ofDrawRectangle(x, y, width, height);
	ofPopStyle();

	const bool cursor_on = (ofGetElapsedTimeMillis() / 500) % 2 == 0;

	style::drawTextLines({ "Renommer" }, x + style::padding, y + 4, style::text);
	style::drawTextLines({ rename_buffer + (cursor_on ? "|" : "") }, x + style::padding, y + 34, style::text);
	style::drawTextLines({ "Entree : valider    esc : annuler" }, x + style::padding, y + 62, style::hint_text);
}

void Application::moveSelection(int offset)
{
	std::vector<MoveEntry> moves = scene.moveSelection(offset);
	if (!moves.empty())
		history.push(std::make_unique<OrderAction>(std::move(moves)));

	const float depth_step = 10.0f;
	std::vector<SceneObject *> elements;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

	for (SceneObject * object : scene.getSelection()) {
		if (object->screen_space)
			continue;

		elements.push_back(object);
		before.push_back(TransformAction::capture(*object));

		glm::vec3 position = object->getGlobalPosition();
		glm::vec3 toward_camera = glm::normalize(scene.camera.getGlobalPosition() - position);
		object->setGlobalPosition(position + toward_camera * (offset * depth_step));

		after.push_back(TransformAction::capture(*object));
	}

	if (!elements.empty())
		history.push(std::make_unique<TransformAction>(elements, before, after));
}

void Application::duplicateSelection()
{
	for (SceneObject * object : scene.getSelection()) {
		std::unique_ptr<SceneObject> copy = object->clone();
		if (!copy)
			continue;

		SceneObject * added = scene.add(std::move(copy), object->getParentObject());
		history.push(std::make_unique<AddAction>(added));

		object->selected = false;
		added->selected = true;
	}
}

void Application::cycleVariant() {
	// chaque changement de variante va dans l'historique (Ctrl+Z / Ctrl+Y)
	std::vector<SceneObject *> changed;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

	for (SceneObject * object : scene.getSelection()) {
		Model * model = dynamic_cast<Model *>(object);
		if (!model)
			continue;
		changed.push_back(model);
		before.push_back(TransformAction::capture(*model));
		model->variant = (model->variant + 1) % Model::variant_count;
		after.push_back(TransformAction::capture(*model));
	}

	if (!changed.empty())
		history.push(std::make_unique<TransformAction>(changed, before, after));
}

void Application::cycleTextureFilter() {
	std::vector<SceneObject *> changed;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

	for (SceneObject * object : scene.getSelection()) {
		Model * model = dynamic_cast<Model *>(object);
		if (!model)
			continue;
		changed.push_back(model);
		before.push_back(TransformAction::capture(*model));
		model->texture_filter = (model->texture_filter + 1) % Model::texture_filter_count;
		after.push_back(TransformAction::capture(*model));
	}

	if (!changed.empty())
		history.push(std::make_unique<TransformAction>(changed, before, after));
}

void Application::cycleConvolution() {
	std::vector<SceneObject *> changed;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

	for (SceneObject * object : scene.getSelection()) {
		Model * model = dynamic_cast<Model *>(object);
		Image * image = dynamic_cast<Image *>(object);
		if (!model && !image)
			continue;
		changed.push_back(object);
		before.push_back(TransformAction::capture(*object));
		if (model)
			model->convolution = (model->convolution + 1) % convolution_count;
		else
			image->setConvolution((image->convolution + 1) % convolution_count);
		after.push_back(TransformAction::capture(*object));
	}

	if (!changed.empty())
		history.push(std::make_unique<TransformAction>(changed, before, after));
}

void Application::cycleColorMode() {
	std::vector<SceneObject *> changed;
	std::vector<TransformState> before;
	std::vector<TransformState> after;

	for (SceneObject * object : scene.getSelection()) {
		Model * model = dynamic_cast<Model *>(object);
		if (!model)
			continue;
		changed.push_back(model);
		before.push_back(TransformAction::capture(*model));
		const int count = (model->variant == 5) ? 2 : Model::color_mode_count;
		model->color_mode = (model->color_mode + 1) % count;
		after.push_back(TransformAction::capture(*model));
	}

	if (!changed.empty())
		history.push(std::make_unique<TransformAction>(changed, before, after));
}

void Application::updateSceneEffects()
{
  // distance visee : le point vise par la camera, ou la valeur du curseur
  const float goal = gui.dof_follow_target ? camera_controller.getDistance() : static_cast<float>(gui.dof_focus);

  // mise au point fluide, comme un autofocus :
  // actuel <- actuel + (vise - actuel) x (1 - e^(-k dt))
  const float dt = static_cast<float>(ofGetLastFrameTime());
  focus_distance += (goal - focus_distance) * (1.0f - std::exp(-8.0f * dt));

  renderer.post.dof_enabled = gui.dof_enabled;
  renderer.post.focus_distance = focus_distance;
  renderer.post.focus_range = gui.dof_range;
  renderer.post.max_blur = gui.dof_blur;
  renderer.post.show_focus = gui.dof_show_focus;
  renderer.post.filter_mode = gui.scene_filter;

  // modes actifs pour la barre d'etat (prepares ici : les controles de l'interface
  // ne se lisent pas dans une fonction const). Le mode d'entree est toujours affiche.
  const std::string filter_names[] = { "", "Noir et blanc", "Sépia", "Inversion" };
  status_states.clear();
  status_states.push_back(style::label(gui.camera_touchpad ? "Pavé tactile" : "Souris"));
  if (gui.camera_fly)
    status_states.push_back("Vol");
  if (renderer.post.dof_enabled)
    status_states.push_back(style::label("Profondeur de champ, net à " + ofToString(static_cast<int>(focus_distance))));
  if (renderer.post.filter_mode > 0 && renderer.post.filter_mode <= 3)
    status_states.push_back(style::label("Filtre : " + filter_names[renderer.post.filter_mode]));
}

void Application::onFocusSelectionClicked()
{
  // distance entre la camera et le centre des elements 3D selectionnes
  glm::vec3 center(0.0f);
  int count = 0;
  for (SceneObject * object : scene.getSelection()) {
    if (object->screen_space)
      continue;
    center += object->getGlobalPosition();
    count++;
  }
  if (count == 0)
    return;

  center /= static_cast<float>(count);
  gui.dof_follow_target = false;
  gui.dof_focus = glm::distance(scene.camera.getGlobalPosition(), center);
}
