#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141c31f20
// NiBlendColorInterpolator::BlendValues   niblendcolorinterpolator.cpp:68
namespace f4m_141c31f30 {
struct NiColorA {
  float r, g, b, a;
  NiColorA(float red = 0.0f, float green = 0.0f, float blue = 0.0f,
           float alpha = 0.0f)
      : r(red), g(green), b(blue), a(alpha) {}
  NiColorA &operator*=(float s) {
    r *= s;
    g *= s;
    b *= s;
    a *= s;
    return *this;
  }
  NiColorA operator*(float s) const {
    NiColorA result(*this);
    result *= s;
    return result;
  }
  NiColorA &operator+=(const NiColorA &p) {
    r += p.r;
    g += p.g;
    b += p.b;
    a += p.a;
    return *this;
  }
};
struct NiObjectNET;
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[41];
  bool (*update)(NiInterpolator *, float, NiObjectNET *, NiColorA &);
};
struct NiInterpolator {
  InterpolatorMethods *methods;
  unsigned refCount;
  unsigned refObjectState;

  float lastTime;
};
struct InterpArrayItem {
  NiInterpolator *interpolator;
  float weight, normalizedWeight;
  int priority;
  float easeSpinner, updateTime;
};
extern const float NiBlendInterpolator_INVALID_TIME;
extern const NiColorA NiInterpolator_INVALID_COLORA;
struct NiBlendColorInterpolator {
  NiInterpolator interpolator;
  unsigned char flags, arraySize, activeCount, singleIndex;
  float weightThreshold;
  InterpArrayItem *items;
  NiInterpolator *singleInterpolator;
  unsigned priorityState;
  float singleTime, highSum, nextHighSum, highEase;
  unsigned blendState;
  NiColorA value;
  bool valid;
  bool updateTime(unsigned char i, float &t) const {
    const InterpArrayItem &entry = items[i];
    if (!entry.interpolator || 0.0f == entry.normalizedWeight)
      return false;
    if (flags & 1)
      t = items[i].updateTime;
    return t != NiBlendInterpolator_INVALID_TIME;
  }
  bool BlendValues(float time, NiObjectNET *target, NiColorA &result);
};
// src: RTTI identifies the color interpolator and its update dispatches here
// for multiple inputs.
bool NiBlendColorInterpolator::BlendValues(float time, NiObjectNET *target,
                                           NiColorA &result) {
  value = NiColorA();
  valid = false;
  float totalWeight = 1.0f;
  for (unsigned char i = 0; i < arraySize; ++i) {
    NiInterpolator *child = items[i].interpolator;
    if (child && items[i].normalizedWeight > 0.0f) {
      NiColorA sample;
      float sampleTime = time;
      if (!updateTime(i, sampleTime)) {
        totalWeight -= items[i].normalizedWeight;
        continue;
      }
      if (child->methods->update(child, sampleTime, target, sample)) {
        value += sample * items[i].normalizedWeight;
        valid = true;
      } else {
        totalWeight -= items[i].normalizedWeight;
      }
    }
  }
  if (!valid) {
    value = NiInterpolator_INVALID_COLORA;
    result = value;
    return false;
  }
  value *= 1.0f / totalWeight;
  result = value;
  return true;
}
}   // namespace f4m_141c31f30
