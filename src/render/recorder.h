// Enregistreur de sequence d'images (critere 1.2).
// Capture le rendu de la scene a intervalle regulier pendant une duree
// choisie et sauvegarde chaque image dans un dossier numerote.
// La sauvegarde des fichiers se fait dans un fil d'execution separe
// pour ne pas ralentir l'affichage.

#pragma once

#include "ofMain.h"
#include <thread>

class Recorder
{
public:

  float duration = 3.0f;
  int frame_rate = 15;

  void setup();
  void exit();
  void toggle();
  void start();
  void stop();
  void capture();

  bool isRecording() const;
  float getElapsed() const;
  int getFrameCount() const;
  int getFrameTotal() const;

private:

  struct Frame
  {
    std::string path;
    ofPixels pixels;
  };

  ofThreadChannel<Frame> frames_to_save;
  std::thread saver;

  bool recording = false;
  float elapsed = 0.0f;
  float next_capture = 0.0f;
  int frame_count = 0;
  int frame_total = 0;
  std::string folder;

  void saveLoop();
};
