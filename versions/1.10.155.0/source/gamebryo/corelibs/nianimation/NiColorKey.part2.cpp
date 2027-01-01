#include "f4_common.h"
#include <float.h>

// @f4 0x141c2d850
// NiColorKey::GenInterp   nicolorkey.cpp:42
namespace f4m_141c2d860 {
struct KeyColor {
  float r, g, b, a;
  KeyColor() : r(0), g(0), b(0), a(0) {}
  KeyColor &operator=(const KeyColor &color) {
    r = color.r;
    g = color.g;
    b = color.b;
    a = color.a;
    return *this;
  }
};
struct ColorKey {
  float time;
  KeyColor value;
  const ColorKey *at(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const ColorKey *>(
        reinterpret_cast<const unsigned char *>(this) + index * stride);
  }
};
typedef void (*ColorInterpolation)(float, const ColorKey *, const ColorKey *,
                                   KeyColor &);
extern ColorInterpolation DAT_145c0ad30[];

KeyColor NiColorKey_GenInterp(float time, const ColorKey *keys, int type,
                       unsigned count, unsigned &lastIndex,
                       unsigned char stride) {
  if (count == 1 || time == -FLT_MAX)
    return keys->value;
  unsigned first = lastIndex;
  float firstTime = keys->at(first, stride)->time;
  if (time < firstTime) {
    first = 0;
    firstTime = keys->time;
  }
  float nextTime = 0.0f;
  unsigned next = first + 1;
  for (; next < count; ++next) {
    nextTime = keys->at(next, stride)->time;
    if (time <= nextTime)
      break;
    firstTime = nextTime;
    ++first;
  }
  if (next >= count)
    next = count - 1;
  ColorInterpolation interpolate = DAT_145c0ad30[type];
  float fraction = 1.0f;
  if (nextTime != firstTime)
    fraction = (time - firstTime) / (nextTime - firstTime);

  KeyColor result;
  interpolate(fraction, keys->at(first, stride), keys->at(next, stride),
              result);
  lastIndex = first;
  return result;
}
}   // namespace f4m_141c2d860
