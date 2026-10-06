// IFT3100A26_Triptyque/application.cpp
// Classe principale de l'application.

#include "app/application.h"
#include "app/history.h"

void Application::setup()
{

  ofSetWindowTitle("Ray_Tracer");

  ofLog() << "<app::setup>";

  renderer.setup();
  gui.setup();
  scene.setup();

  select_tool.setup(&scene);
  crop_tool.setup(&scene, &gui);
  transform_tool.setup(&scene, &gui, &history);

  gui.crop_mode.addListener(this, &Application::onCropModeChanged);
  gui.transform_mode.addListener(this, &Application::onTransformModeChanged);
  gui.import_image_button.addListener(this, &Application::onImportImageClicked);
  gui.import_model_button.addListener(this, &Application::onImportModelClicked);
  gui.undo_button.addListener(this, &Application::onUndoClicked);
  gui.redo_button.addListener(this, &Application::onRedoClicked);

  setTool(&select_tool);
}

void Application::update() {
	transform_tool.update();
}

void Application::draw()
{
  ofSetBackgroundColor(gui.background_color.getParameter().cast<ofColor>().get());

  renderer.draw(scene);
  active_tool->drawOverlay();
  gui.draw();
}

void Application::exit()
{
  ofLog() << "<app::exit>";
}

void Application::setTool(Tool* tool)
{
  if (active_tool)
    active_tool->deactivate();
  active_tool = tool;
  active_tool->activate();
}

void Application::keyPressed(int key) 
{ 
  bool ctrl = ofGetKeyPressed(OF_KEY_LEFT_CONTROL) || ofGetKeyPressed(OF_KEY_RIGHT_CONTROL);
	if (!ctrl)
		return;

  int letter = key;
	if (key >= 1 && key <= 26)
		letter = 'a' + key - 1;
	else if (key >= 'A' && key <= 'Z')
		letter = key - 'A' + 'a';

  if (letter == 'z') 
  {
	  undo();
  } 
  else if (letter == 'y') 
  {
	  redo();
  }

}

void Application::keyReleased(int key) {

  if (key == ' ')
    renderer.imageExport("render", "png");

  if (key == OF_KEY_BACKSPACE) {
    scene.deleteSelectedElements();
    crop_tool.draw_copied_image = false;
	  history.clear();
  }

  if (key == 'i' || key == 'I') {
    importImage();
  }

  active_tool->keyReleased(key);
}

void Application::mousePressed(int x, int y, int button) {
  if (gui.isClickOnPanel(x, y))
    return;

  active_tool->mousePressed(x, y, button);
}

void Application::mouseReleased(int x, int y, int button) {
  active_tool->mouseReleased(x, y, button);
}

void Application::mouseScrolled(int x, int y, float scroll_x, float scroll_y) {
  active_tool->mouseScrolled(x, y, scroll_x, scroll_y);
}

void Application::mouseDragged(int x, int y, int button) {
	active_tool->mouseDragged(x, y, button);
}

void Application::importImage() {
	string file_path = askForFilePath();
	if (file_path.empty())
		return;

  auto imported = std::make_unique<Image>();
  if (imported->load(file_path)) {
    imported->resize(scene.image_width, scene.image_height);
    imported->setPosition(ofGetMouseX(), ofGetMouseY(), 0);
    scene.elements.push_back(std::move(imported));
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

void Application::onCropModeChanged(bool& enabled) {
  if (enabled) {
    gui.transform_mode = false;
    setTool(&crop_tool);
  }
  else if (!gui.transform_mode)
    setTool(&select_tool);
}

void Application::onTransformModeChanged(bool& enabled) {
  if (enabled) {
    gui.crop_mode = false;
    setTool(&transform_tool);
  }
  else if (!gui.crop_mode)
    setTool(&select_tool);
}

void Application::onImportImageClicked() {
  importImage();
}

void Application::onImportModelClicked() {
	string file_path = askForFilePath();
	if (file_path.empty())
		return;

  scene.loadModel(file_path);
}

void Application::onUndoClicked() {
	undo();
}

void Application::onRedoClicked() {
	redo();
}
