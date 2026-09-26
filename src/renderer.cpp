// IFT3100A26_Triptyque/renderer.cpp
// Classe responsable du rendu de l'application.

#include "renderer.h"

void Renderer::setup()
{
  ofSetFrameRate(60);

  // couleur de l'arrière-plan
  ofSetBackgroundColor(31);

  // mode d'échantillonnage des coordonnées de texture
  ofDisableArbTex();

  gui.setup();
  gui.saturation.addListener(this, &Renderer::onSaturationChanged);
  gui.crop_mode.addListener(this, &Renderer::onCropModeChanged);
  gui.importButton.addListener(this, &Renderer::onImportClicked);

  // définir la valeur de l'espacement vertical et horizontal
  offset_vertical = 32;
  offset_horizontal = 32;

  // définir la résolution des images de destination
  image_width = 256;
  image_height = 256;

	const std::vector<std::string> pochettes = {
		"bep.png", "brocoli.jpg", "colocs.jpg",
		"creed.jpg", "nirvana.jpg", "queen.jpg",
		"shrek.jpg", "simple.jpg", "weezer.png" };

	for (int i = 0; i < pochettes.size(); i++) {
		auto pochette = std::make_unique<Image>();
		pochette->load(pochettes[i]);
		pochette->resize(image_width, image_height);
		pochette->position = glm::vec2(
			offset_horizontal + (image_width + offset_horizontal) * (i % 3),
			offset_vertical + (image_height + offset_vertical) * (i / 3));
		elements.push_back(std::move(pochette));
	}

  // chargement du code source des shaders
  shader.load(
    "image_tint_330_vs.glsl",
    "image_tint_330_fs.glsl");
}

void Renderer::draw()
{
  ofSetBackgroundColor(gui.backgroundColor.getParameter().cast<ofColor>().get());

  //shader.begin();

  drawElements();

  handleCroping();

  // selection rectangle
  if (is_selecting) {
	  ofPushStyle();
	  ofNoFill();
	  if (gui.crop_mode && !isCropSizeValid(ofGetMouseX(), ofGetMouseY()))
		  ofSetColor(255, 0, 0);
	  else
		  ofSetColor(255);
	  ofDrawRectangle(selection_x, selection_y, ofGetMouseX() - selection_x, ofGetMouseY() - selection_y);
	  ofPopStyle();
  }

  gui.draw();
  //shader.end();
}

void Renderer::handleCroping() {
	// copy selection on mouse release
	if (pending_copy) {
		copyImage(ofGetMouseX(), ofGetMouseY());
		pending_copy = false;
	}

	// draw copied image at mouse position
	if (draw_copied_image) {
		copied_image.position = glm::vec2(ofGetMouseX(), ofGetMouseY());
		copied_image.draw();
	}
}

void Renderer::startSelection(int x, int y) {
	is_selecting = true;
	selection_x = x;
	selection_y = y;
}

void Renderer::endSelection() {
	if (!is_selecting)
		return;

	is_selecting = false;

	if (gui.crop_mode) {
		if (!isCropSizeValid(ofGetMouseX(), ofGetMouseY()))
			return;

		pending_copy = true;
		gui.setShowSaturation(true);
	}
	else {
		clearSelection();

		ofRectangle selection(glm::vec2(selection_x, selection_y), glm::vec2(ofGetMouseX(), ofGetMouseY()));

		for (auto & element : elements) {
			ofRectangle bounds(element->position, element->getWidth(), element->getHeight());
			if (selection.intersects(bounds)) {
				element->selected = true;
				selected_elements.push_back(element.get());
			}
		}
	}
}

void Renderer::clearSelection() {
	for (auto* element : selected_elements)
		element->selected = false;
	selected_elements.clear();
}

bool Renderer::isCropSizeValid(int x, int y) const {
	return abs(x - selection_x) >= min_crop_size && abs(y - selection_y) >= min_crop_size;
}

void Renderer::image_export(const string name, const string extension) const {
	Image image;

	string time_stamp = ofGetTimestampString("-%y%m%d-%H%M%S-%i");
	string file_name = name + time_stamp + "." + extension;

	image.grabScreen(0, 0, ofGetWindowWidth(), ofGetWindowHeight());
	image.save(file_name);

	ofLog() << "<export image: " << file_name << ">";
}

void Renderer::copyImage(int x, int y) {
	int width = abs(x-selection_x);
	int height = abs(y-selection_y);
	int x0 = std::min(x, selection_x);
	int y0 = std::min(y, selection_y);
	copied_image.scale = 1.0f;
	copied_image.saturation = 1.0f;
	gui.saturation = 1.0f;
	copied_image.grabScreen(x0, y0, width, height);
	draw_copied_image = true;
	
	ofLog() << "<copied image: " << selection_x << ", " << selection_y << ", " << width << ", " << height << ">";
}

void Renderer::pasteImage() {
	if (!draw_copied_image || !copied_image.isAllocated())
		return;

	if (copied_image.getWidth() < 1 || copied_image.getHeight() < 1)
		return;

	auto pasted = std::make_unique<Image>(copied_image);
	pasted->position = glm::vec2(ofGetMouseX(), ofGetMouseY());

	elements.push_back(std::move(pasted));
}

void Renderer::deleteSelectedElements() {
	if (selected_elements.size() > 0) {
		elements.erase(std::remove_if(elements.begin(), elements.end(), [](const std::unique_ptr<Element2D> & element) { return element->selected; }),
			elements.end());
		selected_elements.clear();
	}
}

void Renderer::scaleCopiedImage(float amount) {
	if (draw_copied_image) {
		copied_image.scale += amount;
	}
}

void Renderer::ajustImageSaturation(float amount) {
	if (draw_copied_image) {
		gui.saturation = ofClamp(gui.saturation + amount, gui.saturation.getMin(), gui.saturation.getMax());
	}
}

void Renderer::importImage() {
	ofFileDialogResult result = ofSystemLoadDialog("Importer une image");
	if (!result.bSuccess)
		return;

	auto imported = std::make_unique<Image>();
	if (imported->load(result.getPath())) {
		imported->resize(image_width, image_height);
		imported->position = glm::vec2(ofGetMouseX(), ofGetMouseY());
		elements.push_back(std::move(imported));
	}
}

void Renderer::onImportClicked() {
	importImage();
}

void Renderer::drawElements() {
	for (auto& element : elements) {
		element->draw();
		if (element->selected)
			element->drawSelection();
	}
}

void Renderer::onSaturationChanged(float& value) {
	if (draw_copied_image) {
		copied_image.setSaturation(value);
	}
}

void Renderer::onCropModeChanged(bool& enabled) {
	if (enabled) {
		clearSelection();
	}
	else {
		draw_copied_image = false;
		gui.setShowSaturation(false);
	}
}
