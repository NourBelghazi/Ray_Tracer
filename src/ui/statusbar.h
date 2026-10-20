#pragma once

#include "ofMain.h"

struct StatusReport
{
  std::string tool_name;
  std::string tool_hint;
  size_t element_count = 0;
  size_t selection_count = 0;
  std::string camera_info;
  bool recording = false;
  float record_elapsed = 0.0f;
  float record_duration = 0.0f;
  int record_frames = 0;
};

class StatusBar
{
public:

  void draw(const StatusReport& report) const;
  ofRectangle getShape() const;

private:

  std::string summarize(const StatusReport& report) const;
  void drawRecording(const StatusReport& report) const;
};
