#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include "tools/tool.h"

class ToolBar
{
public:

  ofEvent<Tool*> tool_selected;

  void setup(const std::vector<Tool*>& tools);
  void addTo(ofxGuiGroup& parent);
  void addTogglesTo(ofxGuiGroup& parent);
  void select(Tool* tool);

private:

  std::vector<Tool*> tools;
  std::vector<ofParameter<bool>> toggles;
  ofxGuiGroup group;
  ofEventListeners listeners;
  bool synchronizing = false;

  void onToggleChanged(size_t index, bool enabled);
};
