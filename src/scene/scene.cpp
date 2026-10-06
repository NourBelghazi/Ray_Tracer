#include "scene/scene.h"
#include "scene/2d/image.h"
#include "scene/3d/model.h"

void Scene::setup()
{
  offset_vertical = 32;
  offset_horizontal = 32;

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
    pochette->setPosition(
      offset_horizontal + (image_width + offset_horizontal) * (i % 3),
      offset_vertical + (image_height + offset_vertical) * (i / 3),
      0);
    elements.push_back(std::move(pochette));
  }

  //set up la camera pour regarder vers l'origine de la scène
  camera.setPosition(50, 50, 100);
  camera.lookAt(glm::vec3(0, 0, 0));
}

void Scene::clearSelection()
{
  for (auto& element : elements)
    element->selected = false;
}

void Scene::deleteSelectedElements()
{
  elements.erase(std::remove_if(elements.begin(), elements.end(), [](const std::unique_ptr<SceneObject>& element) { return element->selected; }),
    elements.end());
}

void Scene::loadModel(const string& file_path)
{
	auto model = std::make_unique<Model>();
	model.get()->model.load(file_path);
	model.get()->model.setRotation(0, 180, 0, 0, 1);
	model.get()->camera = &camera;

  elements.push_back(std::move(model));
}
