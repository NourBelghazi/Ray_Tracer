#pragma once

#include "ofMain.h"

struct StatusReport
{
  std::string tool_name;
  std::string tool_hint;
  size_t element_count = 0;
  size_t selection_count = 0;
};

class StatusBar
{
public:

  void draw(const StatusReport& report) const;
  ofRectangle getShape() const;

private:

  std::string summarize(const StatusReport& report) const;
};
