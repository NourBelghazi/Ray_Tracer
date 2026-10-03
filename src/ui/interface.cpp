#include "ui/interface.h"

void Interface::setup(const std::vector<Tool*>& tools)
{
  panel.setup("Parametres");
  toolbar.setup(tools);

  import_button.setup("Importer une image");
  saturation.setup("saturation", 1.0f, 0.0f, 2.0f);
  stroke_width.setup("epaisseur contour", 2.0f, 0.5f, 20.0f);
  hsb_mode.setup("mode HSB", false);

  stroke_color.setup("contour", ofColor::black);
  fill_color.setup("remplissage", ofColor::white);
  background_color.setup("fond", ofColor(31));

  hsb_mode.addListener(this, &Interface::onHsbModeChanged);
}

void Interface::draw(const StatusReport& report)
{
  if (panel_needs_rebuild)
    rebuildPanel();

  panel.draw();
  status_bar.draw(report);
}

bool Interface::contains(int x, int y) const
{
  return panel.getShape().inside(x, y) || status_bar.getShape().inside(x, y);
}

void Interface::setShowSaturation(bool show)
{
  if (show == show_saturation)
    return;

  show_saturation = show;
  panel_needs_rebuild = true;
}

void Interface::rebuildPanel()
{
  panel.clear();
  toolbar.addTo(panel);
  if (show_saturation)
    panel.add(&saturation);
  panel.add(&import_button);
  panel.add(&stroke_width);
  panel.add(&hsb_mode);

  const ColorMode mode = hsb_mode ? ColorMode::Hsb : ColorMode::Rgb;
  stroke_color.addTo(panel, mode);
  fill_color.addTo(panel, mode);
  background_color.addTo(panel, mode);

  panel_needs_rebuild = false;
}

void Interface::onHsbModeChanged(bool& enabled)
{
  panel_needs_rebuild = true;
}
