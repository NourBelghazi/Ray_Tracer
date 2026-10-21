#include "ui/toolbar.h"
#include "ui/style.h"

void ToolBar::setup(const std::vector<Tool*>& tools)
{
  this->tools = tools;
  toggles.resize(tools.size());
  group.setup(style::label("Outils"));

  for (size_t i = 0; i < tools.size(); i++) {
    toggles[i].set(style::label(tools[i]->getName()), false);
    group.add(toggles[i]);
    listeners.push(toggles[i].newListener([this, i](bool& enabled) { onToggleChanged(i, enabled); }));
  }
}

void ToolBar::addTo(ofxGuiGroup& parent)
{
  parent.add(&group);
}

void ToolBar::addTogglesTo(ofxGuiGroup& parent)
{
  // les outils directement dans le panneau, sans sous-groupe
  for (ofParameter<bool>& toggle : toggles)
    parent.add(toggle);
}

void ToolBar::select(Tool* tool)
{
  auto found = std::find(tools.begin(), tools.end(), tool);
  if (found != tools.end())
    toggles[found - tools.begin()] = true;
}

void ToolBar::onToggleChanged(size_t index, bool enabled)
{
  if (synchronizing)
    return;

  synchronizing = true;
  for (size_t i = 0; i < toggles.size(); i++)
    toggles[i] = (i == index);
  synchronizing = false;

  if (enabled) {
    Tool* selected = tools[index];
    ofNotifyEvent(tool_selected, selected);
  }
}
