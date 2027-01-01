#include "f4_common.h"


// @f4 0x141c32850
// NiBlendPoint3Interpolator::BlendValues   niblendpoint3interpolator.cpp:68
namespace f4m_141c32860 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p;
    p.x = x * scale;
    p.y = y * scale;
    p.z = z * scale;
    return p;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct NiObjectNET;
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[42];
  bool (*update)(NiInterpolator *, float, NiObjectNET *, NiPoint3 &);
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
extern const NiPoint3 NiInterpolator_INVALID_POINT3;
struct NiBlendPoint3Interpolator {
  NiInterpolator interpolator;
  unsigned char flags, arraySize, activeCount, singleIndex;
  float weightThreshold;
  InterpArrayItem *items;
  NiInterpolator *singleInterpolator;
  unsigned priorityState;
  float singleTime, highSum, nextHighSum, highEase;
  unsigned blendState;
  NiPoint3 value;
  bool valid;
  bool updateTime(unsigned char i, float &t) const {
    const InterpArrayItem &entry = items[i];
    if (!entry.interpolator || 0.0f == entry.normalizedWeight)
      return false;
    if (flags & 1)
      t = items[i].updateTime;
    return t != NiBlendInterpolator_INVALID_TIME;
  }
  bool BlendValues(float time, NiObjectNET *target, NiPoint3 &result);
};
// src: RTTI identifies the point interpolator and its update dispatches here
// for multiple inputs.
bool NiBlendPoint3Interpolator::BlendValues(float time, NiObjectNET *target,
                                            NiPoint3 &result) {
  valid = false;
  value = NiPoint3_ZERO;
  float totalWeight = 1.0f;
  for (unsigned char i = 0; i < arraySize; ++i) {
    NiInterpolator *child = items[i].interpolator;
    if (child && items[i].normalizedWeight > 0.0f) {
      NiPoint3 sample;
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
    value = NiInterpolator_INVALID_POINT3;
    result = value;
    return false;
  }
  value *= 1.0f / totalWeight;
  result = value;
  return true;
}
}   // namespace f4m_141c32860
