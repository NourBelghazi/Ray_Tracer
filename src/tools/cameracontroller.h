// Controle interactif de la camera (critere 5.1), disponible dans tous les outils :
//   clic droit + glisser             : orbite autour du point vise
//   clic du milieu ou maj + clic droit : panoramique
//   molette                          : zoom vers la souris
//   pave tactile (option)            : 2 doigts = orbite, maj = panoramique, pincer = zoom
//   1 / 3 / 7                        : vues de face, de cote, de dessus
//   0                                : reinitialiser
//   tab                              : mode vol (camera de Sasha, W/A/S/D) <-> orbite
//   k                                : camera suivante (5.2 : plusieurs cameras, chacune ses attributs)
//   .                                : cadrer la selection (5.4 : focus automatique)
// La souris modifie des valeurs visees ; la camera les rejoint en douceur
// (amorti exponentiel).

#pragma once

#include "ofMain.h"
#include "ui/style.h"
#include "scene/scene.h"
#include "ui/interface.h"

class CameraController
{
public:

  void setup(Scene* scene, Interface* gui);
  void update();
  void drawOverlay() const;
  void reset();
  void setView(float yaw, float pitch);
  void focusOn(const glm::vec3& min, const glm::vec3& max);

  bool isDragging() const;
  void mousePressed(int x, int y, int button);
  void mouseDragged(int x, int y);
  void mouseReleased();
  void mouseScrolled(int x, int y, float scroll_x, float scroll_y);
  std::string describe() const;
  float getDistance() const;

  void nextCamera();
  void addCamera();
  void selectCamera(int index);

private:

  struct Orbit
  {
    glm::vec3 target = glm::vec3(0.0f);
    float distance = 1.0f;
    float yaw = 0.0f;
    float pitch = 0.0f;
  };

  static constexpr float orbit_speed = 0.3f;      // degres par pixel
  static constexpr float pan_speed = 0.002f;      // fraction de la distance par pixel
  static constexpr float zoom_factor = 0.9f;      // r <- r x 0.9 par cran de molette
  static constexpr float max_pitch = 89.0f;       // evite de passer a l'envers
  static constexpr float min_distance = 1.0f;
  static constexpr float smoothing = 12.0f;       // k de l'amorti
  static constexpr float ortho_reference = 300.0f;
  static constexpr float focus_margin = 1.15f;    // marge autour de la selection cadree
  static constexpr float touchpad_speed = 4.0f;   // degres par unite de defilement
  static constexpr float gizmo_box = style::gizmo_box;   // cote du carre du repere
  static constexpr float gizmo_size = 30.0f;      // longueur des axes

  Scene* scene = nullptr;
  Interface* gui = nullptr;
  glm::vec3 start_position;

  // une camera = sa position (orbite) et ses propres attributs (5.2)
  struct CameraSlot
  {
    std::string name;
    Orbit orbit;
    float fov = 60.0f;
    float near_clip = 1.0f;
    float far_clip = 5000.0f;
    bool ortho = false;
  };
  static constexpr int max_cameras = 8;
  std::vector<CameraSlot> cameras;
  int active_camera = 0;

  void saveActiveCamera();
  void loadCamera(const CameraSlot& slot);
  void drawOtherCameras() const;
  void onNextCameraClicked();
  void onAddCameraClicked();

  Orbit goal;
  Orbit current;

  bool orbiting = false;
  bool panning = false;
  bool was_flying = false;
  int last_x = 0;
  int last_y = 0;

  void applyAttributes();
  void applyToCamera();
  void drawTargetMarker() const;
  void drawAxesGizmo() const;
  void zoomToward(int x, int y, float steps);
  void onResetClicked();
  void syncFromCamera();
};
