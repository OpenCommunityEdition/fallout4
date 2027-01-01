#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141c31af0
// NiBlendColorInterpolator::LoadBinary   niblendcolorinterpolator.cpp:160
namespace f4m_141c31b00 {
// src: modding community (NiPoint3 with its inline equality)
struct BlendPoint3Value {
    float x;
    float y;
    float z;

    bool operator==(const BlendPoint3Value& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

extern BlendPoint3Value NiInterpolator_INVALID_POINT3;  // NiPoint3 INVALID_POINT3 (modding-community name)

// src: RTTI (.?AVNiBlendPoint3Interpolator@@); fields from this function, names from the modding community (Gamebryo)
struct BlendPoint3InterpolatorView {
    uint8_t unk00[0x48];
    BlendPoint3Value point3Value;  // 48
    bool validValue;               // 54
};

class NiStream;
void NiBlendInterpolator_LoadBinary(BlendPoint3InterpolatorView* interpolator, NiStream& stream);  // NiBlendInterpolator::LoadBinary

// src: modding community (NiColorA with its inline equality)
struct BlendColorValue {
    float r;
    float g;
    float b;
    float a;

    bool operator==(const BlendColorValue& other) const
    {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }
};

extern BlendColorValue NiInterpolator_INVALID_COLORA;  // NiColorA INVALID_COLORA (modding-community name)

// src: RTTI (.?AVNiBlendColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
struct BlendColorInterpolatorView {
    uint8_t unk00[0x48];
    BlendColorValue colorValue;  // 48
    bool validValue;             // 58
};

void NiColorA_LoadBinary(BlendColorValue* color, NiStream& stream);  // NiColorA::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBlendColorInterpolator) and RTTI. Loads the
// base part (through the NiBlendInterpolator declaration this unit already has) and the stored color, which counts as
// valid unless it is the invalid color.
void LoadBinary(BlendColorInterpolatorView* interpolator, NiStream& stream)
{
    NiBlendInterpolator_LoadBinary(reinterpret_cast<BlendPoint3InterpolatorView*>(interpolator), stream);
    NiColorA_LoadBinary(&interpolator->colorValue, stream);
    if (!(interpolator->colorValue == NiInterpolator_INVALID_COLORA)) {
        interpolator->validValue = true;
    }
}
}   // namespace f4m_141c31b00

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
