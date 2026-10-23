#include "ui/histogrampanel.h"
#include "ui/style.h"

void HistogramPanel::setup(Scene& scene, Renderer& renderer)
{
  this->scene = &scene;
  this->renderer = &renderer;
}

void HistogramPanel::capture()
{
  // appelee juste apres le rendu de la scene, avant l'interface ;
  // recalcul 4 fois par seconde pour ne pas ralentir l'affichage
  if (!visible || !isRefreshDue())
    return;

  last_refresh = ofGetElapsedTimef();

  if (source == Source::Selection)
    captureSelection();
  else
    captureScreen();
}

void HistogramPanel::captureSelection()
{
  const std::vector<SceneObject*> selection = scene->getSelection();
  if (selection.empty()) {
    histogram.clear();
    captured_pixels.clear();
    source_name = "";
    has_data = false;
    return;
  }

  const int width = ofGetWidth();
  const int height = ofGetHeight();
  if (width <= 0 || height <= 0)
    return;
  if (!selection_fbo.isAllocated() || selection_fbo.getWidth() != width || selection_fbo.getHeight() != height) {
    ofFboSettings settings;
    settings.width = width;
    settings.height = height;
    settings.internalformat = GL_RGBA;
    settings.useDepth = true;
    selection_fbo.allocate(settings);
  }

  // on redessine seulement la selection (et le contenu des groupes selectionnes)
  // sur un fond transparent : les pixels du fond ont alpha = 0 et sont ignores
  ofPixels pixels;
  pixels.allocate(width, height, OF_PIXELS_RGBA);

  selection_fbo.begin();
  ofClear(0, 0, 0, 0);
  renderer->drawOnly(*scene, &HistogramPanel::isInSelection);
  glPixelStorei(GL_PACK_ALIGNMENT, 4);
  glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels.getData());
  selection_fbo.end();

  histogram.compute(pixels);
  captured_pixels = pixels;

  source_name = (selection.size() == 1) ? selection.front()->name : ofToString(selection.size()) + " éléments";
  has_data = true;
}

void HistogramPanel::captureScreen()
{
  ofImage screen;
  screen.setUseTexture(false);
  screen.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
  histogram.compute(screen.getPixels());
  captured_pixels = screen.getPixels();
  source_name = "Rendu de la scène";
  has_data = true;
}

bool HistogramPanel::isInSelection(const SceneObject& object)
{
  // un element compte s'il est selectionne ou si un de ses parents (groupe) l'est
  for (const SceneObject* current = &object; current; current = current->getParentObject())
    if (current->selected)
      return true;
  return false;
}

void HistogramPanel::place(const glm::vec2& top_left)
{
  this->top_left = top_left;
}

void HistogramPanel::draw() const
{
  if (!visible)
    return;

  const ofRectangle shape = getShape();

  // meme design que le repere XYZ : panneau mat en relief
  style::drawMatteBox(shape);

  // fine ligne sous le titre
  ofPushStyle();
  ofSetColor(0, 0, 0, 120);
  ofDrawLine(shape.x + style::padding, shape.y + header_height, shape.getRight() - style::padding, shape.y + header_height);
  ofPopStyle();

  const std::string short_name = source_name.size() > 24 ? source_name.substr(0, 23) + "." : source_name;
  const std::string title = short_name.empty() ? "Histogramme" : "Histogramme : " + short_name;
  style::drawTextLines({ title }, shape.x + style::padding, shape.y + style::padding, style::text);

  drawButtons();
  drawGrid();
  drawCurves();
  drawRamp();
  drawStats();
  drawPixelMarkers();
  drawHover();
}

bool HistogramPanel::contains(int x, int y) const
{
  return visible && getShape().inside(x, y);
}

void HistogramPanel::mousePressed(int x, int y, int button)
{
  for (int i = 0; i < mode_count; i++) {
    if (getModeRect(i).inside(x, y)) {
      mode = static_cast<Mode>(i);
      return;
    }
  }

  if (getScaleRect().inside(x, y)) {
    log_scale = !log_scale;
    return;
  }

  if (getSourceRect().inside(x, y)) {
    source = (source == Source::Selection) ? Source::Scene : Source::Selection;
    has_data = false;
    source_name = "";
    forceRefresh();
  }
}

void HistogramPanel::setPointerOverScene(bool over_scene)
{
  pointer_over_scene = over_scene;
}

void HistogramPanel::toggle()
{
  visible = !visible;
  forceRefresh();
}

ofRectangle HistogramPanel::getShape() const
{
  const float width = graph_width + 2.0f * style::padding;
  const float height = header_height + style::padding
    + button_height + style::padding
    + graph_height + ramp_height + style::padding
    + style::getTextLinesHeight(text_line_count) + style::padding;
  return ofRectangle(top_left.x, top_left.y, width, height);
}

bool HistogramPanel::isRefreshDue() const
{
  return last_refresh < 0.0f || ofGetElapsedTimef() - last_refresh >= refresh_interval;
}

void HistogramPanel::forceRefresh()
{
  last_refresh = -1.0f;
}

ofRectangle HistogramPanel::getModeRect(int index) const
{
  const float top = top_left.y + header_height + style::padding;
  const float left = top_left.x + style::padding + index * (button_width + 2.0f);
  return ofRectangle(left, top, button_width, button_height);
}

ofRectangle HistogramPanel::getScaleRect() const
{
  const ofRectangle last_mode = getModeRect(mode_count - 1);
  return ofRectangle(last_mode.getRight() + 8.0f, last_mode.y, scale_width, button_height);
}

ofRectangle HistogramPanel::getSourceRect() const
{
  const ofRectangle shape = getShape();
  const float top = top_left.y + header_height + style::padding;
  return ofRectangle(shape.getRight() - style::padding - source_width, top, source_width, button_height);
}

ofRectangle HistogramPanel::getGraphRect() const
{
  const float top = top_left.y + header_height + style::padding + button_height + style::padding;
  return ofRectangle(top_left.x + style::padding, top, graph_width, graph_height);
}

ofRectangle HistogramPanel::getRampRect() const
{
  const ofRectangle graph = getGraphRect();
  return ofRectangle(graph.x, graph.getBottom(), graph.width, ramp_height);
}

float HistogramPanel::valueToX(float value) const
{
  const ofRectangle graph = getGraphRect();
  return graph.x + value / (Histogram::value_count - 1) * graph.width;
}

float HistogramPanel::countToHeight(int count, int max_count) const
{
  if (count <= 0 || max_count <= 0)
    return 0.0f;

  // lineaire    : h = compte / max x hauteur
  // logarithmique : h = log(1 + compte) / log(1 + max) x hauteur
  const float ratio = log_scale
    ? std::log1p(static_cast<float>(count)) / std::log1p(static_cast<float>(max_count))
    : static_cast<float>(count) / max_count;
  return ratio * graph_height;
}

HistogramChannel HistogramPanel::getStatsChannel() const
{
  // en mode RGB, les statistiques portent sur la luminosite
  return (mode == Mode::Rgb)
    ? HistogramChannel::Luminance
    : static_cast<HistogramChannel>(static_cast<int>(mode));
}

std::string HistogramPanel::getModeLabel(int index)
{
  switch (index) {
  case 0: return "L";
  case 1: return "R";
  case 2: return "G";
  case 3: return "B";
  default: return "RGB";
  }
}

ofColor HistogramPanel::getChannelColor(HistogramChannel channel)
{
  switch (channel) {
  case HistogramChannel::Red: return ofColor(235, 70, 70);
  case HistogramChannel::Green: return ofColor(70, 210, 100);
  case HistogramChannel::Blue: return ofColor(80, 140, 255);
  default: return ofColor(225);
  }
}

void HistogramPanel::drawButton(const ofRectangle& rect, const std::string& label, bool active) const
{
  ofPushStyle();
  ofFill();
  ofSetColor(active ? ofColor(0, 130, 200) : style::header_background);
  ofDrawRectangle(rect);
  ofPopStyle();

  const float text_left = rect.getCenter().x - style::textWidth(label) / 2.0f;
  style::drawTextLines({ label }, text_left, rect.y + 2.0f, style::text);
}

void HistogramPanel::drawButtons() const
{
  for (int i = 0; i < mode_count; i++)
    drawButton(getModeRect(i), getModeLabel(i), static_cast<int>(mode) == i);

  drawButton(getScaleRect(), log_scale ? "Log" : "Lin", false);
  drawButton(getSourceRect(), source == Source::Selection ? "Sélection" : "Scène", false);
}

void HistogramPanel::drawGrid() const
{
  const ofRectangle graph = getGraphRect();

  // graphique creuse dans le panneau
  style::drawInsetBox(graph, ofColor(14, 14, 16));

  ofPushStyle();

  // reperes verticaux a 64, 128 et 192
  ofSetColor(255, 255, 255, 28);
  for (int value : { 64, 128, 192 })
    ofDrawLine(valueToX(value), graph.y, valueToX(value), graph.getBottom());

  // reperes horizontaux a 25 %, 50 % et 75 % de la hauteur
  for (int k = 1; k <= 3; k++) {
    const float y = graph.getBottom() - graph.height * k / 4.0f;
    ofDrawLine(graph.x, y, graph.getRight(), y);
  }
  ofPopStyle();

  if (!has_data || histogram.getPixelCount() == 0) {
    const std::string message = (source == Source::Selection) ? "Sélectionnez un élément" : "Calcul...";
    style::drawTextLines({ message }, graph.x + style::padding, graph.getCenter().y - 6.0f, style::hint_text);
  }
}

void HistogramPanel::drawCurves() const
{
  if (!has_data || histogram.getPixelCount() == 0)
    return;

  if (mode == Mode::Rgb) {
    // les 3 canaux partagent la meme echelle pour rester comparables
    const int max_count = std::max({
      histogram.getMaxCount(HistogramChannel::Red),
      histogram.getMaxCount(HistogramChannel::Green),
      histogram.getMaxCount(HistogramChannel::Blue) });

    for (HistogramChannel channel : { HistogramChannel::Red, HistogramChannel::Green, HistogramChannel::Blue })
      drawCurve(channel, max_count, getChannelColor(channel), true);
  } else {
    const HistogramChannel channel = getStatsChannel();
    drawCurve(channel, histogram.getMaxCount(channel), getChannelColor(channel), false);
  }
}

void HistogramPanel::drawCurve(HistogramChannel channel, int max_count, const ofColor& color, bool additive) const
{
  if (max_count <= 0)
    return;

  const float bottom = getGraphRect().getBottom();

  // zone pleine : bande de triangles entre la base et la courbe
  ofMesh fill;
  fill.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);
  ofPolyline outline;

  for (int i = 0; i < Histogram::value_count; i++) {
    const float x = valueToX(i);
    const float y = bottom - countToHeight(histogram.getCount(channel, i), max_count);
    fill.addVertex(glm::vec3(x, bottom, 0.0f));
    fill.addVertex(glm::vec3(x, y, 0.0f));
    outline.addVertex(x, y);
  }

  ofPushStyle();
  if (additive)
    ofEnableBlendMode(OF_BLENDMODE_ADD);
  else
    ofEnableAlphaBlending();

  ofSetColor(color, additive ? 120 : 90);
  fill.draw();

  ofSetColor(color, 230);
  ofSetLineWidth(1.5f);
  outline.draw();
  ofPopStyle();
  ofEnableAlphaBlending();
}

void HistogramPanel::drawRamp() const
{
  // bande degradee : de 0 (noir) a 255 (couleur du canal)
  const ofRectangle ramp = getRampRect();
  const ofColor end = (mode == Mode::Rgb) ? ofColor(255) : getChannelColor(getStatsChannel());

  ofMesh mesh;
  mesh.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);
  mesh.addVertex(glm::vec3(ramp.x, ramp.y, 0.0f));
  mesh.addColor(ofColor::black);
  mesh.addVertex(glm::vec3(ramp.x, ramp.getBottom(), 0.0f));
  mesh.addColor(ofColor::black);
  mesh.addVertex(glm::vec3(ramp.getRight(), ramp.y, 0.0f));
  mesh.addColor(end);
  mesh.addVertex(glm::vec3(ramp.getRight(), ramp.getBottom(), 0.0f));
  mesh.addColor(end);
  mesh.draw();
}

void HistogramPanel::drawStats() const
{
  const ofRectangle ramp = getRampRect();
  const float text_top = ramp.getBottom() + style::padding;

  if (!has_data || histogram.getPixelCount() == 0) {
    style::drawTextLines({ "", "", "H : afficher / masquer" }, ramp.x, text_top, style::hint_text);
    return;
  }

  const HistogramChannel channel = getStatsChannel();
  const std::string label = (mode == Mode::Rgb) ? "  (L)" : "";

  const std::string first = "Pixels " + ofToString(histogram.getPixelCount())
    + "   Min " + ofToString(histogram.getMinValue(channel))
    + "   Max " + ofToString(histogram.getMaxValue(channel));
  const std::string second = "Moyenne " + ofToString(histogram.getMean(channel), 1)
    + "   Médiane " + ofToString(histogram.getMedian(channel)) + label;

  style::drawTextLines({ first, second }, ramp.x, text_top, style::text);
  // ligne 3 : couleur du pixel sous la souris dans la scene
  ofColor color;
  if (getPixelUnderMouse(color)) {
    const std::string pixel = "Souris (" + ofToString(ofGetMouseX()) + "," + ofToString(ofGetMouseY()) + ")"
      + " R" + ofToString(static_cast<int>(color.r))
      + " G" + ofToString(static_cast<int>(color.g))
      + " B" + ofToString(static_cast<int>(color.b))
      + " L" + ofToString(toLuminance(color));
    style::drawTextLines({ pixel }, ramp.x, text_top + style::getTextLinesHeight(2), style::text);
  } else {
    style::drawTextLines({ "Survol : valeur    H : masquer" }, ramp.x, text_top + style::getTextLinesHeight(2), style::hint_text);
  }
}

void HistogramPanel::drawHover() const
{
  if (!has_data || histogram.getPixelCount() == 0)
    return;

  const ofRectangle graph = getGraphRect();
  const ofRectangle zone(graph.x, graph.y, graph.width, graph.height + ramp_height);
  const float mouse_x = static_cast<float>(ofGetMouseX());
  const float mouse_y = static_cast<float>(ofGetMouseY());
  if (!zone.inside(mouse_x, mouse_y))
    return;

  const float ratio = (mouse_x - graph.x) / graph.width;
  const int value = static_cast<int>(std::round(ofClamp(ratio, 0.0f, 1.0f) * (Histogram::value_count - 1)));
  const float x = valueToX(value);

  // colonne en surbrillance
  ofPushStyle();
  ofSetColor(255, 255, 255, 200);
  ofSetLineWidth(1.0f);
  ofDrawLine(x, graph.y, x, graph.getBottom() + ramp_height);
  ofPopStyle();

  // bulle d'information pres de la souris
  std::vector<std::string> lines = { "Valeur " + ofToString(value) };
  if (mode == Mode::Rgb) {
    lines.push_back("R " + ofToString(histogram.getCount(HistogramChannel::Red, value)));
    lines.push_back("G " + ofToString(histogram.getCount(HistogramChannel::Green, value)));
    lines.push_back("B " + ofToString(histogram.getCount(HistogramChannel::Blue, value)));
  } else {
    lines.push_back(ofToString(histogram.getCount(getStatsChannel(), value)) + " pixels");
  }

  float longest = 0.0f;
  for (const std::string& line : lines)
    longest = std::max(longest, style::textWidth(line));

  const float box_width = longest + 2.0f * style::padding;
  const float box_height = style::getTextLinesHeight(lines.size()) + 2.0f * style::padding;
  float box_x = mouse_x + 14.0f;
  float box_y = mouse_y - box_height - 6.0f;
  if (box_x + box_width > ofGetWidth())
    box_x = mouse_x - box_width - 14.0f;
  if (box_y < 0.0f)
    box_y = mouse_y + 14.0f;

  ofPushStyle();
  ofFill();
  ofSetColor(30, 30, 30, 235);
  ofDrawRectangle(box_x, box_y, box_width, box_height);
  ofNoFill();
  ofSetColor(0, 130, 200);
  ofDrawRectangle(box_x, box_y, box_width, box_height);
  ofPopStyle();

  style::drawTextLines(lines, box_x + style::padding, box_y + style::padding, style::text);
}

bool HistogramPanel::getPixelUnderMouse(ofColor& color) const
{
  // la souris doit etre sur la scene (pas sur un panneau)
  if (!has_data || !pointer_over_scene || !captured_pixels.isAllocated())
    return false;

  const int x = ofGetMouseX();
  const int y = ofGetMouseY();
  if (x < 0 || y < 0 || x >= static_cast<int>(captured_pixels.getWidth()) || y >= static_cast<int>(captured_pixels.getHeight()))
    return false;

  color = captured_pixels.getColor(x, y);

  // en mode selection, un pixel transparent est hors de la selection
  if (captured_pixels.getNumChannels() == 4 && color.a == 0)
    return false;
  return true;
}

void HistogramPanel::drawPixelMarkers() const
{
  // reperes verticaux : ou se situe le pixel sous la souris dans l'histogramme
  ofColor color;
  if (!getPixelUnderMouse(color))
    return;

  const ofRectangle graph = getGraphRect();
  auto marker = [&](int value, const ofColor& marker_color) {
    const float x = valueToX(value);
    ofSetColor(marker_color);
    ofDrawLine(x, graph.y, x, graph.getBottom() + ramp_height);
    ofDrawTriangle(x - 4.0f, graph.y, x + 4.0f, graph.y, x, graph.y + 6.0f);
  };

  ofPushStyle();
  ofFill();
  ofSetLineWidth(1.0f);
  if (mode == Mode::Luminance || mode == Mode::Rgb)
    marker(toLuminance(color), ofColor(255));
  if (mode == Mode::Red || mode == Mode::Rgb)
    marker(color.r, getChannelColor(HistogramChannel::Red));
  if (mode == Mode::Green || mode == Mode::Rgb)
    marker(color.g, getChannelColor(HistogramChannel::Green));
  if (mode == Mode::Blue || mode == Mode::Rgb)
    marker(color.b, getChannelColor(HistogramChannel::Blue));
  ofPopStyle();
}

int HistogramPanel::toLuminance(const ofColor& color)
{
  // L = 0.299 R + 0.587 G + 0.114 B
  return static_cast<int>(std::round(0.299f * color.r + 0.587f * color.g + 0.114f * color.b));
}
