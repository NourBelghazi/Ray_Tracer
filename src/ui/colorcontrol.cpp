#include "ui/colorcontrol.h"

void ColorControl::setup(const std::string& subject, const ofColor& initial)
{
  color.set("couleur " + subject, initial, ofColor(0), ofColor(255));
  hue.set("teinte " + subject, initial.getHue(), 0.0f, 255.0f);
  saturation.set("saturation " + subject, initial.getSaturation(), 0.0f, 255.0f);
  brightness.set("luminosite " + subject, initial.getBrightness(), 0.0f, 255.0f);

  color_slider.setup(color);
  hue_slider.setup(hue);
  saturation_slider.setup(saturation);
  brightness_slider.setup(brightness);

  listeners.push(color.newListener([this](ofColor&) { syncHsbFromColor(); }));
  listeners.push(hue.newListener([this](float&) { syncColorFromHsb(); }));
  listeners.push(saturation.newListener([this](float&) { syncColorFromHsb(); }));
  listeners.push(brightness.newListener([this](float&) { syncColorFromHsb(); }));
}

void ColorControl::addTo(ofxGuiGroup& group, ColorMode mode)
{
  if (mode == ColorMode::Hsb) {
    group.add(&hue_slider);
    group.add(&saturation_slider);
    group.add(&brightness_slider);
  } else {
    group.add(&color_slider);
  }
}

void ColorControl::set(const ofColor& new_color)
{
  color = new_color;
}

ofColor ColorControl::get() const
{
  return color.get();
}

ofParameter<ofColor>& ColorControl::getParameter()
{
  return color;
}

void ColorControl::syncHsbFromColor()
{
  if (synchronizing)
    return;

  synchronizing = true;
  hue = color->getHue();
  saturation = color->getSaturation();
  brightness = color->getBrightness();
  synchronizing = false;
}

void ColorControl::syncColorFromHsb()
{
  if (synchronizing)
    return;

  synchronizing = true;
  ofColor converted;
  converted.setHsb(hue, saturation, brightness);
  color = converted;
  synchronizing = false;
}
