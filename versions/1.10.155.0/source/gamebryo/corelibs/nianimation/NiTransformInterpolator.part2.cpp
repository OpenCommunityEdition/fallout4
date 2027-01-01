#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <float.h>
#include <cmath>
#include <math.h>

// @f4 0x141c1fdd0
// NiTransformInterpolator::LoadBinary   nitransforminterpolator.cpp:545
namespace f4m_141c1fde0 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class TransformKeyData {
public:
    virtual void UnusedSlot0();
    virtual void DeleteThis();
    volatile long references;
};

struct TransformStream;

struct TransformPose {
    float positionMarker;
    char reserved04[0xC];
    float rotationMarker;
    char reserved14[8];
    float scaleMarker;
};

struct NiTransformInterpolator {
    char reserved[0x18];
    TransformPose pose;
    TransformKeyData* keyData;
    char reserved40[6];
    bool poseOnly;
};

extern float DAT_142c4b1f4;

void NiKeyBasedInterpolator_LoadBinary(NiTransformInterpolator* transform, TransformStream* stream);
void NiQuatTransform_LoadBinary(TransformPose* pose, TransformStream* stream);
TransformKeyData* NiStream_ResolveLinkID(TransformStream* stream);

void NiTransformInterpolator_LoadBinary(NiTransformInterpolator* transform, TransformStream* stream) {
    NiKeyBasedInterpolator_LoadBinary(transform, stream);
    NiQuatTransform_LoadBinary(&transform->pose, stream);
    TransformKeyData* next = NiStream_ResolveLinkID(stream);
    TransformKeyData* previous = transform->keyData;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->references);
        }
        transform->keyData = next;
        if (previous && AtomicDecrement(&previous->references) == 0) {
            previous->DeleteThis();
        }
    }

    
    if (!transform->keyData && (transform->pose.scaleMarker != DAT_142c4b1f4 ||
        transform->pose.rotationMarker != DAT_142c4b1f4 || transform->pose.positionMarker != DAT_142c4b1f4)) {
        transform->poseOnly = true;
    } else {
        transform->poseOnly = false;
    }
}
}   // namespace f4m_141c1fde0

// @f4 0x141c20200
// NiTransformInterpolator::Update   nitransforminterpolator.cpp:269
namespace f4m_141c20210 {
struct Position {
    float x, y, z;
    Position& operator=(const Position& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};
struct Rotation {
    float w, x, y, z;
    Rotation& operator=(const Rotation& rhs) {
        w = rhs.w;
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct Transform {
    Position translation;
    Rotation rotation;
    float scale;
    bool invalid() const {
        return scale == -FLT_MAX && rotation.x == -FLT_MAX && translation.x == -FLT_MAX;
    }
};

struct TransformData {
    void* vtable;
    unsigned references;

    unsigned flags;
    unsigned short rotationCount, translationCount, scaleCount;
    unsigned rotationKind, translationKind, scaleKind;
    unsigned char rotationStride, translationStride, scaleStride;
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

struct Interpolator {
    void* vtable;
    unsigned references;
    unsigned flags;
    float lastTime;
    unsigned state;
    Transform value;
    TransformData* data;
    unsigned short translationIndex, rotationIndex, scaleIndex;
    bool posed;
};

Position NiPosKey_GenInterp(float time, const void* keys, unsigned kind, unsigned count, unsigned& index, unsigned char stride);
Rotation NiRotKey_GenInterp(float time, const void* keys, unsigned kind, unsigned count, unsigned& index, unsigned char stride);
float NiFloatKey_GenInterp(float time, const void* keys, unsigned kind, unsigned count, unsigned& index, unsigned char stride);

bool NiTransformInterpolator_Update(Interpolator* self, float time, void*, Transform& result) {
    if (self->posed) {
        self->lastTime = time;
        result = self->value;
        return true;
    }
    if (time == self->lastTime) {
        result = self->value;
        if (!self->value.invalid())
            return true;
        return false;
    }
    if (self->data) {
        unsigned count = self->data->translationCount;
        unsigned kind = self->data->translationKind;
        unsigned char stride = self->data->translationStride;
        const void* keys = self->data->translationKeys;
        if (count) {
            unsigned index = self->translationIndex;
            self->value.translation = NiPosKey_GenInterp(time, keys, kind, count, index, stride);
            self->translationIndex = static_cast<unsigned short>(index);
        }
    }
    if (self->data) {
        unsigned count = self->data->rotationCount;
        unsigned kind = self->data->rotationKind;
        unsigned char stride = self->data->rotationStride;
        const void* keys = self->data->rotationKeys;
        if (count) {
            unsigned index = self->rotationIndex;
            self->value.rotation = NiRotKey_GenInterp(time, keys, kind, count, index, stride);
            self->rotationIndex = static_cast<unsigned short>(index);
        }
    }
    if (self->data) {
        unsigned count = self->data->scaleCount;
        unsigned kind = self->data->scaleKind;
        unsigned char stride = self->data->scaleStride;
        const void* keys = self->data->scaleKeys;
        if (count) {
            unsigned short& last = self->scaleIndex;
            unsigned index = last;
            float scale = NiFloatKey_GenInterp(time, keys, kind, count, index, stride);
            self->value.scale = scale;
            last = static_cast<unsigned short>(index);
        }
    }
    result = self->value;
    if (self->value.invalid())
        return false;
    self->lastTime = time;
    return true;
}
}   // namespace f4m_141c20210

// @f4 0x141c205f0
// NiTransformInterpolator::GetChannelPosed   nitransforminterpolator.cpp:344
namespace f4m_141c20600 {
extern "C" { extern float DAT_142c4b1f4; }

struct InterpBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual int IsPosed(unsigned short usChannel) const = 0;
    virtual void w0() = 0;
    virtual void w1() = 0;
    virtual void w2() = 0;
    virtual void w3() = 0;
    virtual void w4() = 0;
};

class NiTransformInterpolator : public InterpBase {
public:
    virtual bool GetChannelPosed(unsigned short usChannel) const;
private:
    char pad0[0x18 - 8];
    struct Transform {
        float tx, ty, tz, pad;
        float rx, ry, rz;
        float scale;
    } m_kTransformValue;
    void* m_spData;
    char pad1[0x48 - 0x40];
};

// src: PC_PDB_2019 0x141c20600
bool NiTransformInterpolator::GetChannelPosed(unsigned short usChannel) const
{
    switch (usChannel)
    {
    case 0:
        if (m_spData && IsPosed(usChannel)) return false;
        return DAT_142c4b1f4 != m_kTransformValue.tx;
    case 1:
        if (m_spData && IsPosed(usChannel)) return false;
        return DAT_142c4b1f4 != m_kTransformValue.rx;
    case 2:
        if (m_spData && IsPosed(usChannel)) return false;
        return DAT_142c4b1f4 != m_kTransformValue.scale;
    default:
        return false;
    }
}
}   // namespace f4m_141c20600

// @f4 0x141c206a0
// NiTransformInterpolator::Collapse   nitransforminterpolator.cpp:368
namespace f4m_141c206b0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  bool operator!=(const NiPoint3 &p) const {
    return x != p.x || y != p.y || z != p.z;
  }
};
struct NiQuaternion {
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion(const NiQuaternion &p)
      : m_fW(p.m_fW), m_fX(p.m_fX), m_fY(p.m_fY), m_fZ(p.m_fZ) {}
  bool operator!=(const NiQuaternion &p) const {
    return m_fW != p.m_fW || m_fX != p.m_fX || m_fY != p.m_fY || m_fZ != p.m_fZ;
  }
};

extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiQuatTransform {
  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
  NiQuatTransform()
      : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE),
        m_fScale(NiQuatTransform_INVALID_SCALE) {}
};
struct NiAnimationKey {
  float m_fTime;
  enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY };
};
class NiPosKey : public NiAnimationKey {
public:
  NiPoint3 m_Pos;
  const NiPosKey *GetKeyAt(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const NiPosKey *>(
        reinterpret_cast<const char *>(this) + index * stride);
  }
};
class NiRotKey : public NiAnimationKey {
public:
  NiQuaternion m_quat;
  const NiRotKey *GetKeyAt(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const NiRotKey *>(
        reinterpret_cast<const char *>(this) + index * stride);
  }
};
class NiFloatKey : public NiAnimationKey {
public:
  float m_fValue;
  const NiFloatKey *GetKeyAt(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const NiFloatKey *>(
        reinterpret_cast<const char *>(this) + index * stride);
  }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
class NiTransformData : public NiRefObject {
public:
  unsigned short m_usNumRotKeys, m_usNumPosKeys, m_usNumScaleKeys;
  NiAnimationKey::KeyType m_eRotType, m_ePosType, m_eScaleType;
  unsigned char m_ucRotSize, m_ucPosSize, m_ucScaleSize;
  NiRotKey *m_pkRotKeys;
  NiPosKey *m_pkPosKeys;
  NiFloatKey *m_pkScaleKeys;
};
template <class T> struct NiPointer {
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  NiPointer &operator=(T *p) {
    if (m_pObject != p) {
      T *old = m_pObject;
      m_pObject = p;
      if (p)
        _InterlockedIncrement(&p->m_uiRefCount);
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiKeyBasedInterpolator {
public:
  virtual void Collapse();

private:
  char interpolatorState[0x10];
};
class NiTransformInterpolator : public NiKeyBasedInterpolator {
public:
  NiQuatTransform m_kTransformValue;
  NiPointer<NiTransformData> m_spData;
  unsigned short m_usLastTransIdx, m_usLastRotIdx, m_usLastScaleIdx;
  bool bPose;
  void Collapse();
};
extern void NiTransformData_ReplacePosAnim(NiTransformData *self, class NiPosKey *pkKeys,
                          unsigned int uiNumKeys, int eType);
extern void NiTransformData_ReplaceRotAnim(NiTransformData *self, class NiRotKey *pkKeys,
                          unsigned int uiNumKeys, int eType);
extern void NiTransformData_ReplaceScaleAnim(NiTransformData *self, class NiFloatKey *pkKeys,
                          unsigned int uiNumKeys, int eType);
// src: PC_PDB_2019 0x141c206b0
void NiTransformInterpolator::Collapse() {
  if (!m_spData)
    return;
  NiQuatTransform kCollapsedTransform;

  {
    unsigned num = m_spData->m_usNumPosKeys;
    NiAnimationKey::KeyType type = m_spData->m_ePosType;
    unsigned char stride = m_spData->m_ucPosSize;
    NiPosKey *keys = m_spData->m_pkPosKeys;
    if (!num) {
      NiTransformData_ReplacePosAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
      if (m_kTransformValue.m_kTranslate.x != -FLT_MAX)
        kCollapsedTransform.m_kTranslate = m_kTransformValue.m_kTranslate;
    } else {
      NiPoint3 first = keys->m_Pos;
      bool constant = false;
      if (num == 1)
        constant = true;
      else if (type == NiAnimationKey::LINKEY ||
               type == NiAnimationKey::STEPKEY) {
        constant = true;
        for (unsigned i = 1; constant && i < num; ++i) {
          if (keys->GetKeyAt(i, stride)->m_Pos != first)
            constant = false;
        }
      }
      if (constant) {
        NiTransformData_ReplacePosAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
        kCollapsedTransform.m_kTranslate = first;
      } else if (m_kTransformValue.m_kTranslate.x != -FLT_MAX)
        kCollapsedTransform.m_kTranslate = m_kTransformValue.m_kTranslate;
    }
  }

  {
    unsigned num = m_spData->m_usNumRotKeys;
    NiAnimationKey::KeyType type = m_spData->m_eRotType;
    unsigned char stride = m_spData->m_ucRotSize;
    NiRotKey *keys = m_spData->m_pkRotKeys;
    if (!num) {
      NiTransformData_ReplaceRotAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
      if (m_kTransformValue.m_kRotate.m_fX != -FLT_MAX)
        kCollapsedTransform.m_kRotate = m_kTransformValue.m_kRotate;
    } else {
      NiQuaternion first = keys->m_quat;
      bool constant = false;
      if (num == 1 && type != NiAnimationKey::EULERKEY)
        constant = true;
      else if (type == NiAnimationKey::LINKEY ||
               type == NiAnimationKey::STEPKEY) {
        constant = true;
        for (unsigned i = 1; constant && i < num; ++i) {
          if (keys->GetKeyAt(i, stride)->m_quat != first)
            constant = false;
        }
      }
      if (constant) {
        NiTransformData_ReplaceRotAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
        kCollapsedTransform.m_kRotate = first;
      } else if (m_kTransformValue.m_kRotate.m_fX != -FLT_MAX)
        kCollapsedTransform.m_kRotate = m_kTransformValue.m_kRotate;
    }
  }

  {
    unsigned num = m_spData->m_usNumScaleKeys;
    NiAnimationKey::KeyType type = m_spData->m_eScaleType;
    unsigned char stride = m_spData->m_ucScaleSize;
    NiFloatKey *keys = m_spData->m_pkScaleKeys;
    if (!num) {
      NiTransformData_ReplaceScaleAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
      if (m_kTransformValue.m_fScale != -FLT_MAX)
        kCollapsedTransform.m_fScale = m_kTransformValue.m_fScale;
    } else {
      float first = keys->m_fValue;
      bool constant = false;
      if (num == 1)
        constant = true;
      else if (type == NiAnimationKey::LINKEY ||
               type == NiAnimationKey::STEPKEY) {
        constant = true;
        for (unsigned i = 1; constant && i < num; ++i) {
          if (keys->GetKeyAt(i, stride)->m_fValue != first)
            constant = false;
        }
      }
      if (constant) {
        NiTransformData_ReplaceScaleAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
        kCollapsedTransform.m_fScale = first;
      } else if (m_kTransformValue.m_fScale != -FLT_MAX)
        kCollapsedTransform.m_fScale = m_kTransformValue.m_fScale;
    }
  }
  if (!m_spData->m_usNumPosKeys && !m_spData->m_usNumRotKeys &&
      !m_spData->m_usNumScaleKeys)
    m_spData = 0;
  m_kTransformValue = kCollapsedTransform;
}
}   // namespace f4m_141c206b0

// @f4 0x141c20d50
// NiQuatTransform::operator!=   niquattransform.inl:172
namespace f4m_141c20d60 {
// NiQuatTransform_op_differs - NiQuatTransform::operator!=  // src: PDB 1.10.155
// Tests two transforms for inequality across translation, rotation and scale.
bool NiQuatTransform_op_differs(const void* thisTransform, const void* otherTransform)
{
    const float* a = (const float*)thisTransform;
    const float* b = (const float*)otherTransform;
    int different = 0;

    if (a[0] != b[0] || a[1] != b[1] || a[2] != b[2]
        || a[3] != b[3] || a[4] != b[4] || a[5] != b[5]
        || a[6] != b[6])
    {
        different = 0;
    }
    else if (a[7] != b[7])
    {
        different = 0;
    }
    else
    {
        different = 1;
    }

    return (unsigned char)different == 0;
}
}   // namespace f4m_141c20d60

// @f4 0x141c20dc0
// NiQuaternion::operator!=   niquaternion.inl:147
namespace f4m_141c20dd0 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

bool NiQuaternion_op_differs(const Vector4* first, const Vector4* second)
{
    if (first->x == second->x && first->y == second->y && first->z == second->z && first->w == second->w)
        return false;
    return true;
}
}   // namespace f4m_141c20dd0

// @f4 0x141c20f90
// NiQuatTransform::IsTransformInvalid   niquattransform.inl:140
namespace f4m_141c20fa0 {
// name: compares to -FLT_MAX

extern float DAT_142c4b1f4;

// src: reasoned name (compares three floats of an object against a constant)
bool IsBoundUnset_141c20fa0(const float* values)
{
    float zero = DAT_142c4b1f4;
    if (zero == values[7] && zero == values[4] && zero == values[0])
        return true;
    return false;
}
}   // namespace f4m_141c20fa0

// @f4 0x142af0ad0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af0ae0 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float ISQRT_ADDITIVE_CONSTANT_f;
// Stores the ratio of the value to the square root of the base.
void init_ISQRT_ADDITIVE_CONSTANT()
{
    ISQRT_ADDITIVE_CONSTANT_f = DAT_142d055b4 / sqrtf(DAT_142d055b0);
}
}   // namespace f4m_142af0ae0

// @f4 0x142af0af0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af0b00 {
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
}   // namespace f4m_142af0b00
