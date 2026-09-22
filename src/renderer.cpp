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

  // définir la valeur de l'espacement vertical et horizontal
  offset_vertical = 32;
  offset_horizontal = 32;

  // définir la résolution des images de destination
  image_width = 256;
  image_height = 256;

	//Remplir le vecteur de pochettes avec 9 images vides
	pochettes.resize(9);
	pochettes[0].load("bep.png");
	pochettes[1].load("brocoli.jpg");
	pochettes[2].load("colocs.jpg");
	pochettes[3].load("creed.jpg");
	pochettes[4].load("nirvana.jpg");
	pochettes[5].load("queen.jpg");
	pochettes[6].load("shrek.jpg");
	pochettes[7].load("simple.jpg");
	pochettes[8].load("weezer.png");


	for (int i = 0; i < pochettes.size(); i++) {
		pochettes[i].resize(image_width, image_height);
		pochettes[i].position = glm::vec2(
			offset_horizontal + (image_width + offset_horizontal) * (i % 3),
			offset_vertical + (image_height + offset_vertical) * (i / 3));
	}

  // chargement du code source des shaders
  shader.load(
    "image_tint_330_vs.glsl",
    "image_tint_330_fs.glsl");
}

void Renderer::draw()
{
  //shader.begin();

  drawPochettes();


  // draw pasted images
  for (auto& pasted : pasted_images) {
	  pasted.draw();
  }

  handleCroping();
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

	// selection rectangle
	if (is_selecting) {
		ofPushStyle();
		ofNoFill();
		ofSetColor(255);
		ofDrawRectangle(crop_x, crop_y, ofGetMouseX() - crop_x, ofGetMouseY() - crop_y);
		ofPopStyle();
	}
}

void Renderer::startSelection(int x, int y) {
	crop_x = x;
	crop_y = y;
	is_selecting = true;
}

void Renderer::endSelection() {
	if (!is_selecting)
		return;

	pending_copy = true;
	is_selecting = false;

	gui.setShowSaturation(true);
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
	int width = abs(x-crop_x);
	int height = abs(y-crop_y);
	int x0 = std::min(x, crop_x);
	int y0 = std::min(y, crop_y);
	copied_image.scale = 1.0f;
	copied_image.saturation = 1.0f;
	gui.saturation = 1.0f;
	copied_image.grabScreen(x0, y0, width, height);
	draw_copied_image = true;
	
	ofLog() << "<copied image: " << crop_x << ", " << crop_y << ", " << width << ", " << height << ">";
}

void Renderer::pasteImage() {
	if (!draw_copied_image || !copied_image.isAllocated())
		return;

	if (copied_image.getWidth() < 1 || copied_image.getHeight() < 1)
		return;

	Image pasted = copied_image;
	pasted.position = glm::vec2(ofGetMouseX(), ofGetMouseY());

	pasted_images.push_back(pasted);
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

void Renderer::drawPochettes() {
	for (auto& pochette : pochettes) {
		pochette.draw();
	}
}

void Renderer::onSaturationChanged(float& value) {
	if (draw_copied_image) {
		copied_image.setSaturation(value);
	}
}

void Renderer::onCropModeChanged(bool& enabled) {
	if (!enabled) {
		draw_copied_image = false;
		gui.setShowSaturation(false);
	}
}
