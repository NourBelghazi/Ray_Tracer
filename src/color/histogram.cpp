#include "color/histogram.h"

void Histogram::compute(const ofPixels& pixels, const ofColor& tint)
{
  clear();
  if (!pixels.isAllocated())
    return;

  const unsigned char* data = pixels.getData();
  const size_t channels = pixels.getNumChannels();
  const size_t max_side = 16384;
  if (pixels.getWidth() == 0 || pixels.getHeight() == 0 || pixels.getWidth() > max_side || pixels.getHeight() > max_side)
    return;
  const size_t total = pixels.getWidth() * pixels.getHeight();

  for (size_t i = 0; i < total; i++) {
    const unsigned char* p = data + i * channels;

    // pixel completement transparent : il n'est pas visible, on l'ignore
    if (channels == 4 && p[3] == 0)
      continue;

    // teinte appliquee comme a l'affichage : R' = R x teinte.r / 255
    const int r = p[0] * tint.r / 255;
    const int g = ((channels >= 3) ? p[1] : p[0]) * tint.g / 255;
    const int b = ((channels >= 3) ? p[2] : p[0]) * tint.b / 255;

    // luminosite percue : L = 0.299 R + 0.587 G + 0.114 B
    const int l = static_cast<int>(std::round(0.299f * r + 0.587f * g + 0.114f * b));

    counts[0][l]++;
    counts[1][r]++;
    counts[2][g]++;
    counts[3][b]++;
    pixel_count++;
  }

  for (int c = 0; c < channel_count; c++)
    max_counts[c] = *std::max_element(counts[c].begin(), counts[c].end());
}

void Histogram::clear()
{
  for (auto& channel : counts)
    channel.fill(0);
  max_counts.fill(0);
  pixel_count = 0;
}

int Histogram::getCount(HistogramChannel channel, int value) const
{
  return countsOf(channel)[static_cast<int>(ofClamp(value, 0, value_count - 1))];
}

int Histogram::getMaxCount(HistogramChannel channel) const
{
  return max_counts[static_cast<int>(channel)];
}

int Histogram::getPixelCount() const
{
  return pixel_count;
}

int Histogram::getMinValue(HistogramChannel channel) const
{
  const auto& values = countsOf(channel);
  for (int i = 0; i < value_count; i++)
    if (values[i] > 0)
      return i;
  return 0;
}

int Histogram::getMaxValue(HistogramChannel channel) const
{
  const auto& values = countsOf(channel);
  for (int i = value_count - 1; i >= 0; i--)
    if (values[i] > 0)
      return i;
  return 0;
}

float Histogram::getMean(HistogramChannel channel) const
{
  if (pixel_count == 0)
    return 0.0f;

  // moyenne = somme (i x compte[i]) / n
  const auto& values = countsOf(channel);
  double sum = 0.0;
  for (int i = 0; i < value_count; i++)
    sum += static_cast<double>(i) * values[i];
  return static_cast<float>(sum / pixel_count);
}

int Histogram::getMedian(HistogramChannel channel) const
{
  // mediane = plus petite valeur i telle que compte[0] + ... + compte[i] >= n / 2
  const auto& values = countsOf(channel);
  int cumulative = 0;
  for (int i = 0; i < value_count; i++) {
    cumulative += values[i];
    if (cumulative * 2 >= pixel_count)
      return i;
  }
  return 0;
}

const std::array<int, Histogram::value_count>& Histogram::countsOf(HistogramChannel channel) const
{
  return counts[static_cast<int>(channel)];
}
