// IFT3100A26_Triptyque/application.cpp
// Classe principale de l'application.

#include "app/application.h"

void Application::setup()
{
  ofSetWindowTitle("Ray_Tracer");

  ofLog() << "<app::setup>";

  renderer.setup();
  cursor_manager.setup();
  gui.setup({ &select_tool, &crop_tool });
  scene.setup();

  select_tool.setup(&scene);
  crop_tool.setup(&scene, &gui);

  ofAddListener(gui.toolbar.tool_selected, this, &Application::onToolSelected);
  gui.import_button.addListener(this, &Application::onImportClicked);

  palette.replaceWith(generateHarmony(ofColor(230, 90, 60), Harmony::Analogous));
  palette_panel.setup(palette, gui.fill_color.getParameter());
  ofAddListener(palette_panel.fill_color_picked, this, &Application::onPaletteFillPicked);
  ofAddListener(palette_panel.background_color_picked, this, &Application::onPaletteBackgroundPicked);

  hierarchy_panel.setup(scene);
  inspector_panel.setup();

  gui.toolbar.select(&select_tool);
}

void Application::update()
{
  const int x = ofGetMouseX();
  const int y = ofGetMouseY();
  cursor_manager.apply(isOverInterface(x, y) ? CursorType::Arrow : active_tool->getCursor(x, y));

  inspector_panel.inspect(scene.getSingleSelection());
  layoutSidePanels();
}

void Application::draw()
{
  ofSetBackgroundColor(gui.background_color.get());

  renderer.draw(scene);
  active_tool->drawOverlay();
  gui.draw(buildStatusReport());
  palette_panel.draw();
  hierarchy_panel.draw();
  inspector_panel.draw();
}

void Application::exit()
{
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
}

void Application::keyReleased(int key) {
  if (key == ' ')
    renderer.imageExport("render", "png");

  if (key == OF_KEY_BACKSPACE) {
    scene.deleteSelectedElements();
    crop_tool.draw_copied_image = false;
  }

  if (key == 'i' || key == 'I') {
    importImage();
  }

  if (key == 'g' || key == 'G')
    scene.groupSelection();

  if (key == 'u' || key == 'U')
    scene.ungroupSelection();

  inspector_panel.inspect(scene.getSingleSelection());

  active_tool->keyReleased(key);
}

void Application::mousePressed(int x, int y, int button) {
  if (palette_panel.contains(x, y))
    palette_panel.mousePressed(x, y, button);
  else if (hierarchy_panel.contains(x, y))
    hierarchy_panel.mousePressed(x, y, button);
  else if (!isOverInterface(x, y))
    active_tool->mousePressed(x, y, button);
}

void Application::mouseReleased(int x, int y, int button) {
  active_tool->mouseReleased(x, y, button);
}

void Application::mouseScrolled(int x, int y, float scroll_x, float scroll_y) {
  active_tool->mouseScrolled(x, y, scroll_x, scroll_y);
}

void Application::importImage() {
  ofFileDialogResult result = ofSystemLoadDialog("Importer une image");
  if (!result.bSuccess)
    return;

  auto imported = std::make_unique<Image>();
  if (imported->load(result.getPath())) {
    imported->resize(scene.image_width, scene.image_height);
    imported->setPosition(ofGetMouseX(), ofGetMouseY(), 0);
    scene.add(std::move(imported));
  }
}

StatusReport Application::buildStatusReport() const {
  StatusReport report;
  report.tool_name = active_tool->getName();
  report.tool_hint = active_tool->getUsageHint();
  report.element_count = scene.count();
  report.selection_count = scene.getSelection().size();
  return report;
}

bool Application::isOverInterface(int x, int y) const {
  return gui.contains(x, y)
    || palette_panel.contains(x, y)
    || hierarchy_panel.contains(x, y)
    || inspector_panel.contains(x, y);
}

void Application::layoutSidePanels() {
  const float column_left = ofGetWidth() - palette_panel.getShape().getWidth() - style::margin;
  palette_panel.place(glm::vec2(column_left, style::margin));

  const ofRectangle palette_shape = palette_panel.getShape();
  hierarchy_panel.place(glm::vec2(column_left, palette_shape.getBottom() + style::panel_gap), palette_shape.getWidth());

  const ofRectangle hierarchy_shape = hierarchy_panel.getShape();
  inspector_panel.place(glm::vec2(column_left, hierarchy_shape.getBottom() + style::panel_gap));
}

void Application::onToolSelected(Tool*& tool) {
  setTool(tool);
}

void Application::onImportClicked() {
  importImage();
}

void Application::onPaletteFillPicked(const ofColor& color) {
  gui.fill_color.set(color);
  for (SceneObject* element : scene.getSelection())
    element->setFillColor(color);
}

void Application::onPaletteBackgroundPicked(const ofColor& color) {
  gui.background_color.set(color);
}
