#include "scene/2d/image.h"
#include "color/convolution.h"

bool Image::load(const std::string& path)
{
  if (!original.load(path))
    return false;

  refresh();
  return true;
}

void Image::grabScreen(int x, int y, int width, int height)
{
  glPixelStorei(GL_PACK_ALIGNMENT, 4);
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

void Image::setConvolution(int value)
{
  if (value == convolution)
    return;

  convolution = value;
  refresh();
}

std::string Image::getTypeName() const
{
  return "Image";
}

void Image::customDraw(const ofBaseRenderer* renderer) const
{
  ofPushStyle();
  ofSetColor(fill_color);
  image.draw(0, 0, image.getWidth(), image.getHeight());
  ofPopStyle();
}

float Image::getWidth() const
{
  return image.getWidth() * getGlobalScale().x;
}

float Image::getHeight() const
{
  return image.getHeight() * getGlobalScale().y;
}

bool Image::isAllocated() const
{
  return image.isAllocated();
}

void Image::refresh()
{
  image = original;
  if (saturation != 1.0f || convolution != 0)
    applySaturation();
}

void Image::applySaturation()
{
  if (!original.isAllocated())
    return;

  const ofPixels source = applyConvolution(original.getPixels(), convolution);
  ofPixels& pixels = image.getPixels();
  int width = original.getWidth();
  int height = original.getHeight();

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      ofColor c = source.getColor(x, y);
      if (saturation != 1.0f)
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

std::unique_ptr<SceneObject> Image::clone() const {
	auto copy = std::make_unique<Image>(*this);
	copy->selected = false;
	copy->name = name + " copie";

	copy->move(20, 20, 0);
	return copy;
}

void Image::drawForPicking() const {
	ofPushMatrix();
	ofMultMatrix(getGlobalTransformMatrix());
	ofDrawRectangle(0, 0, image.getWidth(), image.getHeight());
	ofPopMatrix();
}

const ofPixels & Image::getPixels() const {
	return image.getPixels();
}
