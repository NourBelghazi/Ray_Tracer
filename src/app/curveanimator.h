// Courbe d'animation (critere 8.5) : des objets 3D suivent une courbe parametrique
// en fonction du temps. Quatre attributs sont animes a partir de l'echantillonnage
// de la courbe : la position, l'orientation (selon la tangente), la couleur
// (degrade le long de la courbe) et la vitesse (tweening : depart et arrivee en douceur).

#pragma once

#include "ofMain.h"
#include "scene/scene.h"
#include "scene/3d/parametriccurve.h"

class CurveAnimator
{
public:

  float duration = 4.0f;   // secondes pour un aller sur la courbe

  void start(ParametricCurve * curve, const std::vector<SceneObject *> & objects);
  void stop();
  void update(const Scene & scene);
  bool isRunning() const;
  bool isAnimated(const SceneObject * object) const;

  // point et tangente a la fraction u (0 a 1) de la longueur d'un chemin echantillonne
  static void sampleByLength(const std::vector<glm::vec3> & path, float u, glm::vec3 & point, glm::vec3 & tangent);

private:

  struct Rider
  {
    SceneObject * object = nullptr;
    glm::vec3 position;      // etat d'origine, remis a l'arret
    glm::quat orientation;
    ofColor color;
    float offset = 0.0f;     // decalage de phase quand plusieurs objets suivent la courbe
  };

  ParametricCurve * curve = nullptr;
  std::vector<Rider> riders;
  float start_time = 0.0f;
};
