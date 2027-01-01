#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x1402a2c20
// BGSCharacterMorph::Transform::operator=   bgscharactermorph.cpp:69
namespace f4m_1402a2c30 {
struct S_1402a2c30 { uint32_t f0,f1,f2,f3,f4,f5,f6,f7,f8; };
void BGSCharacterMorph_Transform_op_assign(S_1402a2c30* self, S_1402a2c30* src)
{
    self->f0 = src->f0; self->f1 = src->f1; self->f2 = src->f2;
    self->f3 = src->f3; self->f4 = src->f4; self->f5 = src->f5;
    self->f6 = src->f6; self->f7 = src->f7; self->f8 = src->f8;
}
}   // namespace f4m_1402a2c30

// @f4 0x1402a2cd0
// BGSCharacterMorph::Transform::operator+=   bgscharactermorph.cpp:51
namespace f4m_1402a2ce0 {
// Stand-ins (Q5 flagged until include/ has the types).
struct Row_1402a2ce0 {
    float x;
    float y;
    float z;

    void operator+=(const Row_1402a2ce0& o) {
        x += o.x;
        y += o.y;
        z += o.z;
    }
};

struct Mat3x3_1402a2ce0 {
    Row_1402a2ce0 r0;
    Row_1402a2ce0 r1;
    Row_1402a2ce0 r2;

    void BGSCharacterMorph_Transform_op_add(Mat3x3_1402a2ce0* o);
};

void Mat3x3_1402a2ce0::BGSCharacterMorph_Transform_op_add(Mat3x3_1402a2ce0* o)
{
    r0 += o->r0;
    r1 += o->r1;
    r2 += o->r2;
}
}   // namespace f4m_1402a2ce0

// @f4 0x1402a2d60
// BGSCharacterMorph::Transform::operator*=   bgscharactermorph.cpp:60
namespace f4m_1402a2d70 {
// src: PC_PDB_2019 0x1402a2d70

struct NiPoint3
{
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08

    NiPoint3& operator*=(float afScalar);
};

struct BGSCharacterMorph
{
    struct Transform
    {
        NiPoint3 kPosition; // +0x00
        NiPoint3 kRotation; // +0x0C
        NiPoint3 kScale;    // +0x18

        void operator*=(float afScalar);
    };
};

NiPoint3& NiPoint3::operator*=(float afScalar)
{
    x *= afScalar;
    y *= afScalar;
    z *= afScalar;
    return *this;
}

void BGSCharacterMorph::Transform::operator*=(float afScalar)
{
    kPosition *= afScalar;
    kRotation *= afScalar;
    kScale *= afScalar;
}
}   // namespace f4m_1402a2d70

// @f4 0x1402a2de0
// BGSCharacterMorph::Transform::SaveTo   bgscharactermorph.cpp:78
namespace f4m_1402a2df0 {
struct MorphPoint {
  float x, y, z;
};

struct FaceMorphValues {
  MorphPoint position, rotation;
  float scale;
  float extra[2];
};

struct MorphWriter {
  unsigned char *begin;
  unsigned length;
  unsigned char *cursor;

  void write(float value) {
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      *cursor = bytes[i];
      ++cursor;
    }
  }
};

void BGSCharacterMorph_Transform_SaveTo(const FaceMorphValues &morph, MorphWriter &writer) {
  writer.write(morph.position.x);
  writer.write(morph.position.y);
  writer.write(morph.position.z);
  writer.write(morph.rotation.x);
  writer.write(morph.rotation.y);
  writer.write(morph.rotation.z);
  writer.write(morph.scale);
  writer.write(morph.extra[0]);
  writer.write(morph.extra[1]);
}
}   // namespace f4m_1402a2df0

// @f4 0x1402a32f0
// BGSCharacterMorph::TransformMinMax::CalcWeightedTransform   bgscharactermorph.cpp:120
namespace f4m_1402a3300 {
// src: PC_PDB_2019 0x1402a3300

namespace BGSCharacterMorph
{

struct Transform
{
    NiPoint3 kPosition;
    NiPoint3 kRotation;
    NiPoint3 kScale;
};

struct TransformMinMax
{
    Transform Minima;
    Transform Maxima;

    void CalcWeightedTransform(Transform& arResult, Transform const& arWeights, float aIntensity) const;
};

}

extern "C"
{

    extern const float DEG_TO_RAD_f;  // DEG_TO_RAD
}

static inline void ScaleRad(NiPoint3& p, float f) throw()
{
    p.x = p.x * f;
    p.y = p.y * f;
    p.z = p.z * f;
}

// A positive weight selects the maximum, otherwise the minimum is used with
// its sign flipped.
static inline float Weighted(float aWeight, float aMin, float aMax)
{
    if (aWeight > 0.0f)
        return aWeight * aMax;
    return -(aWeight * aMin);
}

void BGSCharacterMorph::TransformMinMax::CalcWeightedTransform(BGSCharacterMorph::Transform& arResult, BGSCharacterMorph::Transform const& arWeights, float aIntensity) const
{
    arResult.kPosition.x = Weighted(arWeights.kPosition.x, Minima.kPosition.x, Maxima.kPosition.x) * aIntensity;
    arResult.kPosition.y = Weighted(arWeights.kPosition.y, Minima.kPosition.y, Maxima.kPosition.y) * aIntensity;
    arResult.kPosition.z = Weighted(arWeights.kPosition.z, Minima.kPosition.z, Maxima.kPosition.z) * aIntensity;

    arResult.kRotation.x = Weighted(arWeights.kRotation.x, Minima.kRotation.x, Maxima.kRotation.x) * aIntensity;
    arResult.kRotation.y = Weighted(arWeights.kRotation.y, Minima.kRotation.y, Maxima.kRotation.y) * aIntensity;
    float rotationZ = Weighted(arWeights.kRotation.z, Minima.kRotation.z, Maxima.kRotation.z);
    float degreesToRadians = DEG_TO_RAD_f;
    arResult.kRotation.z = rotationZ * aIntensity;

    ScaleRad(arResult.kRotation, degreesToRadians);

    arResult.kScale.x = Weighted(arWeights.kScale.x, Minima.kScale.x, Maxima.kScale.x) * aIntensity;
    arResult.kScale.y = Weighted(arWeights.kScale.x, Minima.kScale.y, Maxima.kScale.y) * aIntensity;
    arResult.kScale.z = Weighted(arWeights.kScale.x, Minima.kScale.z, Maxima.kScale.z) * aIntensity;
}
}   // namespace f4m_1402a3300

// @f4 0x1402a35d0
// BGSCharacterMorph::FacialBoneRegion::GetEffectiveAxes   bgscharactermorph.cpp:153
namespace f4m_1402a35e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::TransformMinMax: the minimum and maximum transforms, nine floats each)
    struct TransformMinMax
    {
        float fMin[9];   // 0x00
        float fMax[9];   // 0x24
    };
}

// A hash map: 24-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
        return eResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: its bones at 0x48; layout from its use)
    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cData00[0x40];
        unsigned __int64 uiMapPad40;                                  // 0x40 (the map's first 8 bytes)
        BSTHashMap<BSFixedString, TransformMinMax*> BoneMinMaxMap;    // 0x48 (the map's scatter table; the PDB map starts at 0x40)
    };

    namespace
    {
        // The captures of the lambda that adds the axes each bone moves to the result.
        struct AxesCollector;
    }
}

// The body of that lambda (the game's lambda operator()), compiled as its own function: marks each axis that the
// minimum or the maximum moves.
static BSContainer::ForEachResult lambda_8bf1454f_op_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax);

namespace BGSCharacterMorph
{
    namespace
    {
        struct AxesCollector
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax) const
            {
                return lambda_8bf1454f_op_call(this, arBoneName, apMinMax);
            }

            unsigned int* puiAxes;
        };
    }
}

static BSContainer::ForEachResult lambda_8bf1454f_op_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax)
{
    if (apMinMax)
    {
        if (apMinMax->fMin[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMax[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMin[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMax[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMin[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMax[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMin[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMax[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMin[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMax[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMin[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMax[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMin[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMax[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMin[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMax[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMin[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
        if (apMinMax->fMax[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
    }
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x1402a35e0
unsigned int BGSCharacterMorph::FacialBoneRegion::GetEffectiveAxes() const
{
    unsigned int uiAxes = 0;
    const AxesCollector kCollector = { &uiAxes };
    BoneMinMaxMap.ForEach(kCollector);
    return uiAxes;
}
}   // namespace f4m_1402a35e0

// @f4 0x1402a3680
// BGSCharacterMorph::GetWeightComponentName   bgscharactermorph.cpp:31
namespace f4m_1402a3690 {
extern const char* const ppWeightComponentNamesA[];

// src: Thin, Muscular and Fat entries used in character bone-scale filenames.
const char* GetBodyMorphName(int morphIndex)
{
    return ppWeightComponentNamesA[morphIndex];
}
}   // namespace f4m_1402a3690

// @f4 0x1402a36a0
// BGSCharacterMorph::QBodyMorphRegionName   bgscharactermorph.cpp:21
namespace f4m_1402a36b0 {
extern void* ppBodyMorphRegionNamesA[];

void* BGSCharacterMorph_QBodyMorphRegionName(int32_t index)
{
    return ppBodyMorphRegionNamesA[index];
}
}   // namespace f4m_1402a36b0

// @f4 0x1402a36c0
// <lambda_6527b89e81db528ae9f4028ab089c054>::<lambda_6527b89e81db528ae9f4028ab089c054>   bgscharactermorph.cpp:124
namespace f4m_1402a36d0 {
void* lambda_6527b89e_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1402a36d0

// @f4 0x1402a36d0
// <lambda_6527b89e81db528ae9f4028ab089c054>::operator()   bgscharactermorph.cpp:122
namespace f4m_1402a36e0 {
// Holds a pointer to a scale factor.
struct ScaledRate_1402a36e0
{
	float* m_scale;  // 00

	float lambda_6527b89e_op_call(float a_negative, float a_positive, float a_amount);
};

// For a positive amount, the positive rate times the amount; otherwise minus the negative rate times the amount;
// either way times the scale factor.
float ScaledRate_1402a36e0::lambda_6527b89e_op_call(float a_negative, float a_positive, float a_amount)
{
	return (a_amount > 0.0f ? a_positive * a_amount : -(a_negative * a_amount)) * *m_scale;
}
}   // namespace f4m_1402a36e0

// @f4 0x1402a3710
// <lambda_8bf1454f4e2b9db751881e4c08c0fa4c>::<lambda_8bf1454f4e2b9db751881e4c08c0fa4c>   bgscharactermorph.cpp:196
namespace f4m_1402a3720 {
void* lambda_8bf1454f_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1402a3720

// @f4 0x1402a3880
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BGSCharacterMorph::TransformMinMax *,BSTDefaultScatterTable<BSFixedString,BGSCharacterMorph::TransformMinMax *> > >::ForEach<<lambda_8bf1454f4e2b9db751881   bsthashmap.h:332
namespace f4m_1402a3890 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ForEachImpl(void*);

void BSTHashMapBase_ForEach(Object* apArg1)
{
    BSTScatterTableBase_ForEachImpl(&apArg1->m8);
}
}   // namespace f4m_1402a3890

// @f4 0x1402a3890
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::TransformMinMax *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:1505
namespace f4m_1402a38a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::TransformMinMax: the minimum and maximum transforms, nine floats each)
    struct TransformMinMax
    {
        float fMin[9];   // 0x00
        float fMax[9];   // 0x24
    };
}

// A hash map: 24-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
        return eResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: its bones at 0x48; layout from its use)
    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cData00[0x40];
        unsigned __int64 uiMapPad40;                                  // 0x40 (the map's first 8 bytes)
        BSTHashMap<BSFixedString, TransformMinMax*> BoneMinMaxMap;    // 0x48 (the map's scatter table; the PDB map starts at 0x40)
    };

    namespace
    {
        // The captures of the lambda that adds the axes each bone moves to the result.
        struct AxesCollector;
    }
}

// The body of that lambda (the game's lambda operator()), compiled as its own function: marks each axis that the
// minimum or the maximum moves.
static BSContainer::ForEachResult lambda_8bf1454f_op_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax);

namespace BGSCharacterMorph
{
    namespace
    {
        struct AxesCollector
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax) const
            {
                return lambda_8bf1454f_op_call(this, arBoneName, apMinMax);
            }

            unsigned int* puiAxes;
        };
    }
}

static BSContainer::ForEachResult lambda_8bf1454f_op_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax)
{
    if (apMinMax)
    {
        if (apMinMax->fMin[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMax[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMin[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMax[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMin[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMax[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMin[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMax[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMin[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMax[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMin[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMax[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMin[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMax[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMin[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMax[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMin[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
        if (apMinMax->fMax[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
    }
    return BSContainer::kContinue;
}

// The bone map's ForEachImpl with the effective-axes lambda, compiled out of line (in the original a member
// template, BSTScatterTableBase<...>::ForEachImpl<lambda>(const lambda& aFunctor) const; the map comes first here).
// src: PC_PDB_2019 0x1402a38a0
BSContainer::ForEachResult BSTScatterTableBase_ForEachImpl(const BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax*>& arMap, const BGSCharacterMorph::AxesCollector& aFunctor)
{
    return arMap.ForEach(aFunctor);
}
}   // namespace f4m_1402a38a0

// @f4 0x1402a3c90
// BGSCharacterMorph::TransformMinMax::TransformMinMax
namespace f4m_1402a3ca0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
struct V18_1402a3ca0 { float f[18]; };
V18_1402a3ca0* BGSCharacterMorph_TransformMinMax_ctor(V18_1402a3ca0* self)
{
    self->f[0] = NiPoint3_ZERO; self->f[1] = DAT_145c08da4; self->f[2] = DAT_145c08da8;
    self->f[3] = NiPoint3_ZERO; self->f[4] = DAT_145c08da4; self->f[5] = DAT_145c08da8;
    self->f[6] = NiPoint3_ZERO; self->f[7] = DAT_145c08da4; self->f[8] = DAT_145c08da8;
    self->f[9] = NiPoint3_ZERO; self->f[10] = DAT_145c08da4; self->f[11] = DAT_145c08da8;
    self->f[12] = NiPoint3_ZERO; self->f[13] = DAT_145c08da4; self->f[14] = DAT_145c08da8;
    self->f[15] = NiPoint3_ZERO; self->f[16] = DAT_145c08da4; self->f[17] = DAT_145c08da8;
    return self;
}
}   // namespace f4m_1402a3ca0
