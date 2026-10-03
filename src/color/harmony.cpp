#include "color/harmony.h"

namespace
{
  ofColor rotateHue(const ofColor& color, float degrees)
  {
    ofColor rotated = color;
    rotated.setHueAngle(ofWrapDegrees(color.getHueAngle() + degrees, 0.0f, 360.0f));
    return rotated;
  }

  ofColor darken(const ofColor& color)
  {
    ofColor darker = color;
    darker.setBrightness(color.getBrightness() * 0.6f);
    return darker;
  }

  std::vector<ofColor> rotateHues(const ofColor& base, std::initializer_list<float> degrees)
  {
    std::vector<ofColor> colors;
    for (float angle : degrees)
      colors.push_back(rotateHue(base, angle));
    return colors;
  }

  std::vector<ofColor> brightnessLevels(const ofColor& base, std::initializer_list<float> levels)
  {
    std::vector<ofColor> colors;
    for (float level : levels) {
      ofColor shade = base;
      shade.setBrightness(255.0f * level);
      colors.push_back(shade);
    }
    return colors;
  }
}

std::string toString(Harmony harmony)
{
  switch (harmony) {
    case Harmony::Analogous:     return "analogue";
    case Harmony::Complementary: return "complementaire";
    case Harmony::Square:        return "carree";
    case Harmony::Monochromatic: return "monochrome";
  }
  return "";
}

std::vector<ofColor> generateHarmony(const ofColor& base, Harmony harmony)
{
  switch (harmony) {
    case Harmony::Analogous:
      return rotateHues(base, { -40.0f, -20.0f, 0.0f, 20.0f, 40.0f });

    case Harmony::Complementary: {
      ofColor complement = rotateHue(base, 180.0f);
      return { base, darken(base), complement, darken(complement) };
    }

    case Harmony::Square:
      return rotateHues(base, { 0.0f, 90.0f, 180.0f, 270.0f });

    case Harmony::Monochromatic:
      return brightnessLevels(base, { 0.2f, 0.4f, 0.6f, 0.8f, 1.0f });
  }
  return { base };
}
