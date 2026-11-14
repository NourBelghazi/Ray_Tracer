#include "color/convolution.h"

ofPixels applyConvolution(const ofPixels & source, int filter)
{
  if (filter == 0 || !source.isAllocated())
    return source;

  const float blur[9] = {
    1.0f / 9.0f, 1.0f / 9.0f, 1.0f / 9.0f,
    1.0f / 9.0f, 1.0f / 9.0f, 1.0f / 9.0f,
    1.0f / 9.0f, 1.0f / 9.0f, 1.0f / 9.0f };
  const float sharpen[9] = {
     0.0f, -1.0f,  0.0f,
    -1.0f,  5.0f, -1.0f,
     0.0f, -1.0f,  0.0f };
  const float emboss[9] = {
    -2.0f, -1.0f, 0.0f,
    -1.0f,  1.0f, 1.0f,
     0.0f,  1.0f, 2.0f };

  const float * kernel = blur;
  if (filter == 2)
    kernel = sharpen;
  else if (filter == 3)
    kernel = emboss;

  ofPixels result = source;
  const int width = source.getWidth();
  const int height = source.getHeight();

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      float r = 0.0f;
      float g = 0.0f;
      float b = 0.0f;
      for (int ky = -1; ky <= 1; ky++) {
        for (int kx = -1; kx <= 1; kx++) {
          const int sx = std::min(std::max(x + kx, 0), width - 1);
          const int sy = std::min(std::max(y + ky, 0), height - 1);
          const ofColor c = source.getColor(sx, sy);
          const float k = kernel[(ky + 1) * 3 + (kx + 1)];
          r += c.r * k;
          g += c.g * k;
          b += c.b * k;
        }
      }
      ofColor out = source.getColor(x, y);
      out.r = static_cast<unsigned char>(ofClamp(r, 0.0f, 255.0f));
      out.g = static_cast<unsigned char>(ofClamp(g, 0.0f, 255.0f));
      out.b = static_cast<unsigned char>(ofClamp(b, 0.0f, 255.0f));
      result.setColor(x, y, out);
    }
  }
  return result;
}

std::string getConvolutionName(int filter)
{
  if (filter == 1)
    return "Flou";
  if (filter == 2)
    return "Netteté";
  if (filter == 3)
    return "Relief";
  return "Aucune";
}
