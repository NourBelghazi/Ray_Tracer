#include "app/curveanimator.h"
#include <algorithm>
#include <cmath>
#include <set>

void CurveAnimator::start(ParametricCurve * curve, const std::vector<SceneObject *> & objects)
{
  stop();
  this->curve = curve;
  for (size_t i = 0; i < objects.size(); i++) {
    Rider rider;
    rider.object = objects[i];
    rider.position = objects[i]->getPosition();
    rider.orientation = objects[i]->getOrientationQuat();
    rider.color = objects[i]->getFillColor();
    rider.offset = 0.15f * static_cast<float>(i);
    riders.push_back(rider);
  }
  start_time = ofGetElapsedTimef();
}

void CurveAnimator::stop()
{
  // chaque objet reprend sa place, son orientation et sa couleur d'avant l'animation
  for (const Rider & rider : riders) {
    rider.object->setPosition(rider.position);
    rider.object->setOrientation(rider.orientation);
    rider.object->setFillColor(rider.color);
  }
  riders.clear();
  curve = nullptr;
}

bool CurveAnimator::isRunning() const
{
  return curve != nullptr;
}

bool CurveAnimator::isAnimated(const SceneObject * object) const
{
  for (const Rider & rider : riders)
    if (rider.object == object)
      return true;
  return false;
}

void CurveAnimator::sampleByLength(const std::vector<glm::vec3> & path, float u, glm::vec3 & point, glm::vec3 & tangent)
{
  // parametrage par la longueur d'arc : vitesse constante quel que soit l'espacement des echantillons
  float total = 0.0f;
  for (size_t i = 1; i < path.size(); i++)
    total += glm::distance(path[i - 1], path[i]);

  float remaining = ofClamp(u, 0.0f, 1.0f) * total;
  for (size_t i = 1; i < path.size(); i++) {
    const float length = glm::distance(path[i - 1], path[i]);
    if (remaining <= length || i + 1 == path.size()) {
      const float t = length > 0.0f ? ofClamp(remaining / length, 0.0f, 1.0f) : 0.0f;
      point = glm::mix(path[i - 1], path[i], t);
      tangent = length > 0.0f ? (path[i] - path[i - 1]) / length : glm::vec3(1.0f, 0.0f, 0.0f);
      return;
    }
    remaining -= length;
  }
  point = path.empty() ? glm::vec3(0.0f) : path.front();
  tangent = glm::vec3(1.0f, 0.0f, 0.0f);
}

void CurveAnimator::update(const Scene & scene)
{
  if (!isRunning())
    return;

  // la courbe ou un objet a pu etre supprime (ou annule) pendant l'animation
  std::set<const SceneObject *> present;
  scene.forEach([&present](SceneObject & object, int) { present.insert(&object); });
  riders.erase(std::remove_if(riders.begin(), riders.end(),
    [&present](const Rider & rider) { return present.count(rider.object) == 0; }), riders.end());
  if (present.count(curve) == 0 || riders.empty()) {
    stop();
    return;
  }

  std::vector<glm::vec3> path = curve->sample();
  if (path.size() < 2)
    return;
  const glm::mat4 to_world = curve->getGlobalTransformMatrix();
  for (glm::vec3 & p : path)
    p = glm::vec3(to_world * glm::vec4(p, 1.0f));

  const float elapsed = ofGetElapsedTimef() - start_time;
  for (Rider & rider : riders) {
    // aller-retour : u monte de 0 a 1 puis redescend
    const float phase = std::fmod(elapsed / std::max(0.1f, duration) + rider.offset, 2.0f);
    const float u = phase < 1.0f ? phase : 2.0f - phase;
    // tweening : interpolation cubique, l'objet ralentit aux deux bouts de la courbe
    const float eased = u * u * (3.0f - 2.0f * u);

    glm::vec3 point;
    glm::vec3 tangent;
    sampleByLength(path, eased, point, tangent);
    if (phase >= 1.0f)
      tangent = -tangent;   // au retour, l'objet regarde dans le sens du mouvement

    rider.object->setGlobalPosition(point);
    const glm::vec3 up = std::abs(tangent.y) > 0.95f ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
    rider.object->lookAt(point + tangent, up);

    // couleur : la teinte tourne d'un demi-cercle chromatique entre le debut et la fin de la courbe
    ofColor color = curve->getFillColor();
    color.setSaturation(std::max(color.getSaturation(), 170.0f));
    color.setHue(std::fmod(color.getHue() + 128.0f * eased, 255.0f));
    rider.object->setFillColor(color);
  }
}
