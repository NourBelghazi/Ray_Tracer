#include "scene/2d/image.h"

bool Image::load(const std::string& path)
{
  if (!original.load(path))
    return false;

  refresh();
  return true;
}

void Image::grabScreen(int x, int y, int width, int height)
{
  original.grabScreen(x, y, width, height);
  refresh();
}

bool Image::save(const std::string& path) const
{
  return image.save(path);
}

void Image::resize(int width, int height)
{
  original.resize(width, height);
  refresh();
}

void Image::setSaturation(float value)
{
  if (value == saturation)
    return;

  saturation = value;
  applySaturation();
}

void Image::customDraw(const ofBaseRenderer* renderer) const
{
  image.draw(0, 0, image.getWidth(), image.getHeight());
}

float Image::getWidth() const
{
  return image.getWidth() * getScale().x;
}

float Image::getHeight() const
{
  return image.getHeight() * getScale().y;
}

bool Image::isAllocated() const
{
  return image.isAllocated();
}

void Image::refresh()
{
  image = original;
  if (saturation != 1.0f)
    applySaturation();
}

void Image::applySaturation()
{
  if (!original.isAllocated())
    return;

  const ofPixels& original_pixels = original.getPixels();
  ofPixels& pixels = image.getPixels();
  int width = original.getWidth();
  int height = original.getHeight();

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      ofColor c = original_pixels.getColor(x, y);
      c.setSaturation(c.getSaturation() * saturation);
      pixels.setColor(x, y, c);
    }
  }
  image.update();
}

void Image::drawSelection() const {
	ofPushMatrix();
	ofMultMatrix(getGlobalTransformMatrix());
	ofPushStyle();
	ofNoFill();
	ofSetColor(0, 170, 255);
	ofDrawRectangle(0, 0, image.getWidth(), image.getHeight());
	ofPopStyle();
	ofPopMatrix();
}
