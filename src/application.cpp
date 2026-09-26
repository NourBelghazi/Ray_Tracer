// IFT3100A26_Triptyque/application.cpp
// Classe principale de l'application.

#include "application.h"

void Application::setup()
{
  ofSetWindowTitle("Ray_Tracer");

  ofLog() << "<app::setup>";

  renderer.setup();
}

void Application::draw()
{
  renderer.draw();
}

void Application::exit()
{
  ofLog() << "<app::exit>";
}

void Application::keyPressed(int key) {
	if (key == OF_KEY_LEFT_CONTROL || key == OF_KEY_RIGHT_CONTROL) {
		is_ctrl_pressed = true;
	}
	if (key == 's' || key == 'S') {
		s_key_pressed = true;
	}
}

void Application::keyReleased(int key) {
	if (key == ' ')
		renderer.image_export("render", "png");

	if (is_ctrl_pressed && (key == 'v' || key == 'V' || key == 22)) {
		renderer.pasteImage();
	}

	if (key == OF_KEY_BACKSPACE) {
		renderer.deleteSelectedElements();
		renderer.draw_copied_image = false;
	}

	if (key == OF_KEY_LEFT_CONTROL || key == OF_KEY_RIGHT_CONTROL) {
		is_ctrl_pressed = false;
	}

	if (key == 's' || key == 'S') {
		s_key_pressed = false;
	}

	if (key == 'i' || key == 'I') {
		renderer.importImage();
	}
}

void Application::mousePressed(int x, int y, int button) {

	if (button == 0 && !renderer.gui.isClickOnPanel(x, y)) {
		renderer.startSelection(x, y);
	}
}

void Application::mouseReleased(int x, int y, int button) {
	if (button == 0) {
		renderer.endSelection();
	}
}

void Application::mouseScrolled(int x, int y, float scrollX, float scrollY) {
	if (s_key_pressed) {
		renderer.ajustImageSaturation(scrollY*0.03);
	} else {
		renderer.scaleCopiedImage(scrollY * 0.05);
	}
}
