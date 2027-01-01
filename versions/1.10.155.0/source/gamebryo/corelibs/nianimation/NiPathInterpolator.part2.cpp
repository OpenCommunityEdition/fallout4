#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include <cmath>

// @f4 0x141c216d0
// NiPathInterpolator::IsEqual   nipathinterpolator.cpp:903
namespace f4m_141c216e0 {
// src: PC_PDB_2019 0x141c216e0
// NiPathInterpolator::IsEqual: after the key-based interpolator comparison, the
// path and percentage data objects, the cached partial-length table, the length
// and curve parameters and the state flags must all agree.



class NiRefObject
{
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;      // 0x08
    unsigned int m_uiUnk0C;         // 0x0c
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;                               // 0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class NiPosData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    unsigned int m_uiUnk10;         // 0x10
};

class NiFloatData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

template <class T>
class NiTFlags
{
public:
    unsigned short m_usFlags;       // 0x00

    bool GetBit(unsigned int uiBit) const
    {
        return ((m_usFlags >> uiBit) & 1) != 0;
    }
};

struct NiQuaternion
{
    float x, y, z, w;
};

class NiKeyBasedInterpolator : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    unsigned int m_uiUnk10;         // 0x10
    unsigned int m_uiUnk14;         // 0x14
};

// NiKeyBasedInterpolator::IsEqual, the base-class comparison this one extends.
extern "C" bool NiKeyBasedInterpolator_IsEqual(NiKeyBasedInterpolator* pkInterpolator, NiObject* pkObject);

class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    enum BankDir
    {
        BANK_NONE = 0,
        BANK_FIXED = 1,
        BANK_FIXED_UP = 2,
        BANK_FIXED_LEFT = 3
    };

    NiTFlags<unsigned short> m_uFlags;      // 0x18
    unsigned short m_usUnk1A;               // 0x1a
    unsigned int m_uiLastPathIdx;           // 0x1c
    unsigned int m_uiLastPctIdx;            // 0x20
    unsigned int m_uiUnk24;                 // 0x24
    NiPointer<NiPosData> m_spPathData;      // 0x28
    NiPointer<NiFloatData> m_spPctData;     // 0x30
    float* m_pfPartialLength;               // 0x38
    float m_fTotalLength;                   // 0x40
    float m_fMaxBankAngle;                  // 0x44
    float m_fSmoothing;                     // 0x48
    short m_sFollowAxis;                    // 0x4c
    unsigned short m_usUnk4E;               // 0x4e
    float m_fMaxCurvature;                  // 0x50
    BankDir m_eBankDir;                     // 0x54
    NiQuaternion m_kRotation;               // 0x58
    NiPoint3 m_kPosition;                   // 0x68
    float m_fLastTime;                      // 0x74
};

bool NiPathInterpolator::IsEqual(NiObject* pkObject)
{
    NiPathInterpolator* pkPath = (NiPathInterpolator*) pkObject;

    if (NiKeyBasedInterpolator_IsEqual(this, pkObject) &&
        (!m_spPathData || pkPath->m_spPathData) &&
        (m_spPathData || !pkPath->m_spPathData) &&
        (!m_spPathData || m_spPathData->IsEqual(pkPath->m_spPathData)) &&
        (!m_spPctData || pkPath->m_spPctData) &&
        (m_spPctData || !pkPath->m_spPctData) &&
        (!m_spPctData || m_spPctData->IsEqual(pkPath->m_spPctData)) &&
        (!m_pfPartialLength || pkPath->m_pfPartialLength) &&
        (m_pfPartialLength || !pkPath->m_pfPartialLength) &&
        (!m_pfPartialLength ||
            memcmp(m_pfPartialLength, pkPath->m_pfPartialLength,
                (m_spPathData ? m_spPathData->m_uiUnk10 : 0) * 4) == 0) &&
        (m_fTotalLength == pkPath->m_fTotalLength) &&
        (m_uFlags.GetBit(0) == pkPath->m_uFlags.GetBit(0)) &&
        (m_uFlags.GetBit(1) == pkPath->m_uFlags.GetBit(1)) &&
        (m_eBankDir == pkPath->m_eBankDir) &&
        (m_uFlags.GetBit(2) == pkPath->m_uFlags.GetBit(2)) &&
        (m_uFlags.GetBit(3) == pkPath->m_uFlags.GetBit(3)) &&
        (m_uFlags.GetBit(4) == pkPath->m_uFlags.GetBit(4)) &&
        (m_uFlags.GetBit(5) == pkPath->m_uFlags.GetBit(5)) &&
        (m_fMaxBankAngle == pkPath->m_fMaxBankAngle) &&
        (m_fSmoothing == pkPath->m_fSmoothing) &&
        (m_sFollowAxis == pkPath->m_sFollowAxis) &&
        (m_uFlags.GetBit(6) == pkPath->m_uFlags.GetBit(6)))
    {
        return true;
    }

    return false;
}
}   // namespace f4m_141c216e0

// @f4 0x141c21b90
// NiPathInterpolator::Update   nipathinterpolator.cpp:276
namespace f4m_141c21ba0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  float entry[3][4];
};
struct NiQuaternion {
  float w, x, y, z;
  NiQuaternion &operator=(const NiQuaternion &q) {
    w = q.w;
    x = q.x;
    y = q.y;
    z = q.z;
    return *this;
  }
  void NiQuaternion_FromRotation(const NiMatrix3 &m);
};
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  void invalidate() {
    translation.x = -FLT_MAX;
    rotation.x = -FLT_MAX;
    scale = -FLT_MAX;
  }
};
extern const NiPoint3 NiInterpolator_INVALID_POINT3;
struct KeyData {
  char object[0x10];
  unsigned count;
  const char *keys;
  int type;
  unsigned char stride;
};
typedef void (*PositionInterpolation)(float, const char *, const char *,
                                      NiPoint3 &);
extern PositionInterpolation DAT_145c0acd0[];
extern float NiFloatKey_GenInterp(float, const char *, int, unsigned, unsigned &,
                           unsigned char);
struct NiPathInterpolator {
  char objectState[0x10];
  float time;
  unsigned state;
  unsigned short flags;
  char pathSettings[6];
  unsigned lastIndex;
  KeyData *path, *percent;
  char curveSettings[0x20];
  NiQuaternion rotation;
  NiPoint3 position;
  float lastUpdate;
  unsigned char follow() const {
    return static_cast<unsigned char>(flags >> 5) & 1;
  }
  void NiPathInterpolator_GetLoc(float, unsigned &, unsigned &, float &);
  void NiPathInterpolator_CalcRefFrame(unsigned, unsigned, float, NiMatrix3 &);
  bool Update(float time, void *target, NiQuatTransform &out);
};
// src: NiPathInterpolator RTTI, transform update virtual.
bool NiPathInterpolator::Update(float sampleTime, void *target,
                                NiQuatTransform &out) {
  if (sampleTime == time) {
    if (position == NiInterpolator_INVALID_POINT3) {
      out.invalidate();
      return false;
    }
    out.translation = position;
    if (follow())
      out.rotation = rotation;
    return true;
  }
  if (!percent)
    return false;
  const char *keys = percent->keys;
  unsigned count = percent->count;
  int type = percent->type;
  unsigned char stride = percent->stride;
  if (!keys || !path || !path->keys)
    return false;
  float value = NiFloatKey_GenInterp(sampleTime, keys, type, count, lastIndex, stride);
  unsigned first, second;
  struct Sample {
    float fraction;
    NiPoint3 point;
  };
  Sample sample;
  NiPathInterpolator_GetLoc(value, first, second, sample.fraction);
  if (follow()) {
    NiMatrix3 frame;
    NiPathInterpolator_CalcRefFrame(first, second, sample.fraction, frame);
    rotation.NiQuaternion_FromRotation(frame);
  }
  keys = 0;
  if (path) {
    type = path->type;
    stride = path->stride;
    keys = path->keys;
  } else {
    type = 0;
    stride = 0;
  }
  DAT_145c0acd0[type](sample.fraction, keys + first * stride,
                      keys + second * stride, sample.point);
  position = sample.point;
  out.translation = position;
  if (follow())
    out.rotation = rotation;
  lastUpdate = sampleTime;
  return true;
}
}   // namespace f4m_141c21ba0

// @f4 0x141c22f00
// NiPathInterpolator::GetPercentLoc   nipathinterpolator.cpp:337
namespace f4m_141c22f10 {
struct PathVector {
  float x, y, z;
};
struct PositionData {
  void *objectState[2];
  unsigned count;
  unsigned char *keys;
  int type;
  unsigned char stride;
};
struct AnimationPath {
  void *interpolatorState[5];
  PositionData *data;
  void *percentData;
  float *lengths;
  float totalLength;
};
extern float NiPathInterpolator_PathLength(AnimationPath *, unsigned, unsigned, float);
typedef void (*PathDerivative)(float, const void *, const void *, PathVector &);
extern PathDerivative DAT_145c0adf0[];
void NiPathInterpolator_GetPercentLoc(AnimationPath *path, float fraction, unsigned &first,
                   unsigned &second, float &position) {
  unsigned count = path->data ? path->data->count : 0;
  if (fraction == 0.0f) {
    first = 0;
    second = 1;
    position = 0.0f;
    return;
  }
  if (fraction < 0.0f)
    fraction = fmodf(fraction, 1.0f) + 1.0f;
  if (fraction == 1.0f) {
    first = count - 2;
    second = count - 1;
    position = 1.0f;
    return;
  }
  if (fraction > 1.0f)
    fraction = fmodf(fraction, 1.0f);
  float distance = fraction * path->totalLength;
  float localDistance = 0.0f, t = 0.0f;
  unsigned start = 0, end = 1;
  for (; start < count - 1; ++start, ++end) {
    if (distance <= path->lengths[end]) {
      localDistance = distance - path->lengths[start];
      t = localDistance / (path->lengths[end] - path->lengths[start]);
      break;
    }
  }
  for (int i = 0; i < 32; ++i) {
    float error = NiPathInterpolator_PathLength(path, start, end, t) - localDistance;
    if (fabsf(error) <= 0.0001f)
      break;
    unsigned char *keys = 0;
    int type;
    unsigned char stride;
    if (path->data) {
      type = path->data->type;
      stride = path->data->stride;
      keys = path->data->keys;
    } else {
      type = 0;
      stride = 0;
    }
    PathVector derivative;
    DAT_145c0adf0[type](t, keys + start * stride, keys + end * stride,
                        derivative);
    t -= error /
         sqrtf(derivative.x * derivative.x + derivative.y * derivative.y +
               derivative.z * derivative.z);
  }
  first = start;
  second = end;
  position = t;
}
}   // namespace f4m_141c22f10

// @f4 0x141c23150
// NiPathInterpolator::GetLoc   nipathinterpolator.cpp:407
namespace f4m_141c23160 {
// src: PC_PDB_2019 0x141c23160 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, GetTime, GetKeyAt and the key types with their literal values)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    float GetTime() const { return m_fTime; }

    // the key uiIndex keys of ucKeySize bytes after this one
    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base)
class NiPosKey : public NiAnimationKey
{
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiPosData
{
public:
    NiPosKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    uint8_t unknown000[0x10];
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (member, GetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (members, GetConstVelocity, GetPathKeys, GetPercentLoc, GetLoc and their parameters)
class NiPathInterpolator
{
public:
    // 0x0010: the flag for a path walked at constant speed
    bool GetConstVelocity() const { return m_uFlags.GetBit(0x0010); }

    NiPosKey* GetPathKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        NiPosKey* keys = 0;
        if (m_spPathData)
        {
            keys = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        }
        else
        {
            uiNumKeys = 0;
            eType = NiAnimationKey::NOINTERP;
            ucSize = 0;
        }
        return keys;
    }

    void GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime);

private:
    void GetPercentLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime);

    uint8_t unknown000[0x18];
    NiTFlags<unsigned short, NiPathInterpolator> m_uFlags;
    unsigned int m_uiLastPathIdx;
    uint8_t unknown020[0x8];
    NiPointer<NiPosData> m_spPathData;
};

// The pair of path keys around fTime and fTime's place between them (0 at the first, 1 at the second). The search
// starts at the last pair found and wraps round once; times before the first key or after the last clamp to the first
// or the last pair. A path at constant speed is looked up by its percentage keys instead.
void NiPathInterpolator::GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime)
{
    if (GetConstVelocity())
    {
        GetPercentLoc(fTime, uiI1, uiI2, fNormTime);
        m_uiLastPathIdx = uiI1;
        return;
    }

    unsigned int keyCount;
    NiAnimationKey::KeyType keyType;
    unsigned char keySize;
    NiPosKey* keys = GetPathKeys(keyCount, keyType, keySize);

    if (fTime <= keys->GetKeyAt(0, keySize)->GetTime())
    {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }

    if (fTime >= keys->GetKeyAt(keyCount - 1, keySize)->GetTime())
    {
        uiI1 = keyCount - 2;
        uiI2 = keyCount - 1;
        fNormTime = 1.0f;
        return;
    }

    bool firstPass = true;
    unsigned int first;
    unsigned int second = 0;
    for (first = m_uiLastPathIdx; first < keyCount - 1;)
    {
        if (fTime == keys->GetKeyAt(first, keySize)->GetTime())
        {
            m_uiLastPathIdx = first;
            second = first + 1;
            break;
        }
        else if (fTime > keys->GetKeyAt(first, keySize)->GetTime() &&
                 fTime < keys->GetKeyAt(first + 1, keySize)->GetTime())
        {
            m_uiLastPathIdx = first;
            second = first + 1;
            break;
        }

        if (first == keyCount - 2 && firstPass)
        {
            first = 0;
            firstPass = false;
            continue;
        }

        first++;
    }

    fNormTime = (fTime - keys->GetKeyAt(first, keySize)->GetTime()) /
                (keys->GetKeyAt(second, keySize)->GetTime() - keys->GetKeyAt(first, keySize)->GetTime());
    uiI1 = first;
    uiI2 = second;
}
}   // namespace f4m_141c23160

// @f4 0x141c232f0
// NiPathInterpolator::PathSpeed   nipathinterpolator.cpp:670
namespace f4m_141c23300 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct SampleStorage
{
    void* owner;
    void* format;
    void* allocator;
    const uint8_t* samples;
    int32_t interpolation;
    uint8_t stride;
};

struct SampleTrack
{
    uint8_t trackState[0x28];
    const SampleStorage* storage;
};

typedef void (*Interpolator)(float weight, const uint8_t* first, const uint8_t* second, Vector3* result);
extern Interpolator DAT_145c0adf0[];

float NiPathInterpolator_PathSpeed(const SampleTrack* track, uint32_t first, uint32_t second, float weight)
{
    const uint8_t* samples = 0;
    uint8_t stride;
    int32_t interpolation;
    if (track->storage)
    {
        interpolation = track->storage->interpolation;
        stride = track->storage->stride;
        samples = track->storage->samples;
    }
    else
    {
        interpolation = 0;
        stride = 0;
    }

    Vector3 result;
    DAT_145c0adf0[interpolation](weight, samples + first * stride, samples + second * stride, &result);
    return sqrtf(result.y * result.y + result.x * result.x + result.z * result.z);
}
}   // namespace f4m_141c23300

// @f4 0x142af0b40
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af0b50 {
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
}   // namespace f4m_142af0b50

// @f4 0x142af0b60
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af0b70 {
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
}   // namespace f4m_142af0b70
