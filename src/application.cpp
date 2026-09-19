// IFT3100A26_Triptyque/application.cpp
// Classe principale de l'application.

#include "application.h"

void Application::setup()
{
  ofSetWindowTitle("triptyque panoramique");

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

void Application::keyReleased(int key) {
	if (key == ' ')
		renderer.image_export("render", "png");
}
