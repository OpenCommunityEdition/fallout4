#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include <math.h>
#include <cmath>

// @f4 0x141c2de00
// NiRotKey::Equal   nirotkey.cpp:153
namespace f4m_141c2de10 {
class NiAnimationKey
{
public:
    float m_fTime;

protected:
    static bool Equal(NiAnimationKey const& key0, NiAnimationKey const& key1);
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    bool operator==(const NiQuaternion& q) const
    {
        return m_fW == q.m_fW &&
               m_fX == q.m_fX &&
               m_fY == q.m_fY &&
               m_fZ == q.m_fZ;
    }
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;

protected:
    // src: PC_PDB_2019 0x141c2de10
    static bool Equal(NiAnimationKey const& key0, NiAnimationKey const& key1);
};

bool NiRotKey::Equal(NiAnimationKey const& key0, NiAnimationKey const& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;

    const NiRotKey& rotKey0 = (const NiRotKey&)key0;
    const NiRotKey& rotKey1 = (const NiRotKey&)key1;

    return rotKey0.m_quat == rotKey1.m_quat;
}
}   // namespace f4m_141c2de10

// @f4 0x141c2de80
// NiRotKey::FillDerivedVals   nirotkey.cpp:165
namespace f4m_141c2de90 {
struct KeyQuaternion {
  float w, x, y, z;

  KeyQuaternion NiQuaternion_op_minus() const;
  KeyQuaternion &operator=(const KeyQuaternion &rhs) {
    w = rhs.w;
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
  float dot(const KeyQuaternion &rhs) const {
    return w * rhs.w + x * rhs.x + y * rhs.y + z * rhs.z;
  }
};

struct RotationKey {
  float time;
  KeyQuaternion rotation;
  RotationKey *at(unsigned i, unsigned char stride) {
    return reinterpret_cast<RotationKey *>(reinterpret_cast<char *>(this) +
                                           i * stride);
  }
};

void NiRotKey_FillDerivedVals(RotationKey *keys, unsigned count, unsigned char stride) {
  for (unsigned i = 0; i < count - 1; ++i) {
    RotationKey *current = keys->at(i, stride);
    RotationKey *next = keys->at(i + 1, stride);
    if (current->rotation.dot(next->rotation) < 0.0f) {
      KeyQuaternion &rotation = next->rotation;
      rotation = rotation.NiQuaternion_op_minus();
    }
  }
  for (unsigned i = 0; i < count; ++i) {
    RotationKey *key = keys->at(i, stride);

    if (key->rotation.w < -1.0f)
      key->rotation.w = -1.0f;
    else if (key->rotation.w > 1.0f)
      key->rotation.w = 1.0f;
  }
}
}   // namespace f4m_141c2de90

// @f4 0x141c2e0b0
// NiRotKey::GenInterp   nirotkey.cpp:40
namespace f4m_141c2e0c0 {
struct Rotation {
    float w, x, y, z;
    Rotation() {}
};

struct RotationKey {
    float time;
    Rotation value;

    const RotationKey& at(unsigned index, unsigned char stride) const {
        return *reinterpret_cast<const RotationKey*>(
            reinterpret_cast<const unsigned char*>(this) + index * stride);
    }
};

typedef void (*Interpolate)(float, const RotationKey*, const RotationKey*, Rotation&);
enum { RotationContent = 2, KeyTypeCount = 6, EulerKey = 4 };
extern Interpolate NiAnimationKey_ms_interps[][KeyTypeCount];

Rotation NiRotKey_GenInterp(float time, const RotationKey* keys, int type, unsigned count,
                       unsigned& lastIndex, unsigned char stride) {
    if ((count == 1 || time == -FLT_MAX) && type != EulerKey)
        return keys->value;

    if (type == EulerKey) {
        Rotation result;
        NiAnimationKey_ms_interps[RotationContent][type](time, keys, 0, result);
        return result;
    }

    unsigned left = lastIndex;
    float leftTime = keys->at(left, stride).time;
    if (time < leftTime) {
        left = 0;
        leftTime = keys->time;
    }
    float rightTime = 0.0f;
    unsigned right;
    for (right = left + 1; right < count; ++right) {
        rightTime = keys->at(right, stride).time;
        if (time <= rightTime)
            break;
        leftTime = rightTime;
        ++left;
    }
    if (right >= count)
        right = count - 1;
    Interpolate interpolate = NiAnimationKey_ms_interps[RotationContent][type];
    float fraction = 1.0f;
    if (rightTime != leftTime)
        fraction = (time - leftTime) / (rightTime - leftTime);
    Rotation result;
    interpolate(fraction, &keys->at(left, stride), &keys->at(right, stride), result);
    lastIndex = left;
    return result;
}
}   // namespace f4m_141c2e0c0

// @f4 0x142af12c0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af12d0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142af12d0

// @f4 0x142af12e0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af12f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142af12f0
