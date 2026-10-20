#include "render/recorder.h"

void Recorder::setup()
{
  saver = std::thread(&Recorder::saveLoop, this);
}

void Recorder::exit()
{
  stop();
  frames_to_save.close();
  if (saver.joinable())
    saver.join();
}

void Recorder::toggle()
{
  if (recording)
    stop();
  else
    start();
}

void Recorder::start()
{
  folder = ofToDataPath("sequence" + ofGetTimestampString("-%y%m%d-%H%M%S"), true);
  ofDirectory::createDirectory(folder, false, true);

  // nombre d'images = duree x images par seconde
  frame_total = std::max(1, static_cast<int>(std::round(duration * frame_rate)));
  frame_count = 0;
  elapsed = 0.0f;
  next_capture = 0.0f;
  recording = true;

  ofLog() << "<sequence: debut, " << frame_total << " images dans " << folder << ">";
}

void Recorder::stop()
{
  if (!recording)
    return;

  recording = false;
  ofLog() << "<sequence: fin, " << frame_count << " images exportees>";
}

void Recorder::capture()
{
  if (!recording)
    return;

  if (elapsed >= next_capture) {
    ofImage screen;
    screen.setUseTexture(false);
    screen.grabScreen(0, 0, ofGetWidth(), ofGetHeight());

    Frame frame;
    frame.path = folder + "/image_" + ofToString(frame_count + 1, 4, '0') + ".png";
    frame.pixels = screen.getPixels();
    frames_to_save.send(std::move(frame));

    frame_count++;
    next_capture += 1.0f / frame_rate;
  }

  elapsed += ofGetLastFrameTime();

  if (frame_count >= frame_total)
    stop();
}

bool Recorder::isRecording() const
{
  return recording;
}

float Recorder::getElapsed() const
{
  return elapsed;
}

int Recorder::getFrameCount() const
{
  return frame_count;
}

int Recorder::getFrameTotal() const
{
  return frame_total;
}

void Recorder::saveLoop()
{
  Frame frame;
  while (frames_to_save.receive(frame))
    ofSaveImage(frame.pixels, frame.path);
}
