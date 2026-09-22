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


	for (auto& pochette : pochettes) {
		pochette.resize(image_width, image_height);
	}

  // ajuster la résolution de la fenêtre en fonction de la résolution de l'image source et des espacements
  ofSetWindowShape(
		(pochettes[0].getWidth() + offset_horizontal) * 3 + offset_horizontal,
		(pochettes[0].getHeight() + offset_vertical) * 3 + offset_vertical);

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
	  pasted.image.draw(pasted.position);
  }

  handleCroping();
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
		copied_image.draw(ofGetMouseX(), ofGetMouseY(),
			copied_image.getWidth() * copied_image_scale,
			copied_image.getHeight() * copied_image_scale);
	}

	// selection rectangle
	if (ofGetMousePressed()) {
		ofPushStyle();
		ofNoFill();
		ofSetColor(255);
		ofDrawRectangle(crop_x, crop_y, ofGetMouseX() - crop_x, ofGetMouseY() - crop_y);
		ofPopStyle();
	}
}

void Renderer::image_export(const string name, const string extension) const {
	ofImage image;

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
	original_copied_image.grabScreen(x0, y0, width, height);
	copied_image.grabScreen(x0, y0, width, height);
	draw_copied_image = true;
	
	ofLog() << "<copied image: " << crop_x << ", " << crop_y << ", " << width << ", " << height << ">";
}

void Renderer::pasteImage() {
	if (!copied_image.isAllocated())
		return;

	int width = static_cast<int>(copied_image.getWidth() * copied_image_scale);
	int height = static_cast<int>(copied_image.getHeight() * copied_image_scale);

	if (width < 1 || height < 1)
		return;

	PastedImage pasted;
	pasted.image = copied_image;
	pasted.image.resize(width, height);
	pasted.position = glm::vec2(ofGetMouseX(), ofGetMouseY());

	pasted_images.push_back(pasted);
}

void Renderer::scaleCopiedImage(float amount) {
	if (draw_copied_image) {
		copied_image_scale += amount;
	}
}

void Renderer::ajustImageSaturation(float amount) {
	if (draw_copied_image) {
		copied_image_saturation += amount;
		
		ofPixels& original_pixels = original_copied_image.getPixels();
		ofPixels & copied_pixels = copied_image.getPixels();
		int width = original_copied_image.getWidth();
		int height = original_copied_image.getHeight();

		for (int y = 0; y < height; y++) {
			for (int x = 0; x < width; x++) {
				ofColor c = original_pixels.getColor(x, y);
				c.setSaturation(c.getSaturation() * copied_image_saturation);
				copied_pixels.setColor(x, y, c);
			}
		}
		copied_image.update();
	}
}

void Renderer::drawPochettes() {
	//shader.setUniformTexture("image", pochettes[0].getTexture(), 1);
	//shader.setUniform4f("tint", 1.0f, 0.0f, 0.0f, 1.0f);

	// dessiner l'image de gauche
	pochettes[0].draw(
		offset_horizontal,
		offset_vertical,
		image_width,
		image_height);

	//shader.setUniformTexture("image", pochettes[1].getTexture(), 1);
	//shader.setUniform4f("tint", 0.0f, 1.0f, 0.0f, 1.0f);

	// dessiner l'image du centre
	pochettes[1].draw(
		image_width * 1 + offset_horizontal * 2,
		offset_vertical,
		image_width,
		image_height);

	//shader.setUniformTexture("image", pochettes[2].getTexture(), 1);
	//shader.setUniform4f("tint", 0.0f, 0.0f, 1.0f, 1.0f);

	// dessiner l'image de droite
	pochettes[2].draw(
		image_width * 2 + offset_horizontal * 3,
		offset_vertical,
		image_width,
		image_height);

	//shader.setUniformTexture("image", pochettes[3].getTexture(), 1);
	//shader.setUniform4f("tint", 0.0f, 0.0f, 1.0f, 1.0f);

	// dessiner l'image de droite
	pochettes[3].draw(
		offset_horizontal,
		image_height + offset_vertical * 2,
		image_width,
		image_height);

	//shader.setUniformTexture("image", pochettes[4].getTexture(), 1);
	//shader.setUniform4f("tint", 0.0f, 1.0f, 0.0f, 1.0f);

	// dessiner l'image du centre
	pochettes[4].draw(
		image_width * 1 + offset_horizontal * 2,
		image_height + offset_vertical * 2,
		image_width,
		image_height);

	//shader.setUniformTexture("image", pochettes[5].getTexture(), 1);
	//shader.setUniform4f("tint", 0.0f, 0.0f, 1.0f, 1.0f);

	// dessiner l'image de droite
	pochettes[5].draw(
		image_width * 2 + offset_horizontal * 3,
		image_height + offset_vertical * 2,
		image_width,
		image_height);

	//shader.setUniformTexture("image", pochettes[6].getTexture(), 1);
	//shader.setUniform4f("tint", 1.0f, 0.0f, 0.0f, 1.0f);

	// dessiner l'image de gauche
	pochettes[6].draw(
		offset_horizontal,
		image_height * 2 + offset_vertical * 3,
		image_width,
		image_height);

	//shader.setUniformTexture("image", pochettes[7].getTexture(), 1);
	//shader.setUniform4f("tint", 0.0f, 1.0f, 0.0f, 1.0f);

	// dessiner l'image du centre
	pochettes[7].draw(
		image_width * 1 + offset_horizontal * 2,
		image_height * 2 + offset_vertical * 3,
		image_width,
		image_height);

	//shader.setUniformTexture("image", pochettes[8].getTexture(), 1);
	//shader.setUniform4f("tint", 0.0f, 0.0f, 1.0f, 1.0f);

	// dessiner l'image de droite
	pochettes[8].draw(
		image_width * 2 + offset_horizontal * 3,
		image_height * 2 + offset_vertical * 3,
		image_width,
		image_height);
}
