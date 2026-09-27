// IFT3100A26_Triptyque/main.cpp
// Exemple d'échantillonnage dans une image chargée en mémoire pour en extraire 3 nouvelles images.
// Ces nouvelles images sont ensuite dessinées de gauche à droite avec un espacement horizontal et vertical.
// Un shader est utilisé pour appliquer une teinte sur les images.

#include "ofMain.h"
#include "app/application.h"

int main()
{
  // paramètres du contexte de rendu OpenGL
  ofGLFWWindowSettings window_settings;

  // option de redimensionnement de la fenêtre d'affichage
  window_settings.resizable = true;

  window_settings.setSize(1280, 720);

  // sélection de la version de OpenGL
  window_settings.setGLVersion(3, 3);

  // création de la fenêtre
  ofCreateWindow(window_settings);

  // démarrer l'exécution de l'application
  ofRunApp(new Application());
}
