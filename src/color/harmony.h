#pragma once

#include "ofMain.h"

enum class Harmony
{
  Analogous,
  Complementary,
  Square,
  Monochromatic
};

constexpr std::array<Harmony, 4> all_harmonies = {
  Harmony::Analogous,
  Harmony::Complementary,
  Harmony::Square,
  Harmony::Monochromatic };

std::string toString(Harmony harmony);
std::vector<ofColor> generateHarmony(const ofColor& base, Harmony harmony);
