#include "interface.h"

void Interface::setup()
{
  panel.setup("Paramètres");
  saturation.setup("saturation", 1.0f, 0.0f, 2.0f);
  crop_mode.setup("crop mode", false);
  rebuildPanel();
}

void Interface::draw()
{
  panel.draw();
}

bool Interface::isClickOnPanel(int x,int y)
{
  return panel.getShape().inside(x, y);
}

void Interface::setShowSaturation(bool show)
{
  if (show == showSaturation)
    return;

  showSaturation = show;
  rebuildPanel();
}

void Interface::rebuildPanel()
{
  panel.clear();
  if (showSaturation)
    panel.add(&saturation);
  panel.add(&crop_mode);
}
