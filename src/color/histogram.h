// Histogramme d'une image (critere 1.5).
// Compte, pour chaque valeur de 0 a 255, combien de pixels ont cette valeur,
// pour 4 canaux : luminosite, rouge, vert et bleu.

#pragma once

#include "ofMain.h"
#include <array>

enum class HistogramChannel
{
  Luminance = 0,
  Red = 1,
  Green = 2,
  Blue = 3
};

class Histogram
{
public:

  static constexpr int value_count = 256;
  static constexpr int channel_count = 4;

  void compute(const ofPixels& pixels, const ofColor& tint = ofColor::white);
  void clear();

  int getCount(HistogramChannel channel, int value) const;
  int getMaxCount(HistogramChannel channel) const;
  int getPixelCount() const;
  int getMinValue(HistogramChannel channel) const;
  int getMaxValue(HistogramChannel channel) const;
  float getMean(HistogramChannel channel) const;
  int getMedian(HistogramChannel channel) const;

private:

  std::array<std::array<int, value_count>, channel_count> counts{};
  std::array<int, channel_count> max_counts{};
  int pixel_count = 0;

  const std::array<int, value_count>& countsOf(HistogramChannel channel) const;
};
