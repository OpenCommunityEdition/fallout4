#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <emmintrin.h>

// @f4 0x1407ff730
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ff740 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ff740

// @f4 0x1407ff780
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ff790 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407ff790 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407ff790 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407ff790* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1407ff790* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1407ff790** item)
{
    EntryManager1407ff790* manager = DAT_1458cd0a0;
    Entry1407ff790* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407ff790

// @f4 0x1407ff7d0
// AnimationSystemUtils::UtilsClipData::UtilsClipData   animationsystemutils.cpp:129
namespace f4m_1407ff7e0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18_1407ff7e0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace f4m_1407ff7e0

// @f4 0x1407ff7f0
// AnimationSystemUtils::UtilsClipData::UtilsClipData   animationsystemutils.cpp:141
namespace f4m_1407ff800 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
};
#pragma pack(pop)



Object* AnimationSystemUtils_UtilsClipData_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u10 = 0x3f800000;
	apThis->u14 = 0x3f800000;
	return apThis;
}
}   // namespace f4m_1407ff800

// @f4 0x1407ff810
// AnimationSystemUtils::UtilsClipData::UtilsClipData   animationsystemutils.cpp:157
namespace f4m_1407ff820 {
// Two pointers followed by three floats.
struct Record {
    void* first;
    void* second;
    float x;
    float y;
    float z;
};

// AnimationSystemUtils_UtilsClipData_ctor_2: fills a record and returns it.  src: reasoned name (placeholder kept)
Record* AnimationSystemUtils_UtilsClipData_ctor_2(Record* self, void* first, void* second, float x, float y, float z)
{
    self->first = first;
    self->second = second;
    self->x = x;
    self->y = y;
    self->z = z;
    return self;
}
}   // namespace f4m_1407ff820

// @f4 0x1407ff840
// AnimationSystemUtils::UtilsClipData::UtilsClipData   animationsystemutils.cpp:177
namespace f4m_1407ff850 {
struct DataBlock
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" DataBlock* AnimationSystemUtils_UtilsClipData_ctor_3(DataBlock* dest, const DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field08 = src->field08;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;

    return dest;
}
}   // namespace f4m_1407ff850

// @f4 0x1407ff870
// AnimationSystemUtils::UtilsClipData::operator=   animationsystemutils.cpp:183
namespace f4m_1407ff880 {
struct DataBlock
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" DataBlock* AnimationSystemUtils_UtilsClipData_op_assign(DataBlock* dest, const DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field08 = src->field08;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;

    return dest;
}
}   // namespace f4m_1407ff880

// @f4 0x1407ff8a0
// AnimationSystemUtils::UtilsClipData::~UtilsClipData   animationsystemutils.cpp:162
namespace f4m_1407ff8b0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern __declspec(thread) unsigned int etMemContextS;

void AnimationSystemUtils_UtilsClipData_dtor(Object* apThis)
{
	unsigned int v0 = etMemContextS;
	apThis->u0 = 0;
	apThis->u8 = 0;
	etMemContextS = v0;
}
}   // namespace f4m_1407ff8b0

// @f4 0x1407ffd10
// AnimationSystemUtils::GetStoredClipInfoFromEvent   animationsystemutils.cpp:320
namespace f4m_1407ffd20 {
struct StackObj38
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern void* DAT_1458d0770;
unsigned char AnimationEventLookupSingleton_GetClipGeneratorForEvent(void*, void*, void*);
unsigned char BSTArray_Add(void*, void*, void*);
unsigned char AnimationClipDataSingleton_GetClipInformation(void*, void*, void*, void*, void*);
void* BSFixedString_ctor(void*, void*, void*, void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_dtor(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

int AnimationSystemUtils_GetStoredClipInfoFromEvent(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    unsigned char tmp[8];
    StackObj38 tmp2;
    unsigned char value7;
    void* result;
    unsigned char result2;
    void* result3;
    void* result4;
    unsigned char result5;
    unsigned char result6;
    void* result7;
    result = BSFixedString_ctor(tmp, apArg2, apArg3, apArg4);
    result2 = AnimationEventLookupSingleton_GetClipGeneratorForEvent(apArg3, apArg2, tmp);
    unsigned char value9;
    if (result2 != 0)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            result3 = BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
            result4 = atexit_f(QEmptyString_2_destroy_empty);
        }
        tmp2.m0 = 0;
        tmp2.m8 = 0;
        result5 = AnimationClipDataSingleton_GetClipInformation(DAT_1458d0770, apArg1, tmp, DAT_1458d4170, &tmp2);
        if (result5 == 0)
        {
            value7 = result5;
            goto L_bb;
        }
        result6 = BSTArray_Add(apArg4, tmp2.m0, tmp2.m8);
        value9 = 1;
    }
    else
    {
        value7 = result2;
        L_bb: ;
        value9 = 0;
    }
    result7 = BSFixedString_dtor(tmp);
    return value9;
}
}   // namespace f4m_1407ffd20

// @f4 0x1407ffe00
// AnimationSystemUtils::SumAnimationDataToTime   animationsystemutils.cpp:390
namespace f4m_1407ffe10 {
// A point (three floats), copied float by float.
struct P_FE10Point {
    float x;   // 00
    float y;   // 04
    float z;   // 08

    P_FE10Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

// A rotation (four floats).
struct P_FE10Rotation {
    float w;   // 00
    float x;   // 04
    float y;   // 08
    float z;   // 0C
};

class P_FE10Source;

extern float NiPoint3_ZERO;              // the zero point's x
extern float DAT_145c08da4;              // the zero point's y
extern float DAT_145c08da8;              // the zero point's z
extern P_FE10Rotation NiQuaternion_IDENTITY;     // the identity rotation

bool GetAnimationDataAtTime(P_FE10Source* source, float time, P_FE10Point* point, P_FE10Rotation* rotation);  // samples
void NiQuaternion_FastNormalize(P_FE10Rotation* rotation);                                        // inverts a rotation
P_FE10Rotation* NiQuaternion_UnitInverse(P_FE10Rotation* result, const P_FE10Rotation* rotation);  // normalises a rotation
void NiQuaternion_op_multiply(P_FE10Rotation* rotation, const P_FE10Rotation* by);             // rotates by a rotation

// src: reasoned name (samples a pose relative to the start; the real name is not known yet).
// Samples the source at the time and at 0; makes the sampled pose relative to the start pose (offset taken off,
// rotation combined with the normalised inverse start rotation). Fails when either sample fails.
bool AnimationSystemUtils_SumAnimationDataToTime(P_FE10Source* source, float time, P_FE10Point* point, P_FE10Rotation* rotation)
{
    P_FE10Point startPoint(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
    P_FE10Rotation startRotation = NiQuaternion_IDENTITY;
    if (GetAnimationDataAtTime(source, time, point, rotation) && GetAnimationDataAtTime(source, 0.0f, &startPoint, &startRotation)) {
        NiQuaternion_FastNormalize(&startRotation);
        P_FE10Rotation normalised;
        startRotation = *NiQuaternion_UnitInverse(&normalised, &startRotation);
        point->x -= startPoint.x;
        point->y -= startPoint.y;
        point->z -= startPoint.z;
        NiQuaternion_op_multiply(rotation, &startRotation);
        return true;
    }
    return false;
}
}   // namespace f4m_1407ffe10

// @f4 0x140800110
// AnimationSystemUtils::GetEventTimeFromClipData   animationsystemutils.cpp:412
namespace f4m_140800120 {
class MeasureSource;
class MeasureTarget;

// src: reasoned name. Measures between two objects, writing two float results; returns whether it succeeded.
bool AnimationSystemUtils_GetTimesForClipDataFromEvent(MeasureSource* source, MeasureTarget* target, float* primary, float* secondary, bool flag);

// The same measurement when only the first result is wanted.
bool AnimationSystemUtils_GetEventTimeFromClipData(MeasureSource* source, MeasureTarget* target, float* primary, bool flag)
{
    float unused;
    return AnimationSystemUtils_GetTimesForClipDataFromEvent(source, target, primary, &unused, flag);
}
}   // namespace f4m_140800120

// @f4 0x140800510
// AnimationSystemUtils::GetAnimationTranslation   animationsystemutils.cpp:503
namespace f4m_140800520 {
struct MotionPoint {
    float x, y, z;
    MotionPoint() {}
    MotionPoint(float x, float y, float z) : x(x), y(y), z(z) {}
    MotionPoint(const MotionPoint& p) : x(p.x), y(p.y), z(p.z) {}
    MotionPoint& operator=(const MotionPoint& p) {
        x = p.x; y = p.y; z = p.z; return *this;
    }
    MotionPoint operator-(const MotionPoint& p) const {
        return MotionPoint(x - p.x, y - p.y, z - p.z);
    }
    MotionPoint operator*(float weight) const {
        return MotionPoint(x * weight, y * weight, z * weight);
    }
    void operator+=(const MotionPoint& p) { x += p.x; y += p.y; z += p.z; }
};
extern const MotionPoint NiPoint3_ZERO;
struct MotionSamples {
    unsigned __int64 taggedData;
    unsigned count;
    bool hasTaggedStorage() const { return (static_cast<unsigned char>(taggedData) & 1) != 0; }
    const MotionPoint& last() const;
};
extern const MotionPoint* BSTInterpolatorData_GetZeroItem(const MotionSamples*);
inline const MotionPoint& MotionSamples::last() const {
    if (count > static_cast<unsigned>(!hasTaggedStorage()))
        return reinterpret_cast<const MotionPoint*>(taggedData & ~1ULL)[count - 1];
    return *BSTInterpolatorData_GetZeroItem(this);
}
struct MotionTrack {
    void* type;
    MotionSamples samples;
    char trackState[0x18];
    float duration;
};
struct MotionClip {
    char playback[12];
    float offset;
    bool loop, mirror;
};
struct MotionContribution {
    MotionClip* clip;
    MotionTrack* track;
    float rate, weight;
    unsigned __int64 state;
};
struct MotionBlend {
    void* type;
    MotionContribution* entries;
    unsigned capacity, allocatorState, count;
};
extern void BoundAnimationData_GetTranslationAtTime(MotionTrack*, float, MotionPoint&);
bool AnimationSystemUtils_GetAnimationTranslation(const MotionBlend* blend, MotionPoint& output) {
    output = NiPoint3_ZERO;
    bool contributed = false;
    for (unsigned i = 0; i < blend->count; ++i) {
        if (!(blend->entries[i].weight <= 0.0f) && blend->entries[i].track && blend->entries[i].clip) {
            MotionPoint endpoint = !(blend->entries[i].rate < 0) ? blend->entries[i].track->samples.last() : NiPoint3_ZERO;
            MotionPoint sampled = NiPoint3_ZERO;
            float rate = blend->entries[i].rate;
            float time = rate > 0 ? rate * 0.0f + blend->entries[i].clip->offset
                                  : rate * 0.0f + blend->entries[i].track->duration - blend->entries[i].clip->offset;
            BoundAnimationData_GetTranslationAtTime(blend->entries[i].track, time, sampled);
            MotionPoint delta = (endpoint - sampled) * blend->entries[i].weight;
            if (blend->entries[i].clip->mirror)
                delta.x = -delta.x;
            output += delta;
            contributed = true;
        }
    }
    return contributed;
}
}   // namespace f4m_140800520

// @f4 0x140800db0
// AnimationSystemUtils::GetTranslationFromClipData   animationsystemutils.cpp:628
namespace f4m_140800dc0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
  NiPoint3(const NiPoint3 &pt) : x(pt.x), y(pt.y), z(pt.z) {}
  NiPoint3 &operator=(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &pt) const {
    return NiPoint3(x - pt.x, y - pt.y, z - pt.z);
  }
  NiPoint3 &operator*=(float fScalar) {
    x *= fScalar;
    y *= fScalar;
    z *= fScalar;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &pt) {
    x -= pt.x;
    y -= pt.y;
    z -= pt.z;
    return *this;
  }
  NiPoint3 operator*(float fScalar) const {
    return NiPoint3(x * fScalar, y * fScalar, z * fScalar);
  }
};
extern const NiPoint3 NiPoint3_ZERO;

struct InterpolatorSamples {
  unsigned __int64 taggedData;
  unsigned count;
  bool hasTaggedStorage() const {
    return (static_cast<unsigned char>(taggedData) & 1) != 0;
  }
  const NiPoint3 &last() const;
};
extern const NiPoint3 *BSTInterpolatorData_GetZeroItem(const InterpolatorSamples *);
inline const NiPoint3 &InterpolatorSamples::last() const {
  if (count > static_cast<unsigned>(!hasTaggedStorage()))
    return reinterpret_cast<const NiPoint3 *>(taggedData & ~1ULL)[count - 1];
  return *BSTInterpolatorData_GetZeroItem(this);
}

class BoundAnimationData {
public:
  void *type;
  InterpolatorSamples Translations;
  char animation[0x18];
  float duration;
  void GetTranslationAtTime(float afDelta, NiPoint3 &arOut) const;
};

struct ClipTiming {
  char playback[12];
  float offset;
  bool loop, mirror;
};

template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  unsigned __int64 capacity;
  unsigned size;
};

namespace AnimationSystemUtils {
struct UtilsClipData {
  ClipTiming *clip;
  BoundAnimationData *bound;
  float speed;
  float weight;
  unsigned __int64 state;
  float TimeAt(float afTime) const {
    return speed > 0 ? speed * afTime + clip->offset
                     : speed * afTime + bound->duration - clip->offset;
  }
};

// src: PC_PDB_2019 0x140800dc0
void GetTranslationFromClipData(const BSScrapArray<UtilsClipData> &arClipData,
                                float afTime, NiPoint3 &arOut) {
  arOut = NiPoint3_ZERO;
  for (unsigned i = 0; i < arClipData.size; ++i) {
    if (arClipData.data[i].bound && arClipData.data[i].clip) {
      NiPoint3 niptempTranslation = NiPoint3_ZERO;
      arClipData.data[i].bound->GetTranslationAtTime(
          arClipData.data[i].TimeAt(afTime), niptempTranslation);
      if (arClipData.data[i].speed < 0)
        niptempTranslation -= arClipData.data[i].bound->Translations.last();
      niptempTranslation *= arClipData.data[i].weight;
      float fX = niptempTranslation.x;
      if (arClipData.data[i].clip->mirror)
        fX = -fX;
      arOut.x += fX;
      arOut.y += niptempTranslation.y;
      arOut.z += niptempTranslation.z;
    }
  }
}
} // namespace AnimationSystemUtils
}   // namespace f4m_140800dc0

// @f4 0x140800fb0
// AnimationSystemUtils::GetVelocityFromClipData   animationsystemutils.cpp:648
namespace f4m_140800fc0 {
struct MotionPoint {
    float x, y, z;
    MotionPoint() {}
    MotionPoint(float x, float y, float z) : x(x), y(y), z(z) {}
    MotionPoint(const MotionPoint& p) : x(p.x), y(p.y), z(p.z) {}
    MotionPoint& operator=(const MotionPoint& p) {
        x = p.x; y = p.y; z = p.z; return *this;
    }
    MotionPoint operator-(const MotionPoint& p) const {
        return MotionPoint(x - p.x, y - p.y, z - p.z);
    }
    MotionPoint operator*(float weight) const {
        return MotionPoint(x * weight, y * weight, z * weight);
    }
};
extern const MotionPoint NiPoint3_ZERO;
struct MotionSamples {
    unsigned __int64 taggedData;
    unsigned count;
};
struct MotionTrack {
    void* type;
    MotionSamples samples;
    char trackState[0x18];
    float duration;
};
struct MotionClip {
    char playback[12];
    float offset;
    bool loop, mirror;
};
struct MotionContribution {
    MotionClip* clip;
    MotionTrack* track;
    float rate, weight;
    unsigned __int64 state;
};
struct MotionBlend {
    void* type;
    MotionContribution* entries;
    unsigned capacity, allocatorState, count;
};
extern void BoundAnimationData_GetTranslationAtTime(MotionTrack*, float, MotionPoint&);
extern float AnimationSystemUtils_GetAnimationEndTime(const MotionBlend*);
inline float sampleTime(const MotionContribution& entry, float time) {
    return entry.rate > 0 ? entry.rate * time + entry.clip->offset
                          : entry.rate * time + entry.track->duration - entry.clip->offset;
}
void AnimationSystemUtils_GetVelocityFromClipData(const MotionBlend* blend, float time, MotionPoint& velocity) {
    velocity = NiPoint3_ZERO;
    const float sampleInterval = 0.03333f;
    float duration = AnimationSystemUtils_GetAnimationEndTime(blend);
    if (duration >= sampleInterval) {
        if (time > duration)
            time = duration;
        else if (!(time >= sampleInterval))
            time = sampleInterval;
        float previousTime = time - sampleInterval;
        for (unsigned i = 0; i < blend->count; ++i) {
            if (blend->entries[i].track && blend->entries[i].clip) {
                MotionPoint previous = NiPoint3_ZERO;
                MotionPoint current = NiPoint3_ZERO;
                BoundAnimationData_GetTranslationAtTime(blend->entries[i].track, sampleTime(blend->entries[i], previousTime), previous);
                BoundAnimationData_GetTranslationAtTime(blend->entries[i].track, sampleTime(blend->entries[i], time), current);
                velocity = (current - previous) * (1.0f / sampleInterval);
            }
        }
    }
}
}   // namespace f4m_140800fc0

// @f4 0x1408011c0
// AnimationSystemUtils::GetRotSpeedFromClipData   animationsystemutils.cpp:676
namespace f4m_1408011d0 {
extern "C" {
extern float DAT_142d055a4;
extern float DAT_142d055b8;
extern unsigned NiQuaternion_IDENTITY;
extern unsigned DAT_143848c04;
extern unsigned DAT_143848c08;
extern unsigned DAT_143848c0c;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

struct NiQuaternion {  // src: PDB 1.10.155
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiPoint4 {  // src: PDB 1.10.155
    float m_pt[4];
};

struct NiMatrix3 {  // src: PDB 1.10.155
    NiPoint4 m_pEntry[3];
};

struct AnimationData {  // src: PDB 1.10.155
    char pad0[0xC];
    float startTime;
};

struct BoundAnimationData {  // src: PDB 1.10.155
    char pad0[0x30];
    float duration;
};

struct UtilsClipData {  // src: PDB 1.10.155
    AnimationData* spAnimation;
    BoundAnimationData* pBound;
    float speed;
    char pad1[0x0C];
};

struct ClipDataArray {  // src: PDB 1.10.155
    char pad0[8];
    UtilsClipData* pBuffer;
    char pad1[8];
    uint32_t size;
};

extern "C" {
extern float AnimationSystemUtils_GetAnimationEndTime(const ClipDataArray* clip);
extern void BoundAnimationData_GetRotationAtTime(BoundAnimationData* bound, float time, NiQuaternion* out);
extern NiQuaternion* NiQuaternion_UnitInverse(NiQuaternion* result, const NiQuaternion* quat);
extern NiQuaternion* NiQuaternion_op_multiply(NiQuaternion* self, const NiQuaternion* other);
extern void NiQuaternion_ToRotation(const NiQuaternion* quat, NiMatrix3* out);
extern void NiMatrix3_ToEulerAnglesZXY(const NiMatrix3* matrix, float* fz, float* fx, float* fy);
}

namespace AnimationSystemUtils {  // src: PDB 1.10.155

// Returns the rotational speed derived from the clip data at the given time.
void GetRotSpeedFromClipData(const ClipDataArray* arClipDataC, float afTime, NiPoint3* arOut)
{
    arOut->x = NiPoint3_ZERO;
    arOut->y = DAT_145c08da4;
    arOut->z = DAT_145c08da8;

    const float endTime = AnimationSystemUtils_GetAnimationEndTime(arClipDataC);
    if (endTime >= DAT_142d055a4) {
        if (afTime > endTime)
            afTime = endTime;
        else if (!(afTime >= DAT_142d055a4))
            afTime = DAT_142d055a4;

        const float elapsed = afTime - DAT_142d055a4;

        for (uint32_t i = 0; i < arClipDataC->size; ++i) {
            uint64_t slot = 32ULL * i;
            BoundAnimationData* pBound = *(BoundAnimationData**)((uint8_t*)arClipDataC->pBuffer + slot + 8);
            if (pBound == nullptr || *(uint64_t*)((uint8_t*)arClipDataC->pBuffer + slot) == 0)
                continue;

            NiQuaternion quatBefore;
            memcpy(&quatBefore.m_fW, &NiQuaternion_IDENTITY, 4);
            NiQuaternion quatAfter;
            memcpy(&quatAfter, &NiQuaternion_IDENTITY, sizeof(quatAfter));
            memcpy(&quatBefore.m_fX, &DAT_143848c04, 4);
            memcpy(&quatBefore.m_fY, &DAT_143848c08, 4);
            memcpy(&quatBefore.m_fZ, &DAT_143848c0c, 4);

            const float speed = *(const float*)((uint8_t*)arClipDataC->pBuffer + slot + 0x10);
            AnimationData* spAnimation = *(AnimationData**)((uint8_t*)arClipDataC->pBuffer + slot);
            float beforeTime = speed;
            if (speed > 0.0f)
                beforeTime = beforeTime * elapsed + spAnimation->startTime;
            else
                beforeTime = (beforeTime * elapsed + pBound->duration) - spAnimation->startTime;
            BoundAnimationData_GetRotationAtTime(pBound, beforeTime, &quatBefore);

            uint8_t* pBufferAfter = (uint8_t*)arClipDataC->pBuffer;
            const float speedAfter = *(const float*)&pBufferAfter[slot + 0x10];
            float afterTime = speedAfter;
            if (speedAfter > 0.0f)
                afterTime = afterTime * afTime + (*(AnimationData**)&pBufferAfter[slot])->startTime;
            else
                afterTime = (afterTime * afTime + (*(BoundAnimationData**)&pBufferAfter[slot + 8])->duration) - (*(AnimationData**)&pBufferAfter[slot])->startTime;
            BoundAnimationData_GetRotationAtTime(*(BoundAnimationData**)&pBufferAfter[slot + 8], afterTime, &quatAfter);

            NiQuaternion result;
            NiQuaternion* inverse = NiQuaternion_UnitInverse(&result, &quatBefore);

            NiQuaternion combined = quatAfter;
            NiQuaternion* rotated = NiQuaternion_op_multiply(&combined, inverse);

            NiQuaternion quatDiff;
            memcpy(&quatDiff.m_fW, &rotated->m_fW, 4);
            memcpy(&quatDiff.m_fX, &rotated->m_fX, 4);
            const unsigned quatY = *(const unsigned*)&rotated->m_fY;
            const unsigned quatZ = *(const unsigned*)&rotated->m_fZ;
            *(unsigned*)&quatDiff.m_fZ = quatZ;
            *(unsigned*)&quatDiff.m_fY = quatY;

            NiMatrix3 trans;
            NiQuaternion_ToRotation(&quatDiff, &trans);

            float fx = 0.0f;
            float fy = 0.0f;
            float fz = 0.0f;
            NiMatrix3_ToEulerAnglesZXY(&trans, &fz, &fx, &fy);

            NiPoint3 rotationSpeed;
            rotationSpeed.x = fx * 30.003f;
            rotationSpeed.y = fy * 30.003f;
            rotationSpeed.z = fz * 30.003f;
            *arOut = rotationSpeed;
        }
    }
}

}  // namespace AnimationSystemUtils
}   // namespace f4m_1408011d0

// @f4 0x140801940
// AnimationSystemUtils::CreateAnimationClipInfoFromStoredData   animationsystemutils.cpp:303
namespace f4m_140801950 {
uint64_t AnimationClipDataSingleton_GetClipInformation(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTArray_Add(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d0770;

uint8_t AnimationSystemUtils_CreateAnimationClipInfoFromStoredData(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = DAT_1458d0770;
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = AnimationClipDataSingleton_GetClipInformation(value1, arg1, arg2, arg3, reinterpret_cast<uintptr_t>(&localState1));
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value5 = localState1.value2;
        const uint64_t value6 = localState1.value1;
        BSTArray_Add(arg4, value6, value5);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140801950

// @f4 0x1408019a0
// AnimationSystemUtils::GetAnimationEndpoint   animationsystemutils.cpp:1593
namespace f4m_1408019b0 {
// A three component vector scaled in place.  src: reasoned name
struct Vec3 {
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

// The object the measurement is taken from.  src: reasoned name
struct MeasuredObject {
    unsigned char unknown00[0x18];
};

extern "C" float AnimationSystemUtils_GetAnimationEndTime(MeasuredObject* obj);
extern "C" bool AnimationSystemUtils_SumAnimationDataToTime(MeasuredObject* obj, float measured, Vec3* vector,
                              void* context);

// Measures the object, stores the result and scales the vector when the measurement
// succeeds.  src: reasoned name
bool ScaleByMeasurement(float scale, MeasuredObject* obj, Vec3* vector, void* context,
                        float* result)
{
    float measured = AnimationSystemUtils_GetAnimationEndTime(obj);
    *result = measured;
    if (AnimationSystemUtils_SumAnimationDataToTime(obj, measured, vector, context)) {
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
        return true;
    }
    return false;
}
}   // namespace f4m_1408019b0

// @f4 0x140801a30
// AnimationSystemUtils::GetAnimationEndpoint   animationsystemutils.cpp:1618
namespace f4m_140801a40 {
static const float sampleInterval = 0.03333f;
struct NiPoint3 {
  float x, y, z;
  void operator*=(float factor) {
    x *= factor;
    y *= factor;
    z *= factor;
  }
  void operator-=(const NiPoint3 &other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
  }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      const NiPoint4 &source = other.row[i];
      row[i] = source;
    }
    return *this;
  }
  NiMatrix3 NiMatrix3_TransposeTimes(const NiMatrix3 &) const;
  bool NiMatrix3_ToEulerAnglesZXY(float &, float &, float &) const;
  void angles(NiPoint3 &result) const {
    NiMatrix3_ToEulerAnglesZXY(result.z, result.x, result.y);
  }
};
struct NiQuaternion {
  float w, x, y, z;
  void NiQuaternion_ToRotation(NiMatrix3 &) const;
};
struct Movement;
extern float AnimationSystemUtils_GetAnimationEndTime(Movement *);
extern bool AnimationSystemUtils_SumAnimationDataToTime(Movement *, float, NiPoint3 &, NiQuaternion &);
bool AnimationSystemUtils_GetAnimationEndpoint(float scale, Movement *movement, NiPoint3 &end,
                   NiPoint3 &endAngles, float &duration,
                   NiPoint3 &startVelocity, NiPoint3 &endVelocity,
                   NiPoint3 &startSpin, NiPoint3 &endSpin) {
  NiQuaternion rotation;
  duration = AnimationSystemUtils_GetAnimationEndTime(movement);
  bool sampled = AnimationSystemUtils_SumAnimationDataToTime(movement, duration, end, rotation);
  if (sampled) {
    end *= scale;
    NiMatrix3 last;
    rotation.NiQuaternion_ToRotation(last);
    last.angles(endAngles);
    sampled = AnimationSystemUtils_SumAnimationDataToTime(movement, duration - sampleInterval, endVelocity,
                            rotation);
    if (sampled) {
      endVelocity *= scale;
      endVelocity -= end;
      endVelocity *= -1.0f / sampleInterval;
      NiMatrix3 previous;
      rotation.NiQuaternion_ToRotation(previous);
      previous = previous.NiMatrix3_TransposeTimes(last);
      previous.angles(endSpin);
      endSpin *= 1.0f / sampleInterval;
      sampled =
          AnimationSystemUtils_SumAnimationDataToTime(movement, sampleInterval, startVelocity, rotation);
      if (sampled) {
        startVelocity *= scale;
        startVelocity *= 1.0f / sampleInterval;
        NiMatrix3 first;
        rotation.NiQuaternion_ToRotation(first);
        first.angles(startSpin);
        startSpin *= 1.0f / sampleInterval;
      }
    }
  }
  return sampled;
}
}   // namespace f4m_140801a40

// @f4 0x140802080
// AnimationSystemUtils::GetContourInformation   animationsystemutils.cpp:883
namespace f4m_140802090 {
class IAnimationGraphManagerHolder
{
public:
    void** vtable;
};

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

class BSAnimationGraphManager;

struct ContourQueryParams
{
    bool* result;
    SubgraphIdentifier* identifier;
    BSFixedString* contourName;
};

struct VisithkbGraphFunctor
{
    ContourQueryParams* params;
    BSFixedString contourName;
    SubgraphIdentifier identifier;
};

struct RefCountedGraph
{
    void** vtable;
    long refCount;
};

typedef bool (*GetGraphFn)(IAnimationGraphManagerHolder* holder, BSAnimationGraphManager** manager);

void SubgraphIdentifier_ctor(SubgraphIdentifier* identifier);
void BSFixedString_ctor(BSFixedString* str);
void BSFixedString_dtor(BSFixedString* str);
void BSAnimationGraphManager_VisitActiveGraph(BSAnimationGraphManager* manager, VisithkbGraphFunctor* visitor);

class AnimationSystemUtils
{
public:
    static bool GetContourInformation(IAnimationGraphManagerHolder const& arHolderC,
                                      SubgraphIdentifier& arIdentifier,
                                      BSFixedString& arContourName);
};

// src: PC_PDB_2019 0x140802090
bool AnimationSystemUtils::GetContourInformation(IAnimationGraphManagerHolder const& arHolderC,
                                                 SubgraphIdentifier& arIdentifier,
                                                 BSFixedString& arContourName)
{
    bool bvalidContour = false;
    BSAnimationGraphManager* spmanager = 0;

    if (reinterpret_cast<GetGraphFn>(arHolderC.vtable[4])(const_cast<IAnimationGraphManagerHolder*>(&arHolderC), &spmanager))
    {
        VisithkbGraphFunctor myhkbVisitor;
        ContourQueryParams graphContourQuery;

        SubgraphIdentifier_ctor(&myhkbVisitor.identifier);
        BSFixedString_ctor(&myhkbVisitor.contourName);
        graphContourQuery.result = &bvalidContour;
        graphContourQuery.identifier = &arIdentifier;
        graphContourQuery.contourName = &arContourName;
        myhkbVisitor.params = &graphContourQuery;
        BSAnimationGraphManager_VisitActiveGraph(spmanager, &myhkbVisitor);
        BSFixedString_dtor(&myhkbVisitor.contourName);
    }

    RefCountedGraph* object = reinterpret_cast<RefCountedGraph*>(spmanager);
    bool result = bvalidContour;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        reinterpret_cast<void (*)(RefCountedGraph*, int)>(object->vtable[0])(object, 1);

    return result;
}
}   // namespace f4m_140802090

// @f4 0x140802250
// AnimationSystemUtils::GetProjectFromModel   animationsystemutils.cpp:917
namespace f4m_140802260 {
// A point in the lookup result.  src: reasoned name
struct Point {
    float x, y, z;
};

// The lookup result: a large record ending in a point at +0x108.
// src: reasoned name
struct LookupInfo {
    uint8_t pad000[0x108];
    Point   point;   // +0x108
};

// The asset lookup and the extension setter.  src: reasoned name
extern "C" bool FilePathUtilities_SplitExt(void* path, void* name, LookupInfo* out);
extern "C" void BSStringT_op_add(void* name, const char* extension);

// Finds the .hkx beside the requested asset.  src: reasoned name
bool AnimationSystemUtils_GetProjectFromModel(void* path, void* name)
{
    LookupInfo info;
    memset(&info.point, 0, sizeof(info.point));

    if (FilePathUtilities_SplitExt(path, name, &info))
    {
        BSStringT_op_add(name, ".hkx");
        return true;
    }

    return false;
}
}   // namespace f4m_140802260

// @f4 0x1408025d0
// AnimationSystemUtils::ActivateGamebryoSequence   animationsystemutils.cpp:991
namespace f4m_1408025e0 {
void* NiControllerManager_GetSequenceByName(void*, void*);
void* NiControllerManager_GetNiControllerManager();
uint8_t NiControllerSequence_Activate(void*, int, bool, float, float, int64_t, uint8_t);

bool AnimationSystemUtils_ActivateGamebryoSequence(void*, void* object)
{
    void* result = NiControllerManager_GetNiControllerManager();
    if (result != 0) {
        void* result2 = NiControllerManager_GetSequenceByName(result, object);
        if (result2 != 0) {
            if (NiControllerSequence_Activate(result2, 0, true, 1.0f, 0.0f, 0, 0) != 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1408025e0

// @f4 0x140802640
// AnimationSystemUtils::DoesControllerManagerHaveActiveSequences   animationsystemutils.cpp:1000
namespace f4m_140802650 {
// An entry of the searched array.  src: reasoned name
struct Entry {
    unsigned char pad00[0x68];  // 0x00
    uint32_t field68;           // 0x68
};

// The object holding the array of entries.  src: reasoned name
struct EntryHolder {
    unsigned char pad00[0x50];  // 0x50
    Entry** entries;            // 0x50
    unsigned char pad58[2];     // 0x58
    uint16_t count;             // 0x5a
};

extern "C" EntryHolder* NiControllerManager_GetNiControllerManager(void* arg);

// Checks whether any entry carries the wanted value.  src: reasoned name
bool AnimationSystemUtils_DoesControllerManagerHaveActiveSequences(void* arg)
{
    bool found = false;
    EntryHolder* holder = NiControllerManager_GetNiControllerManager(arg);
    if (holder != 0) {
        uint32_t count = holder->count;
        for (uint32_t i = 0; i < count && !found; ++i) {
            Entry* entry = holder->entries[i];
            found = entry != 0 && entry->field68 == 1;
        }
    }
    return found;
}
}   // namespace f4m_140802650

// @f4 0x1408026a0
// AnimationSystemUtils::SyncFromTargetFunctor::operator()   animationsystemutils.cpp:1553
namespace f4m_1408026b0 {
class VisitedItem6B0;
void BShkbAnimationGraph_SyncFromTargetImpl(VisitedItem6B0* item);  // visits the item

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitedAny6B0 {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the item when there is one and notes it;
// asks to continue.
uint32_t AnimationSystemUtils_SyncFromTargetFunctor_op_call(VisitedAny6B0* functor, VisitedItem6B0* const* item)
{
    if (*item) {
        BShkbAnimationGraph_SyncFromTargetImpl(*item);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408026b0

// @f4 0x1408026d0
// AnimationSystemUtils::GetAnimCharacterFunctor::operator()   animationsystemutils.cpp:1566
namespace f4m_1408026e0 {
// src: reasoned name. An owner with a member at +0x1c8 that callers take the address of.
struct MemberOwner1C8 {
    char unk000[0x1c8];
    char member[8];  // 1C8
};

// src: reasoned name (one instance of a getter template). Hands out the address of the member at +0x1c8; returns
// whether that address is null.
uint32_t AnimationSystemUtils_GetAnimCharacterFunctor_op_call(char** result, MemberOwner1C8* owner)
{
    char* member = owner->member;
    *result = member;
    return member == 0;
}
}   // namespace f4m_1408026e0

// @f4 0x1408026f0
// AnimationSystemUtils::GetMotionStateFunctor::operator()   animationsystemutils.cpp:1573
namespace f4m_140802700 {
class TestedItem700;
bool BShkbAnimationGraph_GetStateImpl(TestedItem700* item, void* argument);  // the test

// src: reasoned name. A functor holding the argument and the last answer.
struct TestFunctor700 {
    void* argument;  // 00
    bool result;     // 08
};

// src: reasoned name (one instance of a functor template). Tests the item with the stored argument when there is
// one and keeps the answer.
void AnimationSystemUtils_GetMotionStateFunctor_op_call(TestFunctor700* functor, TestedItem700* const* item)
{
    if (*item) {
        functor->result = BShkbAnimationGraph_GetStateImpl(*item, functor->argument);
    }
}
}   // namespace f4m_140802700

// @f4 0x140802720
// AnimationSystemUtils::GetNameFunctor::operator()   animationsystemutils.cpp:1580
namespace f4m_140802730 {
class NamedObject;

// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

const PooledStringHandle* BShkbAnimationGraph_GetProjectNameImpl(NamedObject* object);  // the object's name
void BSFixedString_op_assign(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's assignment

// src: reasoned name (one instance of a functor template). Copies the held object's name into the target string.
void AnimationSystemUtils_GetNameFunctor_op_call(PooledStringHandle** target, NamedObject** object)
{
    if (*object) {
        BSFixedString_op_assign(*target, BShkbAnimationGraph_GetProjectNameImpl(*object));
    }
}
}   // namespace f4m_140802730

// @f4 0x1408029e0
// AnimationSystemUtils::RetrieveBehaviorGraphDataFrom3D   animationsystemutils.cpp:1207
namespace f4m_1408029f0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_op_assign(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's assignment

// src: reasoned name. What the lookup finds: its name at +0x18.
struct NamedLookupEntry {
    char unk00[0x18];
    PooledStringHandle name;  // 18
};

struct LookupKey;
extern LookupKey BSBehaviorGraphExtraData_TagS;  // the key looked up

class NameTable;
NamedLookupEntry* NiObjectNET_GetExtraData(NameTable* table, LookupKey* key);  // finds the entry for the key

// src: reasoned name (the second parameter is unused). Copies the name found for the key into the result; false when
// there is none.
bool AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(NameTable* table, void* unused, PooledStringHandle* result)
{
    NamedLookupEntry* entry = NiObjectNET_GetExtraData(table, &BSBehaviorGraphExtraData_TagS);
    if (entry) {
        BSFixedString_op_assign(result, &entry->name);
        return true;
    }
    return false;
}
}   // namespace f4m_1408029f0

// @f4 0x140802aa0
// AnimationSystemUtils::QMotionDrivenEvent   animationsystemutils.cpp:1265
namespace f4m_140802ab0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

PooledStringHandle* BSFixedString_ctor_2(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_ctor_3(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's copy constructor
void BSFixedString_ctor(PooledStringHandle* string);                                  // BSFixedString's default constructor
void BSFixedString_dtor(PooledStringHandle* string);                                  // BSFixedString's destructor
int atexit_f(void (*function)());  // atexit
void QMotionDrivenEvent_2_destroy_motionDrivenEventSC();  // destroys the static entry at exit

// src: reasoned name. A named entry built once: a value, its name and a second name.
struct NamedStaticEntry {
    void* value;                // 00
    PooledStringHandle name;    // 08
    PooledStringHandle second;  // 10
};

extern NamedStaticEntry motionDrivenEventSC_f;  // the entry
extern uint32_t DAT_145a585b8;          // its construction guard (bit 0)

// src: reasoned name (a function-local static, written out with its guard). Builds the "StartMotionDriven" entry
// on the first call, arranges for its destruction at exit, and returns it.
NamedStaticEntry* AnimationSystemUtils_QMotionDrivenEvent()
{
    if (!(DAT_145a585b8 & 1)) {
        DAT_145a585b8 |= 1;
        PooledStringHandle name;
        const PooledStringHandle* built = BSFixedString_ctor_2(&name, "StartMotionDriven");
        motionDrivenEventSC_f.value = 0;
        BSFixedString_ctor_3(&motionDrivenEventSC_f.name, built);
        BSFixedString_ctor(&motionDrivenEventSC_f.second);
        BSFixedString_dtor(&name);
        atexit_f(QMotionDrivenEvent_2_destroy_motionDrivenEventSC);
    }
    return &motionDrivenEventSC_f;
}
}   // namespace f4m_140802ab0

// @f4 0x140802b20
// AnimationSystemUtils::QAnimationDrivenEvent   animationsystemutils.cpp:1272
namespace f4m_140802b30 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

PooledStringHandle* BSFixedString_ctor_2(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_ctor_3(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's copy constructor
void BSFixedString_ctor(PooledStringHandle* string);                                  // BSFixedString's default constructor
void BSFixedString_dtor(PooledStringHandle* string);                                  // BSFixedString's destructor
int atexit_f(void (*function)());  // atexit
void QAnimationDrivenEvent_2_destroy_animationDrivenEventSC();  // destroys the static entry at exit

// src: reasoned name. A named entry built once: a value, its name and a second name.
struct NamedStaticEntry {
    void* value;                // 00
    PooledStringHandle name;    // 08
    PooledStringHandle second;  // 10
};

extern NamedStaticEntry animationDrivenEventSC_f;  // the entry
extern uint32_t DAT_145a585d8;          // its construction guard (bit 0)

// src: reasoned name (a function-local static, written out with its guard). Builds the "StartAnimationDriven" entry
// on the first call, arranges for its destruction at exit, and returns it.
NamedStaticEntry* AnimationSystemUtils_QAnimationDrivenEvent()
{
    if (!(DAT_145a585d8 & 1)) {
        DAT_145a585d8 |= 1;
        PooledStringHandle name;
        const PooledStringHandle* built = BSFixedString_ctor_2(&name, "StartAnimationDriven");
        animationDrivenEventSC_f.value = 0;
        BSFixedString_ctor_3(&animationDrivenEventSC_f.name, built);
        BSFixedString_ctor(&animationDrivenEventSC_f.second);
        BSFixedString_dtor(&name);
        atexit_f(QAnimationDrivenEvent_2_destroy_animationDrivenEventSC);
    }
    return &animationDrivenEventSC_f;
}
}   // namespace f4m_140802b30

// @f4 0x140802ba0
// AnimationSystemUtils::QAllowRotationEvent   animationsystemutils.cpp:1279
namespace f4m_140802bb0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

PooledStringHandle* BSFixedString_ctor_2(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_ctor_3(PooledStringHandle* string, const PooledStringHandle* other);  // BSFixedString's copy constructor
void BSFixedString_ctor(PooledStringHandle* string);                                  // BSFixedString's default constructor
void BSFixedString_dtor(PooledStringHandle* string);                                  // BSFixedString's destructor
int atexit_f(void (*function)());  // atexit
void QAllowRotationEvent_2_destroy_allowRotationEventSC();  // destroys the static entry at exit

// src: reasoned name. A named entry built once: a value, its name and a second name.
struct NamedStaticEntry {
    void* value;                // 00
    PooledStringHandle name;    // 08
    PooledStringHandle second;  // 10
};

extern NamedStaticEntry allowRotationEventSC_f;  // the entry
extern uint32_t DAT_145a585f8;          // its construction guard (bit 0)

// src: reasoned name (a function-local static, written out with its guard). Builds the "StartAllowRotation" entry
// on the first call, arranges for its destruction at exit, and returns it.
NamedStaticEntry* AnimationSystemUtils_QAllowRotationEvent()
{
    if (!(DAT_145a585f8 & 1)) {
        DAT_145a585f8 |= 1;
        PooledStringHandle name;
        const PooledStringHandle* built = BSFixedString_ctor_2(&name, "StartAllowRotation");
        allowRotationEventSC_f.value = 0;
        BSFixedString_ctor_3(&allowRotationEventSC_f.name, built);
        BSFixedString_ctor(&allowRotationEventSC_f.second);
        BSFixedString_dtor(&name);
        atexit_f(QAllowRotationEvent_2_destroy_allowRotationEventSC);
    }
    return &allowRotationEventSC_f;
}
}   // namespace f4m_140802bb0

// @f4 0x140802c20
// AnimationSystemUtils::GetDefaultObjectForActionInitializeToBaseState   animationsystemutils.cpp:1286
namespace f4m_140802c30 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58128;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState()
{
    TESForm* form = DAT_145a58128;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802c30

// @f4 0x140802c40
// AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState   animationsystemutils.cpp:1292
namespace f4m_140802c50 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58160;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState()
{
    TESForm* form = DAT_145a58160;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802c50

// @f4 0x140802c60
// AnimationSystemUtils::GetDefaultObjectForActionInstantAttackReset   animationsystemutils.cpp:1298
namespace f4m_140802c70 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58320;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset()
{
    TESForm* form = DAT_145a58320;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802c70

// @f4 0x140802c80
// AnimationSystemUtils::GetDefaultObjectForActionIdleFlavor   animationsystemutils.cpp:1304
namespace f4m_140802c90 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58198;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionIdleFlavor()
{
    TESForm* form = DAT_145a58198;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802c90

// @f4 0x140802ca0
// AnimationSystemUtils::GetDefaultObjectForActionChangeAnimArchetype   animationsystemutils.cpp:1310
namespace f4m_140802cb0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a581d0;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype()
{
    TESForm* form = DAT_145a581d0;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802cb0

// @f4 0x140802cc0
// AnimationSystemUtils::GetDefaultObjectForActionChangeAnimFlavor   animationsystemutils.cpp:1316
namespace f4m_140802cd0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58208;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor()
{
    TESForm* form = DAT_145a58208;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802cd0

// @f4 0x140802ce0
// AnimationSystemUtils::GetDefaultObjectForActionEnterDialogueCameraState   animationsystemutils.cpp:1322
namespace f4m_140802cf0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58240;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionEnterDialogueCameraState()
{
    TESForm* form = DAT_145a58240;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802cf0

// @f4 0x140802d00
// AnimationSystemUtils::GetDefaultObjectForActionDeferredKill   animationsystemutils.cpp:1328
namespace f4m_140802d10 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58278;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionDeferredKill()
{
    TESForm* form = DAT_145a58278;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d10

// @f4 0x140802d20
// AnimationSystemUtils::GetDefaultObjectForUnconsciousStateStart   animationsystemutils.cpp:1334
namespace f4m_140802d30 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a582b0;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForUnconsciousStateStart()
{
    TESForm* form = DAT_145a582b0;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d30

// @f4 0x140802d40
// AnimationSystemUtils::GetDefaultObjectForUnconsciousStateEnd   animationsystemutils.cpp:1340
namespace f4m_140802d50 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a582e8;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForUnconsciousStateEnd()
{
    TESForm* form = DAT_145a582e8;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d50

// @f4 0x140802d60
// AnimationSystemUtils::GetDefaultObjectForActionPerkCannibal   animationsystemutils.cpp:1346
namespace f4m_140802d70 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58358;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal()
{
    TESForm* form = DAT_145a58358;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d70

// @f4 0x140802d80
// AnimationSystemUtils::GetDefaultObjectForActionPerkSandman   animationsystemutils.cpp:1352
namespace f4m_140802d90 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58390;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionPerkSandman()
{
    TESForm* form = DAT_145a58390;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802d90

// @f4 0x140802da0
// AnimationSystemUtils::GetDefaultObjectForActionFlinchStart   animationsystemutils.cpp:1358
namespace f4m_140802db0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a583c8;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionFlinchStart()
{
    TESForm* form = DAT_145a583c8;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802db0

// @f4 0x140802dc0
// AnimationSystemUtils::GetDefaultObjectForRobotModCameraSwitch   animationsystemutils.cpp:1363
namespace f4m_140802dd0 {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* DAT_145a58400;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForRobotModCameraSwitch()
{
    TESForm* form = DAT_145a58400;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace f4m_140802dd0

// @f4 0x140802de0
// AnimationSystemUtils::GetFemaleToMirrorFrontIdle   animationsystemutils.cpp:1369
namespace f4m_140802df0 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a58470;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetFemaleToMirrorFrontIdle()
{
    TESForm* form = DAT_145a58470;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802df0

// @f4 0x140802e00
// AnimationSystemUtils::GetMaleToMirrorFrontIdle   animationsystemutils.cpp:1375
namespace f4m_140802e10 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a58438;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetMaleToMirrorFrontIdle()
{
    TESForm* form = DAT_145a58438;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e10

// @f4 0x140802e20
// AnimationSystemUtils::GetFemaleFrontBodyMenuIdle   animationsystemutils.cpp:1381
namespace f4m_140802e30 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a584a8;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetFemaleFrontBodyMenuIdle()
{
    TESForm* form = DAT_145a584a8;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e30

// @f4 0x140802e40
// AnimationSystemUtils::GetMaleFrontBodyMenuIdle   animationsystemutils.cpp:1387
namespace f4m_140802e50 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a584e0;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetMaleFrontBodyMenuIdle()
{
    TESForm* form = DAT_145a584e0;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e50

// @f4 0x140802e60
// AnimationSystemUtils::GetSurgeryMenuBodyCamStartIdle   animationsystemutils.cpp:1393
namespace f4m_140802e70 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a58518;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetSurgeryMenuBodyCamStartIdle()
{
    TESForm* form = DAT_145a58518;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e70

// @f4 0x140802e80
// AnimationSystemUtils::GetSurgeryMenuBodyCamEndIdle   animationsystemutils.cpp:1399
namespace f4m_140802e90 {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* DAT_145a58550;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetSurgeryMenuBodyCamEndIdle()
{
    TESForm* form = DAT_145a58550;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace f4m_140802e90

// @f4 0x140803220
// AnimationSystemUtils::KillSDM   animationsystemutils.cpp:1461
namespace f4m_140803230 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    ~MemoryContext() throw() { etMemContextS = previous; }
};

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw();
};
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw();
    unsigned capacity;
};
template<class T, unsigned Count>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
    union {
        T* heap;
        unsigned char local[sizeof(T) * Count];
    };
    unsigned size;
    T* GetData() { return capacity >> 31 ? reinterpret_cast<T*>(local) : heap; }
public:
    void Free() {
        if (GetData()) {
            T* item = GetData();
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                item[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

struct RefCounted {
    virtual ~RefCounted();
    char pad[0x28];
    volatile long refCount;
};
struct Singleton {
    virtual ~Singleton();
};
class BGSAnimationSubGraphDataSingleton {
public:
    ~BGSAnimationSubGraphDataSingleton() throw();
};

extern RefCounted* DAT_145a58570;
extern char* DAT_1438ccfd0;
extern Singleton* DAT_1458d0770;
extern Singleton* DAT_1459d7608;
extern Singleton* DAT_145a58618;
extern Singleton* DAT_145a58620;
extern Singleton* DAT_145a58608;
extern void* IGamebryoSequenceGeneratorHolderSingleton_pInstance;
extern void* BSILimbIKModifierSingleton_pInstanceS;
extern void* IiStateTaggingListenerSingleton_pInstance;
extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;
extern BSTSmallArray<BSFixedString, 4> DAT_14374b468;

extern void BSResource_EntryBucketQueue_Process(void*, char**) throw();
extern void AnimationFileLookupSingleton_KillSDM() throw();  // AnimationFileLookupSingleton::KillSDM
extern void AnimationEventLookupSingleton_KillSDM() throw();  // AnimationEventLookupSingleton::KillSDM
extern void DynamicIdleDataSingleton_KillSDM() throw();  // DynamicIdleDataSingleton::KillSDM
extern void BGSFootIkRaycastInterfaceDB_KillSDM() throw();  // BGSFootIkRaycastInterfaceDB::KillSDM
extern void BSBehaviorGraphSwapSingleton_KillSDM() throw();  // BSBehaviorGraphSwapSingleton::KillSDM
extern void BSBehaviorGraphSwapUtils_KillSDM() throw();  // BSBehaviorGraphSwapUtils::KillSDM
extern void BSSubBehaviorGraphSingleton_KillSDM() throw();  // BSSubBehaviorGraphSingleton::KillSDM
extern void UniqueBehaviorServer_KillSDM() throw();  // UniqueBehaviorServer::KillSDM
extern void AnimationSpeedInformationSingleton_KillSDM() throw();  // AnimationSpeedInformationSingleton::KillSDM
extern void AnimationStanceDataSingleton_KillSDM() throw();  // AnimationStanceDataSingleton::KillSDM
extern void BSStateMachineCallbackSingleton_KillSDM() throw();  // BSStateMachineCallbackSingleton::KillSDM

template<class T> static inline void Kill(T*& p) throw() {
    if (p) {
        p->~T();
        p = 0;
    }
}

static inline void Release(RefCounted*& p) throw() {
    if (RefCounted* old = p) {
        p = 0;
        if (_InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
}

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x140803230
void KillSDM()
{
    MemoryContext context(0x73);
    Release(DAT_145a58570);
    char* base = DAT_1438ccfd0 + 0x100;
    char* cursor = base;
    for (int i = 0; i < 32; ++i)
        BSResource_EntryBucketQueue_Process(base + 0x22600, &cursor);
    {
        MemoryContext context(0x75);
        Kill(DAT_1458d0770);
        {
            MemoryContext context(0x76);
            AnimationFileLookupSingleton_KillSDM();
        }
        {
            MemoryContext context(0x77);
            Kill(DAT_1459d7608);
        }
        {
            MemoryContext context(0x78);
            AnimationEventLookupSingleton_KillSDM();
            DynamicIdleDataSingleton_KillSDM();
        }
    }
    IGamebryoSequenceGeneratorHolderSingleton_pInstance = 0;
    Kill(DAT_145a58618);
    BGSFootIkRaycastInterfaceDB_KillSDM();
    BSILimbIKModifierSingleton_pInstanceS = 0;
    Kill(DAT_145a58620);
    Kill(DAT_1458ced70);
    BSBehaviorGraphSwapSingleton_KillSDM();
    BSBehaviorGraphSwapUtils_KillSDM();
    BSSubBehaviorGraphSingleton_KillSDM();
    UniqueBehaviorServer_KillSDM();
    IiStateTaggingListenerSingleton_pInstance = 0;
    Kill(DAT_145a58608);
    AnimationSpeedInformationSingleton_KillSDM();
    AnimationStanceDataSingleton_KillSDM();
    BSStateMachineCallbackSingleton_KillSDM();
    DAT_14374b468.Free();
}
}
}   // namespace f4m_140803230

// @f4 0x140803430
// AnimationSystemUtils::PreloadAnimationData   animationsystemutils.cpp:1522
namespace f4m_140803440 {
class MemoryManager;
class TESObjectWEAP;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct SubgraphIdentifier;
struct BTreeNode {
  char pad00[0x30];
  BTreeNode *pChild;
  char pad38[0x30];
  unsigned int uiCount;
};
extern void BSTBTreePolicy_IterateNode(BTreeNode *apNode, void *apVisitor) throw();
extern void BSTBTreePolicy_dtor(void *self) throw();

template <class T> class BSTScrapSet : public BSTObjectArenaScrapAlloc {
public:
  BSTScrapSet() : pRoot(0), pExtra(0) {
    BTreeNode *pNode = static_cast<BTreeNode *>(Allocate(sizeof(BTreeNode) + 0x10));
    pNode->uiCount = 0;
    pNode->pChild = 0;
    pRoot = pNode;
  }
  ~BSTScrapSet() { BSTBTreePolicy_dtor(this); }
  template <class F> void ForEach(F &arFunctor) {
    struct Visitor {
      F *pFunctor;
    } visitor = {&arFunctor};
    if (pRoot)
      BSTBTreePolicy_IterateNode(pRoot, &visitor);
  }
  BTreeNode *pRoot;
  void *pExtra;
};

namespace WeaponUtils {
bool FindImportantWeaponSubgraphs(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA) throw();
bool FillWeaponAnimationTimes(TESObjectWEAP &arWeapon) throw();
}

class QueuedFile {
public:
  virtual ~QueuedFile();
  void QueueMe() throw();
  void DeleteThis() throw() { delete this; }
  char pad08[0x28];
  volatile long iRefCount;
  char pad34[0xac];
};
enum IO_TASK_PRIORITY {};
namespace BShkbHkxDB {
class QueuedHandles : public QueuedFile {
public:
  QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent) throw();
  void SetCallback(void *apArg, void (*apCallback)(void *)) throw();
  static void *operator new(size_t aSize) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
  }
  static void operator delete(void *);
};
}

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(T *apObject) throw() {
    if (apObject != pObject) {
      T *pOld = pObject;
      if (apObject)
        _InterlockedIncrement(&apObject->iRefCount);
      pObject = apObject;
      if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
        pOld->DeleteThis();
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  T *pObject;
};

extern BSTSmartPointer<BShkbHkxDB::QueuedHandles> DAT_145a58570;
extern void *DAT_1458d0770;
extern void QueuedTextDataCallback_f(void *);

template <class T> struct FormArrayT : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const {
    if (!size)
      return 0;
    return static_cast<T *>(data);
  }
  T *end() const {
    if (!size)
      return 0;
    return static_cast<T *>(data) + size;
  }
};
class TESDataHandler {
public:
  char pad000[0x470];
  FormArrayT<TESObjectWEAP *> weaponArray;
};
extern TESDataHandler *DAT_1458cf080;

struct QueueFunctor {
  bool *pbqueuedSomething;
};

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x140803440
void PreloadAnimationData() {
  bool bqueuedSomething = false;
  BSTScrapSet<SubgraphIdentifier> importantIdentifiersA;
  if (DAT_1458d0770 && WeaponUtils::FindImportantWeaponSubgraphs(importantIdentifiersA)) {
    DAT_145a58570 = new BShkbHkxDB::QueuedHandles(IO_TASK_PRIORITY(0), 0);
    DAT_145a58570->SetCallback(0, QueuedTextDataCallback_f);
    QueueFunctor functor = {&bqueuedSomething};
    importantIdentifiersA.ForEach(functor);
    if (bqueuedSomething)
      DAT_145a58570->QueueMe();
  }
  if (!bqueuedSomething) {
    FormArrayT<TESObjectWEAP *> &weapons = DAT_1458cf080->weaponArray;
    for (TESObjectWEAP **it = weapons.begin(), **end = weapons.end(); it != end; ++it) {
      if (*it)
        WeaponUtils::FillWeaponAnimationTimes(**it);
    }
  }
}
}
}   // namespace f4m_140803440

// @f4 0x1408035e0
// AnimationSystemUtils::ClearPreloadedAnimationData   animationsystemutils.cpp:1544
namespace f4m_1408035f0 {
// src: reasoned name. A counted object (count at +0x30, deleted through its virtual destructor at zero).
class CountedAt30_5F0 {
public:
    virtual ~CountedAt30_5F0();

    char unk08[0x28];  // 08
    long refCount;     // 30
};

extern CountedAt30_5F0* DAT_145a58570;  // the held object

// src: reasoned name (a global reset). Forgets the global object, drops its reference and deletes it at zero.
void AnimationSystemUtils_ClearPreloadedAnimationData()
{
    CountedAt30_5F0* held = DAT_145a58570;
    if (held) {
        DAT_145a58570 = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }
}
}   // namespace f4m_1408035f0

// @f4 0x140803610
// AnimationSystemUtils::IsFileInHkxDB   animationsystemutils.cpp:1670
namespace f4m_140803620 {
// src: PC_PDB_2019 0x140803620 (AnimationSystemUtils::IsFileInHkxDB, Shared/Animation/AnimationSystemUtils.cpp)

extern const char DAT_142c4bb83[];  // ""

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol<T, N>: the characters live inside the string)
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[N];  // 00
};

// src: PC_PDB_2019 (BSStringT<char,260,FixedLengthMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    bool Set(const char* apString, uint64_t auiMaxLen = 0);
    BSStringT& operator+=(const char* apString);

    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;        // 108
    uint16_t sLen;     // 110
    uint16_t sMaxLen;  // 112
};

// src: PC_PDB_2019 (BSStaticStringT<N>, 280 bytes)
template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arsName, BSStaticStringT<260>& arsExtension);
}

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID: file, extension and directory hashes)
    struct ID
    {
        ID(const char* apPath);

        uint32_t uiFile;  // 00
        uint32_t uiExt;   // 04
        uint32_t uiDir;   // 08
    };

    class IEntryDB
    {
    public:
        bool ExistsIn(const ID& arID) const;
    };
}

namespace BShkbHkxDBUtils
{
    const BSFixedString& QTXTExtension();
    const BSFixedString& QHKTExtension();
}

namespace BShkbHkxDB
{
    // src: PC_PDB_2019 (BShkbHkxDB::NameContext)
    struct NameContext
    {
        NameContext(const char* apName);

        char acBuffer[260];  // 000
        const char* pName;   // 108
    };
}

// BSResource::EntryDB<BShkbHkxDB::...>::pinstanceS
extern BSResource::IEntryDB* DAT_1438ccfd0;

namespace AnimationSystemUtils
{
    bool IsFileInHkxDB(const char* arFilenameA)
    {
        BSStaticStringT<260> file;
        BSStaticStringT<260> ext;
        FilePathUtilities::SplitExt(arFilenameA, file, ext);

        bool bResult;
        {
        BSStaticStringT<260> hkxFile;
        hkxFile.Set(file.c_str());
        hkxFile += BShkbHkxDBUtils::QTXTExtension().QString();
        BSResource::ID hkxID(hkxFile.c_str());
        BShkbHkxDB::NameContext hkxName(hkxFile.c_str());
        BSResource::ID hkxContextID(hkxName.pName);
        bResult = DAT_1438ccfd0->ExistsIn(hkxID) || DAT_1438ccfd0->ExistsIn(hkxContextID);
        }

        if (!bResult)

        {
        BSStaticStringT<260> hktFile;
        hktFile.Set(file.c_str());
        hktFile += BShkbHkxDBUtils::QHKTExtension().QString();
        BSResource::ID hktID(hktFile.c_str());
        BShkbHkxDB::NameContext hktName(hktFile.c_str());
        BSResource::ID hktContextID(hktName.pName);
        bResult = DAT_1438ccfd0->ExistsIn(hktID) || DAT_1438ccfd0->ExistsIn(hktContextID);
        }
        return bResult;
    }
}
}   // namespace f4m_140803620

// @f4 0x140803bd0
// AnimationSystemUtils::ReleaseSubGraph   animationsystemutils.cpp:1839
namespace f4m_140803be0 {
class ElementWalker;

// src: reasoned name. An element with a count at +0x18.
struct CountedElement {
    char unk00[0x18];
    uint32_t count;  // 18
};

// src: reasoned name. A functor holding the walker.
struct ElementWalkFunctor {
    ElementWalker* walker;  // 00
};

void BSAnimationGraphManager_ForEachAnimationGraph(ElementWalker* walker, CountedElement*** element);  // walks the element

// src: reasoned name (one instance of a functor template). Hands non-empty elements to the walker.
void AnimationSystemUtils_ReleaseSubGraph(ElementWalkFunctor* functor, CountedElement* element)
{
    if (element->count) {
        CountedElement* held = element;
        CountedElement** slot = &held;
        BSAnimationGraphManager_ForEachAnimationGraph(functor->walker, &slot);
    }
}
}   // namespace f4m_140803be0

// @f4 0x140804130
// <lambda_a3494641d781d85879e6d9d7ebb4b61d>::operator()   animationsystemutils.cpp:891
namespace f4m_140804140 {
class TrackedElement;

bool BShkbAnimationGraph_GetCurrentSpeedContourData(TrackedElement* element, void* first, void* second);  // the test run on the element

// src: reasoned name. The test's arguments and where its answer goes.
struct KindTestArguments {
    bool* answer;   // 00
    void* first;    // 08
    void* second;   // 10
};

// src: reasoned name (one instance of a visitor template). Runs the test on the element with the stored
// arguments, stores the answer and stops (returns 0).
uint32_t lambda_a3494641_op_call(KindTestArguments* arguments, TrackedElement* element)
{
    *arguments->answer = BShkbAnimationGraph_GetCurrentSpeedContourData(element, arguments->first, arguments->second);
    return 0;
}
}   // namespace f4m_140804140

// @f4 0x140804160
// `anonymous namespace'::QueuedTextDataCallback   animationsystemutils.cpp:1505
namespace f4m_140804170 {
struct Actor;
void WeaponUtils_FillWeaponAnimationTimes(Actor* actor);

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct ProcessLists {
    uint8_t unk000[0x470];
    Array<Actor*> actors;
};

extern ProcessLists* DAT_1458cf080;

// Updates every actor in the list.
void QueuedTextDataCallback_f() {
    Array<Actor*>& actors = DAT_1458cf080->actors;
    for (Array<Actor*>::It it = actors.begin(), last = actors.end(); it != last; ++it) {
        Actor* actor = *it;
        if (actor) {
            WeaponUtils_FillWeaponAnimationTimes(actor);
        }
    }
}
}   // namespace f4m_140804170

// @f4 0x1408041c0
// <lambda_c59736511afc4ba629ef532096e268be>::operator()   animationsystemutils.cpp:1512
namespace f4m_1408041d0 {
void WeaponUtils_FillWeaponAnimationTimes(void*, void*);

int lambda_c5973651_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        WeaponUtils_FillWeaponAnimationTimes(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_1408041d0

// @f4 0x1408041f0
// <lambda_c59736511afc4ba629ef532096e268be>::<helper_func_cdecl>   animationsystemutils.cpp:1516
namespace f4m_140804200 {
void WeaponUtils_FillWeaponAnimationTimes(void*);

int lambda_c5973651(void* apArg1)
{
    if (apArg1 != 0)
    {
        WeaponUtils_FillWeaponAnimationTimes(apArg1);
    }
    return 1;
}
}   // namespace f4m_140804200

// @f4 0x140804230
// <lambda_d21a29df3a464ef6b72f97bf0a16c29f>::operator()   animationsystemutils.cpp:1529
namespace f4m_140804240 {
struct Object_140804240;
struct Object2_140804240;

struct Object_140804240
{
    Object2_140804240* m0; // +0x0
};

struct Object2_140804240
{
    unsigned char m0; // +0x0
};

extern void* DAT_1458d0770;
extern void* DAT_145a58570;
unsigned char AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(void*, void*);
unsigned char AnimationClipDataSingleton_QueueSubgraphAndOffsetData(void*, void*, void*);

int lambda_d21a29df_op_call(Object_140804240* apArg1, void* apArg2)
{
    if ((AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(DAT_1458d0770, apArg2)) == 0)
    {
        int value;
        if ((AnimationClipDataSingleton_QueueSubgraphAndOffsetData(DAT_1458d0770, apArg2, DAT_145a58570)) == 0 && apArg1->m0->m0 == 0)
        {
            value = 0;
        }
        else
        {
            value = 1;
        }
        apArg1->m0->m0 = value;
    }
    return 1;
}
}   // namespace f4m_140804240

// @f4 0x1408042b0
// <lambda_468331011de6889661b164e97e1f0f75>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408042c0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_46833101_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408042c0

// @f4 0x140804330
// <lambda_d9f693eb62a67183db83e2219ab34177>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140804340 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_d9f693eb_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140804340

// @f4 0x1408043c0
// <lambda_f091e8c5ccc53ae0feae02101deb4bd9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408043d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f091e8c5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408043d0

// @f4 0x140804410
// <lambda_f091e8c5ccc53ae0feae02101deb4bd9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140804420 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f091e8c5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140804420

// @f4 0x140804490
// <lambda_016a79b42ed89794f6cd89b254b8b908>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408044a0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_016a79b4_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408044a0

// @f4 0x1408044b0
// <lambda_016a79b42ed89794f6cd89b254b8b908>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408044c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_016a79b4(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1408044c0

// @f4 0x1408044e0
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::Add<ClipGeneratorData const *,BoundAnimationData const *>   bstarray.inl:641
namespace f4m_1408044f0 {
class ClipGeneratorData;
class BoundAnimationData;

struct UtilsClipData_1408044f0
{
    UtilsClipData_1408044f0(const ClipGeneratorData* clip, const BoundAnimationData* anim)
        : clipData(clip), animData(anim), weight(1.0f), speed(1.0f), offset(0.0f) {}

    const ClipGeneratorData* clipData;      // 0x00
    const BoundAnimationData* animData;     // 0x08
    float weight;                           // 0x10
    float speed;                            // 0x14
    float offset;                           // 0x18
    uint32_t pad1c;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                             // 0x00
    UtilsClipData_1408044f0* data;          // 0x08
    uint32_t capacity;                      // 0x10
};

class ScrapArray_1408044f0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;                      // 0x18
};

uint32_t BSTArray_Add(ScrapArray_1408044f0* array, const ClipGeneratorData* clip, const BoundAnimationData* anim)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(UtilsClipData_1408044f0));
    if (index != 0xffffffff)
        new (array->data + index) UtilsClipData_1408044f0(clip, anim);
    return index;
}
}   // namespace f4m_1408044f0

// @f4 0x140804560
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::Add<ClipGeneratorData const *,BoundAnimationData const *,float,float,float>   bstarray.inl:677
namespace f4m_140804570 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	float f10;
	float f14;
	float f18;
	char pad1c[0x4];
};



unsigned int BSTArray_Add_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, float afArg3, float afArg4, float afArg5)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm28, v0, 0x20);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f10 = afArg3;
	v1->u0 = auiArg1;
	v1->u8 = auiArg2;
	v1->f14 = afArg4;
	v1->f18 = afArg5;
	}
	}
	return r0;
}
}   // namespace f4m_140804570

// @f4 0x140804600
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrap   bstbtree.h:359
namespace f4m_140804610 {
struct Node140804610 {
    uint8_t unk00[0x30];
    Node140804610* next;
};

struct Pool140804610 {
    void* allocator;
    uint32_t count;
    uint8_t unk0C[0x4];
    uint8_t table[0x8];
    Node140804610* head;
};

void BSTBTreePolicy_ClearNode(Pool140804610* pool, void* table, void* key, bool freeNodes);
void BSTObjectArenaScrapAlloc_Deallocate(Pool140804610* pool, Node140804610* node);

// Clears the pool; with freeNodes set, every node in its list is released too.
void BSTBTreePolicy_ClearEachImpl(Pool140804610* pool, void* key, bool freeNodes)
{
    BSTBTreePolicy_ClearNode(pool, pool->table, key, freeNodes);
    if (freeNodes) {
        Node140804610* node = pool->head;
        while (node) {
            Node140804610* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(pool, current);
        }
    }
    pool->count = 0;
}
}   // namespace f4m_140804610

// @f4 0x140804660
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<   bstbtree.h:1145
namespace f4m_140804670 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_140804670

// @f4 0x140804740
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<32> >::ConstructItems<BSFixedString const &>   bstarray.inl:1352
namespace f4m_140804750 {
void BSFixedString_ctor_3(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_3(current, argument);
        ++current;
    }
}
}   // namespace f4m_140804750

// @f4 0x140804840
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::ForEach<<lambda_9f7e6d3f672272d442a96297fbb08947> >   bstarray.h:700
namespace f4m_140804850 {
// src: reasoned name. One 0x20-byte entry of the walked array.
struct WalkedEntry20 {
    char bytes[0x20];
};

// src: reasoned name. The visitor each entry is handed to; it returns 1 to go on.
class EntryWalker20 {
public:
    uint32_t lambda_9f7e6d3f_op_call(WalkedEntry20* entry);
};

// src: reasoned name. A scrap-allocator array of 0x20-byte entries (block at +8, count at +0x18).
struct WalkedEntryArray20 {
    void* heap;              // 00
    WalkedEntry20* entries;  // 08
    uint32_t capacity;       // 10
    uint32_t pad14;          // 14
    uint32_t count;          // 18
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each entry to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach(WalkedEntryArray20* array, EntryWalker20* walker)
{
    WalkedEntry20* end = 0;
    WalkedEntry20* it = 0;
    if (array->count) {
        it = array->entries;
        end = it + array->count;
    }
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->lambda_9f7e6d3f_op_call(it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140804850

// @f4 0x1408048b0
// BSTScrapSet<SubgraphIdentifier>::ForEach<<lambda_d21a29df3a464ef6b72f97bf0a16c29f> >   bstscrapset.h:82
namespace f4m_1408048c0 {
extern "C" {
    void BSTBTreePolicy_IterateNode(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_ForEach(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_1408048c0

// @f4 0x1408048f0
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubBehaviorLoadedQueryFunctor> >   bsanimationgraphmanager.h:157
namespace f4m_140804900 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorLoadedQueryFunctor_op_call(void* visitor, void* element);

struct ContextSave_FUN_140804900
{
    explicit ContextSave_FUN_140804900(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140804900
{
    explicit LockGuard_FUN_140804900(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140804900
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_2(Owner_FUN_140804900* owner, void** visitor)
{
    ContextSave_FUN_140804900 save(0x73);
    LockGuard_FUN_140804900 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorLoadedQueryFunctor_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140804900

// @f4 0x140804a10
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubBehaviorReleaseFunctor> >   bsanimationgraphmanager.h:157
namespace f4m_140804a20 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorReleaseFunctor_op_call(void* visitor, void* element);

struct ContextSave_FUN_140804a20
{
    explicit ContextSave_FUN_140804a20(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140804a20
{
    explicit LockGuard_FUN_140804a20(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140804a20
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph(Owner_FUN_140804a20* owner, void** visitor)
{
    ContextSave_FUN_140804a20 save(0x73);
    LockGuard_FUN_140804a20 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorReleaseFunctor_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140804a20

// @f4 0x140804b30
// TESDataHandler::ForEachFormOfType<<lambda_c59736511afc4ba629ef532096e268be> >   tesdatahandler.h:413
namespace f4m_140804b40 {
class TESForm;

void WeaponUtils_FillWeaponAnimationTimes(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType(int32_t formType);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::TESDataHandler_ForEachFormOfType(int32_t formType)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form) {
            WeaponUtils_FillWeaponAnimationTimes(form);
        }
    }
}
}   // namespace f4m_140804b40

// @f4 0x140804bc0
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<SubgraphIdentifier>::SetForEachConstShimFunctor<<la   bstbtree.h:1018
namespace f4m_140804bd0 {
struct FormKey
{
    uint64_t value;
};

struct Database;
struct Filter;

// Node of an order-7 search tree: up to six keys and seven children.
struct TreeNode
{
    FormKey keys[6];
    TreeNode* children[7];  // 0x30
    uint32_t count;         // 0x68
};

// Shared state of a visit: the flag that is raised when any key matches.
struct MatchState
{
    bool* matched;
};

// What the tree walk applies to every key.
struct KeyVisitor
{
    MatchState* state;
};

extern Database* DAT_1458d0770;
extern Filter* DAT_145a58570;

bool AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(Database* database, FormKey* key);
bool AnimationClipDataSingleton_QueueSubgraphAndOffsetData(Database* database, FormKey* key, Filter* filter);

// Walks the subtree in key order; each key that the database does not skip raises the flag when it passes the filter.
// Returns 1 to continue, or the first other value a subtree returned.
int BSTBTreePolicy_IterateNode(TreeNode* node, KeyVisitor* visitor)
{
    uint32_t count = node->count;
    if (count)
    {
        TreeNode** child = node->children;
        FormKey* key = node->keys;
        do
        {
            if (*child)
            {
                int result = BSTBTreePolicy_IterateNode(*child, visitor);
                if (result != 1)
                    return result;
            }
            MatchState* state = visitor->state;
            if (!AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(DAT_1458d0770, key))
                *state->matched = AnimationClipDataSingleton_QueueSubgraphAndOffsetData(DAT_1458d0770, key, DAT_145a58570) || *state->matched;
            ++child;
            ++key;
        } while (--count);
        int result = 1;
        if (*child)
            result = BSTBTreePolicy_IterateNode(*child, visitor);
        return result;
    }
    return 1;
}
}   // namespace f4m_140804bd0

// @f4 0x140804ca0
// BSResource::EntryBucketQueue<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,32>::Process<<lambda_16c84ab0e5b58   bsresourceentryqueue.h:275
namespace f4m_140804cb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry(sink->target, node, index);
    }
}
}   // namespace f4m_140804cb0

// @f4 0x140805090
// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16> >::BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:102
namespace f4m_1408050a0 {
extern uint8_t DAT_142c496c8;
extern unsigned char DAT_142c52e70[];

void BSTArrayBase_ctor(void*);
bool BSTArrayBase_InitialReserve(void*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
uint32_t BSTArrayBase_AddUninitialized(void*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    BSTArrayBase m18;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    uint32_t m18;
};

struct FunctorStorage
{
    void* vtable;
    Object* allocator;
};

Object* BSTArray_ctor(Object* aCopy, Object2* aOther)
{
    FunctorStorage functor;
    aCopy->m0 = 0x80000000;
    BSTArrayBase_ctor(&aCopy->m18);
    functor.vtable = DAT_142c52e70;
    functor.allocator = aCopy;
    BSTArrayBase_InitialReserve(&aCopy->m18, *(BSTArrayBase::IAllocatorFunctor*)&functor, aOther->m18, 8);

    uint32_t count = aOther->m18;
    void* first;
    if (count == 0)
        first = 0;
    else if ((aOther->m0 & 0x80000000) != 0)
        first = (uint8_t*)aOther + 8;
    else
        first = *(void**)((uint8_t*)aOther + 8);

    void* last = 0;
    if (count != 0)
    {
        void* src;
        if ((aOther->m0 & 0x80000000) != 0)
            src = (uint8_t*)aOther + 8;
        else
            src = *(void**)((uint8_t*)aOther + 8);
        last = (uint8_t*)src + (uint64_t)count * 8;
    }

    if (first != last)
    {
        void* cur = first;
        do
        {
            uint32_t newCount = aCopy->m0 & 0x7fffffff;
            functor.vtable = DAT_142c52e70;
            functor.allocator = aCopy;
            uint32_t index = BSTArrayBase_AddUninitialized(&aCopy->m18, *(BSTArrayBase::IAllocatorFunctor*)&functor, newCount, 8);
            functor.vtable = &DAT_142c496c8;
            if (index != 0xffffffff)
            {
                void* destBase;
                if ((aCopy->m0 & 0x80000000) != 0)
                    destBase = (uint8_t*)aCopy + 8;
                else
                    destBase = *(void**)((uint8_t*)aCopy + 8);
                void* dest = (uint8_t*)destBase + (uint64_t)index * 8;
                if (dest != 0)
                    *(void**)dest = *(void**)cur;
            }
            cur = (uint8_t*)cur + 8;
        } while (cur != last);
    }
    return aCopy;
}
}   // namespace f4m_1408050a0

// @f4 0x1408051b0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<32> >::BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:43
namespace f4m_1408051c0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_1408051c0

// @f4 0x1408051e0
// BSTBTree<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::E   bstbtree.h:1212
namespace f4m_1408051f0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1408051f0

// @f4 0x140805230
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphId   bstbtree.h:212
namespace f4m_140805240 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140805240

// @f4 0x140805280
// BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier,SubgraphIdentifier,BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::B   bsthashmap.h:151
namespace f4m_140805290 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140805290

// @f4 0x1408052d0
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1408052e0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1408052e0

// @f4 0x140805310
// BSTScrapSet<SubgraphIdentifier>::BSTScrapSet<SubgraphIdentifier>   bstscrapset.h:48
namespace f4m_140805320 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140805320

// @f4 0x140805360
// BSTSmallArray<SubgraphHandle,2>::BSTSmallArray<SubgraphHandle,2>   bstsmallarray.inl:165
namespace f4m_140805370 {
void BSTArray_ctor(void* apThis);

void* BSTSmallArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140805370

// @f4 0x140805380
// BSTSmallArray<BSFixedString,4>::BSTSmallArray<BSFixedString,4>   bstsmallarray.inl:129
namespace f4m_140805390 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140805390

// @f4 0x1408054a0
// `anonymous namespace'::SubBehaviorLoadedQueryFunctor::SubBehaviorLoadedQueryFunctor   animationsystemutils.cpp:1749
namespace f4m_1408054b0 {
// src: reasoned name. A named value: the name part, then an optional 32-bit value (+0x20, flag +0x24).
struct NamedOptionalValue_20 {
    char name[0x20];   // 00
    uint32_t value;    // 20
    bool present;      // 24
};

void BSTArray_ctor(void* name, const void* source);  // builds the name part

// src: reasoned name (a constructor, written out). Builds the name and takes the value; returns the object.
NamedOptionalValue_20* SubBehaviorLoadedQueryFunctor_ctor(NamedOptionalValue_20* object, const void* source, const uint32_t* value)
{
    BSTArray_ctor(object->name, source);
    uint32_t taken = *value;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace f4m_1408054b0

// @f4 0x1408054f0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<32> >::~BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:155
namespace f4m_140805500 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct _140805500_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_140805500 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[32];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140805500();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140805500::Clear_140805500() {
    if (Data()) {
        uint32_t n = size;
        _140805500_Elem* p = (_140805500_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_140805500

// @f4 0x140805580
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphI   bstbtree.h:237
namespace f4m_140805590 {
struct Node_140805590 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_140805590* next;
    };
    uint32_t count;
};

struct Tree_140805590;
extern "C" void BSTBTreePolicy_ClearNode(Tree_140805590* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_140805590* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_140805590* self);

struct Tree_140805590 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140805590* root;
    Node_140805590* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_140805590::BSTBTreePolicy_dtor() {
    Node_140805590* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140805590* cur = freeList; cur != nullptr; ) {
        Node_140805590* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140805590

// @f4 0x140805650
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140805660 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr_140805660 {
    void* data;
    ~FixedStr_140805660() {
        BSFixedString_dtor(this);
    }
};

struct Item_140805660 {
    uint64_t unk00;
    FixedStr_140805660 str1;
    FixedStr_140805660 str2;
    uint8_t unk18[0x18];
};

struct Page_140805660 {
    Item_140805660 items[32];
    Page_140805660* next;
};

struct ChunkQueue_140805660 {
    uint64_t unk00;
    Page_140805660* head;
    Page_140805660** tailNext;
    Page_140805660* tail;
    Page_140805660* freeList;
    Item_140805660* headPtr;
    Item_140805660* curItem;
    uint32_t count;

    void PopFrontPage(Page_140805660* cur, Page_140805660* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_140805660();
};

// Destroys remaining dual-string items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_140805660::~ChunkQueue_140805660() {
    while (count != 0) {
        curItem->~Item_140805660();
        Page_140805660* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140805660* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140805660

// @f4 0x1408057b0
// `anonymous namespace'::SubBehaviorLoadedQueryFunctor::~SubBehaviorLoadedQueryFunctor
namespace f4m_1408057c0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x10 bytes inline (count after the inline space).
struct SmallArrayNoDtor10 : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void SubBehaviorLoadedQueryFunctor_dtor(SmallArrayNoDtor10* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_1408057c0

// @f4 0x1408057f0
// AnimationGraphData::WeightedClipData::~WeightedClipData
namespace f4m_140805800 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void BSFixedString_dtor(RefSlot* slot);

// Releases both held references, the second one in tail position.
void AnimationGraphData_WeightedClipData_dtor(RefSlotHolder* self)
{
    BSFixedString_dtor(&self->second);
    return BSFixedString_dtor(&self->first);
}
}   // namespace f4m_140805800

// @f4 0x1408058a0
// NiQuaternion::operator*   niquaternion.inl:38
namespace f4m_1408058b0 {
extern "C" void* NiQuaternion_op_multiply(void*, const void*);

struct NiQuaternion
{
    int m_fW;
    int m_fX;
    int m_fY;
    int m_fZ;

    NiQuaternion NiQuaternion_op_times(const NiQuaternion& q) const;
};

NiQuaternion NiQuaternion::NiQuaternion_op_times(const NiQuaternion& q) const
{
    NiQuaternion qtemp;
    qtemp.m_fW = m_fW;
    qtemp.m_fX = m_fX;
    qtemp.m_fY = m_fY;
    qtemp.m_fZ = m_fZ;
    return *(NiQuaternion*)NiQuaternion_op_multiply(&qtemp, &q);
}
}   // namespace f4m_1408058b0

// @f4 0x140805950
// BSTScrapSet<SubgraphIdentifier>::SetForEachConstShimFunctor<<lambda_d21a29df3a464ef6b72f97bf0a16c29f> >::operator()   bstscrapset.h:125
namespace f4m_140805960 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern void* DAT_1458d0770;
extern void* DAT_145a58570;
unsigned char AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(void*, void*);
unsigned char AnimationClipDataSingleton_QueueSubgraphAndOffsetData(void*, void*, void*);

// src: PC_PDB_2019 names this the operator() of BSTScrapSet<SubgraphIdentifier>::SetForEachConstShimFunctor for a
// lambda, which has no name a source can spell, so the placeholder stays
int BSTScrapSet_SetForEachConstShimFunctor_op_call(Object* apArg1, void* apArg2)
{
    Object2* value = apArg1->m0;
    if ((AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(DAT_1458d0770, apArg2)) == 0)
    {
        int value2;
        if ((AnimationClipDataSingleton_QueueSubgraphAndOffsetData(DAT_1458d0770, apArg2, DAT_145a58570)) == 0 && value->m0->m0 == 0)
        {
            value2 = 0;
        }
        else
        {
            value2 = 1;
        }
        value->m0->m0 = value2;
    }
    return 1;
}
}   // namespace f4m_140805960

// @f4 0x1408059b0
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::GetSyncInfoFunctor>::operator()   animationsystemutils_visitor.h:38
namespace f4m_1408059c0 {
extern unsigned __int64 BShkbAnimationGraph_GraphTypeName;

struct SyncInfo_1408059c0
{
    char pad00[0x40];
    float fCurrentTime;
    float fTimeMultiplier;
    float fDuration;
};
struct GetSyncInfoFunctor_1408059c0 { SyncInfo_1408059c0* SyncInfo; };
struct ProjectDBData_1408059c0
{
    char pad00[0xd8];
    char EventNamesA;
};
struct AnimationGraph_1408059c0
{
    char pad00[0x1c8];
    char CharacterInstance;
    char pad01[0x370 - 0x1c8 - 1];
    ProjectDBData_1408059c0* pProjectDBData;
};
struct SmartPointer_1408059c0 { AnimationGraph_1408059c0* pPtr; };
struct Visitor_1408059c0 { GetSyncInfoFunctor_1408059c0* rFunctor; };

extern "C" unsigned __int64* BShkbAnimationGraph_GetGraphTypeImpl(AnimationGraph_1408059c0* graph);
extern "C" void BShkbUtils_GetActiveSyncInfo(char* characterInstance, char* eventNames, float* currentTime, float* timeMultiplier, float* duration, void* syncInfo);

int AnimationSystemUtils_VisithkbGraphFunctor_op_call(Visitor_1408059c0* visitor, SmartPointer_1408059c0* aspGraph)
{
    int result = 1;
    if (aspGraph->pPtr != 0)
    {
        unsigned __int64* typeInfo = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph->pPtr);
        unsigned __int64 expectedType = BShkbAnimationGraph_GraphTypeName;
        if (*typeInfo == expectedType)
        {
            ProjectDBData_1408059c0* projectDBData = aspGraph->pPtr->pProjectDBData;
            GetSyncInfoFunctor_1408059c0* functor = visitor->rFunctor;
            if (projectDBData != 0 && &projectDBData->EventNamesA != 0)
            {
                BShkbUtils_GetActiveSyncInfo(&aspGraph->pPtr->CharacterInstance,
                              &projectDBData->EventNamesA,
                              &functor->SyncInfo->fCurrentTime,
                              &functor->SyncInfo->fTimeMultiplier,
                              &functor->SyncInfo->fDuration,
                              functor->SyncInfo);
            }
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1408059c0

// @f4 0x140805a40
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::GraphInTransitionFunctor>::operator()   animationsystemutils_visitor.h:38
namespace f4m_140805a50 {
enum ForEachResult_140805a50
{
    FOREACH_STOP = 0,
    FOREACH_CONTINUE = 1
};

class hkbCharacter
{
public:
    char data[8];
};

namespace BShkbUtils
{
    bool IsGraphInTransition(const hkbCharacter& arCharacter);
}

struct HkClassInfo_140805a50
{
    void* type;
};

class BShkbAnimationGraph
{
public:
    char pad000[0x1c8];
    hkbCharacter characterInstance;     // 0x1c8
};

extern void* BShkbAnimationGraph_GraphTypeName;
HkClassInfo_140805a50* BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* apGraph);

struct BSTSmartPointer_BShkbAnimationGraph
{
    BShkbAnimationGraph* pPtr;
};

struct GraphInTransitionFunctor_140805a50
{
    bool bInTransition;
    void operator()(const BShkbAnimationGraph& arGraph)
    {
        bInTransition = bInTransition || BShkbUtils::IsGraphInTransition(arGraph.characterInstance);
    }
};

struct VisithkbGraphFunctor_140805a50
{
    GraphInTransitionFunctor_140805a50& rFunctor;

    ForEachResult_140805a50 AnimationSystemUtils_VisithkbGraphFunctor_op_call_2(const BSTSmartPointer_BShkbAnimationGraph& aspGraph) const;
};

// src: PC_PDB_2019 0x140805a50 (AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::GraphInTransitionFunctor>::operator())
ForEachResult_140805a50 VisithkbGraphFunctor_140805a50::AnimationSystemUtils_VisithkbGraphFunctor_op_call_2(const BSTSmartPointer_BShkbAnimationGraph& aspGraph) const
{
    if (aspGraph.pPtr && BShkbAnimationGraph_GetGraphTypeImpl(aspGraph.pPtr)->type == BShkbAnimationGraph_GraphTypeName)
        rFunctor(*aspGraph.pPtr);
    return FOREACH_CONTINUE;
}
}   // namespace f4m_140805a50

// @f4 0x140805ab0
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubBehaviorLoadedQueryFunctor>::operator()   animationsystemutils_visitor.h:28
namespace f4m_140805ac0 {
struct UnkTyped_140805ac0
{
    void* type;  // 00
};

struct UnkOwner_140805ac0
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140805ac0* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorLoadedQueryFunctor_op_call(void* handler, void* object, UnkTyped_140805ac0* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_3(UnkOwner_140805ac0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140805ac0* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorLoadedQueryFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140805ac0

// @f4 0x140805b10
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubBehaviorReleaseFunctor>::operator()   animationsystemutils_visitor.h:28
namespace f4m_140805b20 {
struct UnkTyped_140805b20
{
    void* type;  // 00
};

struct UnkOwner_140805b20
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140805b20* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorReleaseFunctor_op_call(void* handler, void* object, UnkTyped_140805b20* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_4(UnkOwner_140805b20* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140805b20* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorReleaseFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140805b20

// @f4 0x140805b70
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::WillEventChangeStateFunctor>::operator()   animationsystemutils_visitor.h:38
namespace f4m_140805b80 {
extern "C" void** BShkbAnimationGraph_GetGraphTypeImpl(void* object);
extern "C" bool BShkbUtils_WillEventChangeState(void* map, void* key, void* value);
extern "C" void* BShkbAnimationGraph_GraphTypeName;

struct Target
{
    uint8_t m_auGap000[0x1c8];
    uint8_t m_kMap1c8[1];     // 0x1c8
    uint8_t m_auGap1c9[0x1a7];
    void* m_pField370;        // 0x370
};

struct Owner
{
    void* m_pKey;       // 0x00
    uint8_t* m_pFlag;   // 0x08
};

struct Self
{
    Owner* m_pOwner;  // 0x00
};

int AnimationSystemUtils_VisithkbGraphFunctor_op_call_5(Self* self, Target** arg)
{
    int result = 1;
    Target* target = *arg;
    if (target)
    {
        if (*(void**)BShkbAnimationGraph_GetGraphTypeImpl(target) == BShkbAnimationGraph_GraphTypeName)
        {
            Target* target2 = *arg;
            Owner* owner = self->m_pOwner;
            void* field = target2->m_pField370;
            if (field)
            {
                void* sub = (uint8_t*)field + 0xa8;
                if (sub)
                {
                    int result = BShkbUtils_WillEventChangeState(target2->m_kMap1c8, sub, owner->m_pKey);
                    *owner->m_pFlag = result;
                }
            }
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_140805b80

// @f4 0x140805bf0
// AnimationSystemUtils::VisithkbGraphFunctor<<lambda_a3494641d781d85879e6d9d7ebb4b61d> >::operator()   animationsystemutils_visitor.h:38
namespace f4m_140805c00 {
// src: reasoned name unknown; kept as the placeholder.

struct Captures140805c00 {
    uint8_t* result;
    void* arg1;
    void* arg2;
};

struct Visitor140805c00 {
    Captures140805c00* captures;
    uint32_t AnimationSystemUtils_VisithkbGraphFunctor_op_call_6(void** item);
};

void** BShkbAnimationGraph_GetGraphTypeImpl(void* obj);
bool BShkbAnimationGraph_GetCurrentSpeedContourData(void* obj, void* arg1, void* arg2);
extern void* BShkbAnimationGraph_GraphTypeName;

// Visits one item: when its kind record matches the global kind, stores the
// query result and stops (returns 0); otherwise continues (returns 1).
uint32_t Visitor140805c00::AnimationSystemUtils_VisithkbGraphFunctor_op_call_6(void** item)
{
    uint32_t keepGoing = 1;
    if (*item) {
        void** kind = BShkbAnimationGraph_GetGraphTypeImpl(*item);
        if (*kind == BShkbAnimationGraph_GraphTypeName) {
            Captures140805c00* c = captures;
            uint32_t found = BShkbAnimationGraph_GetCurrentSpeedContourData(*item, c->arg1, c->arg2);
            *c->result = (uint8_t)found;
            keepGoing = 0;
        }
    }
    return keepGoing;
}
}   // namespace f4m_140805c00

// @f4 0x140805c60
// `anonymous namespace'::GetSyncInfoFunctor::operator()   animationsystemutils.cpp:793
namespace f4m_140805c70 {
uint64_t BShkbUtils_GetActiveSyncInfo(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t GetSyncInfoFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x370);
    if (value1 == 0) {
        return 0;
    }
    if (value1 + 0xd8 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BShkbUtils_GetActiveSyncInfo(arg2 + 0x1c8, value1 + 0xd8, value2 + 0x40, value2 + 0x44, value2 + 0x48, value2);
    return 0;
}
}   // namespace f4m_140805c70

// @f4 0x140805cb0
// `anonymous namespace'::GraphInTransitionFunctor::operator()   animationsystemutils.cpp:1238
namespace f4m_140805cc0 {
// src: reasoned name. An element whose part at +0x1c8 is tested.
struct TestedPartOwner {
    char unk000[0x1c8];
    char part[8];  // 1C8
};

bool BShkbUtils_IsGraphInTransition(void* part);  // the test

// src: reasoned name. A visitor remembering whether any element passed.
struct AnyPartVisitor {
    bool any;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether any element's part passes the test;
// always asks for the next one.
uint32_t GraphInTransitionFunctor_op_call(AnyPartVisitor* visitor, TestedPartOwner* element)
{
    visitor->any = visitor->any || BShkbUtils_IsGraphInTransition(element->part);
    return 1;
}
}   // namespace f4m_140805cc0

// @f4 0x140805d00
// `anonymous namespace'::SubBehaviorLoadedQueryFunctor::operator()   animationsystemutils.cpp:1755
namespace f4m_140805d10 {
struct SmallArr_140805d10 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        uint64_t* heap;
        uint64_t local[2];
    };
    BSTArrayBase base;
    uint32_t unk1C;
    uint32_t unk20;
    uint8_t flag24;
};

extern void* DAT_145a58600;
extern int32_t BSBehaviorGraphSwapSingleton_IsSubGraphLoaded(void* mgr, void* arg2, uint64_t* elem, uint32_t* p20);

uint32_t SubBehaviorLoadedQueryFunctor_op_call(SmallArr_140805d10* arr, void* arg2) {
    bool done = false;
    for (uint32_t i = 0; i < arr->base.size && !done; ++i) {
        uint64_t* d = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        int32_t res = BSBehaviorGraphSwapSingleton_IsSubGraphLoaded(DAT_145a58600, arg2, &d[i], &arr->unk20);
        done = (res != 0);
        if (res == 2) {
            uint32_t size = arr->base.size;
            uint32_t count = 1;
            uint32_t rem = size - i - 1;
            if (rem < count) {
                count = rem;
            }
            uint32_t src = size - count;
            uint64_t* d2 = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
            arr->base.MoveItems(d2, i, src, count, sizeof(uint64_t));
            arr->base.size--;
        } else if (res == 1) {
            arr->flag24 = 0;
        }
    }
    return arr->flag24 != 0;
}
}   // namespace f4m_140805d10

// @f4 0x140805e00
// `anonymous namespace'::SubBehaviorReleaseFunctor::operator()   animationsystemutils.cpp:1815
namespace f4m_140805e10 {
// src: PC_PDB_2019 0x140805e10

namespace BSContainer {
enum ForEachResult {
    kContinue = 1,
    kStop = 0
};
}

class BShkbAnimationGraph;

struct SubgraphIdentifier {
    void* pData;
};

struct SubgraphHandle {
    void* pData;
};

extern "C" void SubgraphIdentifier_ctor(SubgraphIdentifier* identifier);

class BSBehaviorGraphSwapSingleton {
public:
    bool ReleaseSubGraph(BShkbAnimationGraph& graph,
                         SubgraphHandle const& handle,
                         SubgraphIdentifier& identifier,
                         bool remove);
};

extern BSBehaviorGraphSwapSingleton* DAT_145a58600;

struct SubBehaviorArray {
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[8];
    };
    uint64_t allocatorPad;
    BSTArrayBase base;

    void* Data() {
        return (capacity & 0x80000000u) ? (void*)inlineBuffer : heapBuffer;
    }
};

namespace {
struct SubBehaviorReleaseFunctor {
    BSContainer::ForEachResult operator()(BShkbAnimationGraph& arAnimGraphC);

    SubBehaviorArray* pArray;
};
}

BSContainer::ForEachResult SubBehaviorReleaseFunctor::operator()(BShkbAnimationGraph& arAnimGraphC)
{
    SubgraphIdentifier identifier;
    SubgraphIdentifier_ctor(&identifier);

    uint32_t index = 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (index < pArray->base.size) {
        do {
            if (identifier.pData != 0)
                break;
            SubgraphHandle const& handle = ((SubgraphHandle*)pArray->Data())[index];
            if (DAT_145a58600->ReleaseSubGraph(arAnimGraphC, handle, identifier, true)) {
                uint32_t count = pArray->base.size;
                uint32_t moveCount = 1;
                uint32_t tail = count - index - 1;
                if (tail < moveCount)
                    moveCount = tail;
                uint32_t sourceIndex = count - moveCount;
                BSTArrayBase* base = &pArray->base;
                base->MoveItems(pArray->Data(), index, sourceIndex, moveCount, sizeof(SubgraphHandle));
                --base->size;
            } else {
                ++index;
            }
        } while (index < pArray->base.size);
    }

    return result;
}
}   // namespace f4m_140805e10

// @f4 0x140805f00
// `anonymous namespace'::WillEventChangeStateFunctor::operator()   animationsystemutils.cpp:204
namespace f4m_140805f10 {
struct Sub_140805f10
{
    int dummy;
};

struct Inner_140805f10
{
    char pad00[0xa8];
    Sub_140805f10 sub;          // 0xa8
};

struct Object_140805f10
{
    char pad000[0x1c8];
    char field1c8[0x370 - 0x1c8];
    Inner_140805f10* inner;     // 0x370
};

struct Context_140805f10
{
    void* context;              // 0x00
    char* result;               // 0x08
};

uint8_t BShkbUtils_WillEventChangeState(void* field, Sub_140805f10* sub, void* context);

int WillEventChangeStateFunctor_op_call(Context_140805f10* self, Object_140805f10* object)
{
    Inner_140805f10* inner = object->inner;
    if (inner)
    {
        Sub_140805f10* sub = &inner->sub;
        if (sub)
            *self->result = BShkbUtils_WillEventChangeState(object->field1c8, sub, self->context);
    }
    return 0;
}
}   // namespace f4m_140805f10

// @f4 0x140805f50
// NiQuaternion::operator*=   niquaternion.inl:44
namespace f4m_140805f60 {
class NiQuaternion
{
public:
    NiQuaternion& operator*=(NiQuaternion const& q);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 0x140805f60
NiQuaternion& NiQuaternion::operator*=(NiQuaternion const& q)
{
    float t3 = m_fW * q.m_fW - m_fX * q.m_fX - m_fY * q.m_fY - m_fZ * q.m_fZ;
    float t0 = m_fW * q.m_fX + q.m_fW * m_fX + m_fY * q.m_fZ - m_fZ * q.m_fY;
    float t1 = m_fW * q.m_fY + m_fY * q.m_fW + m_fZ * q.m_fX - q.m_fZ * m_fX;
    float t2 = m_fW * q.m_fZ + m_fZ * q.m_fW + q.m_fY * m_fX - m_fY * q.m_fX;
    m_fW = t3;
    m_fX = t0;
    m_fY = t1;
    m_fZ = t2;
    return *this;
}
}   // namespace f4m_140805f60

// @f4 0x140806090
// BGSAnimationSubGraphDataSingleton::`scalar deleting destructor'
namespace f4m_1408060a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAnimationSubGraphDataSingleton_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAnimationSubGraphDataSingleton_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAnimationSubGraphDataSingleton_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1408060a0

// @f4 0x1408060f0
// AnimationGraphData::WeightedClipData::`scalar deleting destructor'
namespace f4m_140806100 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object seen only as the parts its destructor destroys.
struct DeletedObject140806100 {
    char unk000[0x8];
    char part008[8];  // 8
    char part010[8];  // 10
};

void BSFixedString_dtor(void* part);  // destroys a member

// src: reasoned name (a scalar deleting destructor, written out). Destroys the member at +0x10, the member at +0x8,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* AnimationGraphData_WeightedClipData_scalar_deleting_destructor(DeletedObject140806100* object, unsigned int flags)
{
    BSFixedString_dtor(object->part010);
    BSFixedString_dtor(object->part008);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140806100

// @f4 0x1408061f0
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140806200 {
// A BSTArray of 0x20-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray20 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x20-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(ScrapArray20* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x20);
}
}   // namespace f4m_140806200

// @f4 0x140806230
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_140806240 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x20 bytes inline (count after the inline space).
struct SmallArray20 : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(SmallArray20* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace f4m_140806240

// @f4 0x140806270
// BSTObjectArena<BSTTuple<BSFixedString,float>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140806280 {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_140806280 : public ChunkedQueue200 {
public:
    QueuePosition BSTObjectArena_Begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueue200Reader_140806280::BSTObjectArena_Begin()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_140806280

// @f4 0x1408062e0
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1408062f0 {
struct Page
{
    unsigned char data[0x600];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x600 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_2() const;

    unsigned char unknown000[0x8];
    void* owner;
    unsigned char unknown010[0x8];
    Page* page;
    unsigned char unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_2() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1408062f0

// @f4 0x140806350
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<32> >::Clear   bstarray.inl:1188
namespace f4m_140806360 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_140806360 {
    uint8_t raw[0x8];
    ~_Elem_140806360() { BSFixedString_dtor(this); }
};

struct _SmallArr_140806360 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x20];
    };
    uint32_t size;

    _Elem_140806360* Data() {
        return local ? (_Elem_140806360*)inlineBuf : (_Elem_140806360*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140806360* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140806360();
            ++p;
        }
    }

    void ClearElements_140806360(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140806360::ClearElements_140806360(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140806360* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140806360

// @f4 0x1408063d0
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1408063e0 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Str_1408063e0 {
    void* ptr;

    ~Str_1408063e0() {
        BSFixedString_dtor(this);
    }
};

struct Item_1408063e0 {
    uint64_t unk00;
    Str_1408063e0 s08;
    Str_1408063e0 s10;
    uint64_t unk18[3];
};

struct Page_1408063e0 {
    Item_1408063e0 items[32];
    Page_1408063e0* next;
};

struct ChunkQueue_1408063e0 {
    uint64_t unk00;
    Page_1408063e0* head;
    Page_1408063e0** tailNext;
    Page_1408063e0* tail;
    Page_1408063e0* freeList;
    Item_1408063e0* headPtr;
    Item_1408063e0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1408063e0* cur, Page_1408063e0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining string-pair items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1408063e0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1408063e0();
        Page_1408063e0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1408063e0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1408063e0

// @f4 0x140806530
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140806540 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_dtor(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x30-byte entry of the stack: two names at +0x10 and +0x8.
struct NamedStackEntry30 {
    char unk00[0x8];
    PooledStringHandle name08;  // 08
    PooledStringHandle name10;  // 10
    char unk18[0x18];
};

// src: reasoned name. A stack of entries kept in 0x600-byte blocks: the block at +0x8, the top at +0x30 and
// the count at +0x38.
struct NamedEntryStack30 {
    char unk00[0x8];
    char* block;  // 08
    char unk10[0x20];
    NamedStackEntry30* top;  // 30
    uint32_t count;  // 38
};

void BSTObjectArena_RemoveHeadPage(NamedEntryStack30* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront(NamedEntryStack30* stack, bool flag)
{
    NamedStackEntry30* entry = stack->top;
    BSFixedString_dtor(&entry->name10);
    BSFixedString_dtor(&entry->name08);
    stack->top = reinterpret_cast<NamedStackEntry30*>(reinterpret_cast<char*>(stack->top) + 0x30);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0x600) {
        BSTObjectArena_RemoveHeadPage(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140806540

// @f4 0x140806590
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1408065a0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1408065a0

// @f4 0x140806660
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_140806670 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140806670

// @f4 0x140806700
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<32> >::DestructItems   bstarray.inl:1452
namespace f4m_140806710 {
// Destroys the fixed string at `item`.
void BSFixedString_dtor(BSFixedString* item);

// An array of fixed strings whose block lives either on the heap or,
// for small arrays, in storage embedded right after the size. The top bit of
// `capacity` is set while the block is the embedded one.
class BSFixedStringArray {
public:
    void DestroyRange(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

// BSTArray_DestructItems  // src: reasoned name
// Destroys `count` elements starting at element `first`.
void BSFixedStringArray::DestroyRange(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140806710

// @f4 0x1408069b0
// BSTSingletonSDM<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1408069c0 {
struct LazyStatic;
struct LazyResult;

LazyResult* AnimationClipDataSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58630;   // the static object
extern LazyResult* DAT_1458d0770;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_1458d0770) {
        DAT_1458d0770 = AnimationClipDataSingleton_ctor(&DAT_145a58630);
    }
}
}   // namespace f4m_1408069c0

// @f4 0x1408069e0
// BSTSingletonSDM<BGSAnimationSubGraphDataSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1408069f0 {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSAnimationSubGraphDataSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58700;   // the static object
extern LazyResult* DAT_1458ced70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_2()
{
    if (!DAT_1458ced70) {
        DAT_1458ced70 = BGSAnimationSubGraphDataSingleton_ctor(&DAT_145a58700);
    }
}
}   // namespace f4m_1408069f0

// @f4 0x140806a10
// BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140806a20 {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSGamebryoSequenceGeneratorHolderSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58760;   // the static object
extern LazyResult* DAT_145a58618;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_3()
{
    if (!DAT_145a58618) {
        DAT_145a58618 = BGSGamebryoSequenceGeneratorHolderSingleton_ctor(&DAT_145a58760);
    }
}
}   // namespace f4m_140806a20

// @f4 0x140806a40
// BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140806a50 {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSSynchronizedAnimationManager_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58770;   // the static object
extern LazyResult* DAT_1459d7608;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_4()
{
    if (!DAT_1459d7608) {
        DAT_1459d7608 = BGSSynchronizedAnimationManager_ctor(&DAT_145a58770);
    }
}
}   // namespace f4m_140806a50

// @f4 0x140806a70
// BSTSingletonSDM<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140806a80 {
struct LazyStatic;
struct LazyResult;

LazyResult* BSLimbIKModifierUtility_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a587c0;   // the static object
extern LazyResult* DAT_145a58620;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_5()
{
    if (!DAT_145a58620) {
        DAT_145a58620 = BSLimbIKModifierUtility_ctor(&DAT_145a587c0);
    }
}
}   // namespace f4m_140806a80

// @f4 0x140806aa0
// BSTSingletonSDM<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140806ab0 {
struct LazyStatic;
struct LazyResult;

LazyResult* BSStateMachineCallbackSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a586f0;   // the static object
extern LazyResult* DAT_145a58610;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_6()
{
    if (!DAT_145a58610) {
        DAT_145a58610 = BSStateMachineCallbackSingleton_ctor(&DAT_145a586f0);
    }
}
}   // namespace f4m_140806ab0

// @f4 0x140806ad0
// BSTSingletonSDM<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140806ae0 {
struct LazyStatic;
struct LazyResult;

LazyResult* BSiStateTaggingListenerSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a586e0;   // the static object
extern LazyResult* DAT_145a58608;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_7()
{
    if (!DAT_145a58608) {
        DAT_145a58608 = BSiStateTaggingListenerSingleton_ctor(&DAT_145a586e0);
    }
}
}   // namespace f4m_140806ae0

// @f4 0x140806b00
// BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140806b10 {
struct LazyStatic;
struct LazyResult;

LazyResult* AnimationClipDataSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58630;   // the static object
extern LazyResult* DAT_1458d0770;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_1458d0770) {
        DAT_1458d0770 = AnimationClipDataSingleton_ctor(&DAT_145a58630);
    }
}
}   // namespace f4m_140806b10

// @f4 0x140806b30
// BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton,BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140806b40 {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSAnimationSubGraphDataSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58700;   // the static object
extern LazyResult* DAT_1458ced70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_2()
{
    if (!DAT_1458ced70) {
        DAT_1458ced70 = BGSAnimationSubGraphDataSingleton_ctor(&DAT_145a58700);
    }
}
}   // namespace f4m_140806b40

// @f4 0x140806b60
// BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140806b70 {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSGamebryoSequenceGeneratorHolderSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58760;   // the static object
extern LazyResult* DAT_145a58618;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_3()
{
    if (!DAT_145a58618) {
        DAT_145a58618 = BGSGamebryoSequenceGeneratorHolderSingleton_ctor(&DAT_145a58760);
    }
}
}   // namespace f4m_140806b70

// @f4 0x140806b90
// BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140806ba0 {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSSynchronizedAnimationManager_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58770;   // the static object
extern LazyResult* DAT_1459d7608;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_4()
{
    if (!DAT_1459d7608) {
        DAT_1459d7608 = BGSSynchronizedAnimationManager_ctor(&DAT_145a58770);
    }
}
}   // namespace f4m_140806ba0

// @f4 0x140806bc0
// BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility> > >::InitSDM   bstsingleton.h:101
namespace f4m_140806bd0 {
struct LazyStatic;
struct LazyResult;

LazyResult* BSLimbIKModifierUtility_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a587c0;   // the static object
extern LazyResult* DAT_145a58620;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_5()
{
    if (!DAT_145a58620) {
        DAT_145a58620 = BSLimbIKModifierUtility_ctor(&DAT_145a587c0);
    }
}
}   // namespace f4m_140806bd0

// @f4 0x140806bf0
// BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140806c00 {
struct LazyStatic;
struct LazyResult;

LazyResult* BSStateMachineCallbackSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a586f0;   // the static object
extern LazyResult* DAT_145a58610;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_6()
{
    if (!DAT_145a58610) {
        DAT_145a58610 = BSStateMachineCallbackSingleton_ctor(&DAT_145a586f0);
    }
}
}   // namespace f4m_140806c00

// @f4 0x140806c20
// BSTSingletonSDMBase<BSTSDMTraits<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140806c30 {
struct BSiStateTaggingListenerSingleton;

extern BSiStateTaggingListenerSingleton* DAT_145a58608;
extern BSiStateTaggingListenerSingleton DAT_145a586e0;

BSiStateTaggingListenerSingleton* BSiStateTaggingListenerSingleton_ctor(BSiStateTaggingListenerSingleton* storage);

void BSTSingletonSDMBase_InitSDM_7()
{
    if (!DAT_145a58608)
    {
        DAT_145a58608 = BSiStateTaggingListenerSingleton_ctor(&DAT_145a586e0);
    }
}
}   // namespace f4m_140806c30

// @f4 0x140806c50
// BGSGamebryoSequenceGeneratorHolderSingleton::InitSDM   bgsgamebryosequencegeneratorholdersingleton.h:61
namespace f4m_140806c60 {
extern unsigned char DAT_145a58760[];
extern void* DAT_145a58618;
extern void* IGamebryoSequenceGeneratorHolderSingleton_pInstance;

void* BGSGamebryoSequenceGeneratorHolderSingleton_ctor(const void* source);

void BGSGamebryoSequenceGeneratorHolderSingleton_InitSDM()
{
    void* instance = DAT_145a58618;
    if (instance == 0)
    {
        instance = BGSGamebryoSequenceGeneratorHolderSingleton_ctor(&DAT_145a58760);
        DAT_145a58618 = instance;
    }
    IGamebryoSequenceGeneratorHolderSingleton_pInstance = instance;
}
}   // namespace f4m_140806c60

// @f4 0x140806c80
// BSLimbIKModifierUtility::InitSDM   bslimbikmodifierutility.h:101
namespace f4m_140806c90 {
extern void* DAT_145a58620;
extern void* DAT_145a587c0;
extern void* BSILimbIKModifierSingleton_pInstanceS;

void* BSLimbIKModifierUtility_ctor(void* aManager);

void BSLimbIKModifierUtility_InitSDM()
{
    if (DAT_145a58620 == 0)
    {
        DAT_145a58620 = BSLimbIKModifierUtility_ctor(&DAT_145a587c0);
    }
    BSILimbIKModifierSingleton_pInstanceS = DAT_145a58620;
}
}   // namespace f4m_140806c90

// @f4 0x140806cb0
// BSStateMachineCallbackSingleton::InitSDM   bsstatemachinecallbacksingleton.h:48
namespace f4m_140806cc0 {
extern void* DAT_145a58610;
extern void* DAT_145a586f0;
extern void* IStateMachineCallbackSingleton_pInstance;

void* BSStateMachineCallbackSingleton_ctor(void* aManager);

void BSStateMachineCallbackSingleton_InitSDM()
{
    if (DAT_145a58610 == 0)
    {
        DAT_145a58610 = BSStateMachineCallbackSingleton_ctor(&DAT_145a586f0);
    }
    IStateMachineCallbackSingleton_pInstance = DAT_145a58610;
}
}   // namespace f4m_140806cc0

// @f4 0x140806ce0
// BSiStateTaggingListenerSingleton::InitSDM   bsistatetagginglistenersingleton.h:52
namespace f4m_140806cf0 {
extern void* DAT_145a58608;
extern void* DAT_145a586e0;
extern void* IiStateTaggingListenerSingleton_pInstance;

void* BSiStateTaggingListenerSingleton_ctor(void* aManager);

void BSiStateTaggingListenerSingleton_InitSDM()
{
    if (DAT_145a58608 == 0)
    {
        DAT_145a58608 = BSiStateTaggingListenerSingleton_ctor(&DAT_145a586e0);
    }
    IiStateTaggingListenerSingleton_pInstance = DAT_145a58608;
}
}   // namespace f4m_140806cf0

// @f4 0x140806d10
// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16> >::InitialReserve   bstarray.inl:1486
namespace f4m_140806d20 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x10 bytes inline, seen as its allocator and base parts.
struct SmallArrayParts10 {
    BSTSmallArrayHeapAllocator<0x10> allocator;  // 00
    BSTArrayBase base;                            // after the inline space
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTSmallArray<T>::reserve, one instance of the template). Makes room for count items of 0x8
// bytes through the small-array allocator's functor.
void BSTArray_InitialReserve(SmallArrayParts10* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10>>(&array->allocator), count, 0x8);
}
}   // namespace f4m_140806d20

// @f4 0x140806d70
// BSTSingletonSDM<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140806d80 {
// AnimationClipDataSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationClipDataSingleton {
public:
    virtual ~AnimationClipDataSingleton();
};

extern AnimationClipDataSingleton* g_1458d0770;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer>
struct AnimationClipDataSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationClipDataSingletonSingleton::KillSDM()
{
    if (g_1458d0770) {
        g_1458d0770->~AnimationClipDataSingleton();
        g_1458d0770 = nullptr;
    }
}
}   // namespace f4m_140806d80

// @f4 0x140806da0
// BSTSingletonSDM<BGSAnimationSubGraphDataSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140806db0 {
extern void* DAT_1458ced70;
void BGSAnimationSubGraphDataSingleton_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_1458ced70 != 0)
    {
        BGSAnimationSubGraphDataSingleton_dtor(DAT_1458ced70);
        DAT_1458ced70 = 0;
    }
}
}   // namespace f4m_140806db0

// @f4 0x140806dd0
// BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140806de0 {
// BGSGamebryoSequenceGeneratorHolderSingleton: the singleton object (destroyed through its virtual destructor).
class BGSGamebryoSequenceGeneratorHolderSingleton {
public:
    virtual ~BGSGamebryoSequenceGeneratorHolderSingleton();
};

extern BGSGamebryoSequenceGeneratorHolderSingleton* g_145a58618;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer>
struct BGSGamebryoSequenceGeneratorHolderSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSGamebryoSequenceGeneratorHolderSingletonSingleton::KillSDM()
{
    if (g_145a58618) {
        g_145a58618->~BGSGamebryoSequenceGeneratorHolderSingleton();
        g_145a58618 = nullptr;
    }
}
}   // namespace f4m_140806de0

// @f4 0x140806e00
// BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140806e10 {
// BGSSynchronizedAnimationManager: the singleton object (destroyed through its virtual destructor).
class BGSSynchronizedAnimationManager {
public:
    virtual ~BGSSynchronizedAnimationManager();
};

extern BGSSynchronizedAnimationManager* g_1459d7608;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>
struct BGSSynchronizedAnimationManagerSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSSynchronizedAnimationManagerSingleton::KillSDM()
{
    if (g_1459d7608) {
        g_1459d7608->~BGSSynchronizedAnimationManager();
        g_1459d7608 = nullptr;
    }
}
}   // namespace f4m_140806e10

// @f4 0x140806e30
// BSTSingletonSDM<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140806e40 {
// BSLimbIKModifierUtility: the singleton object (destroyed through its virtual destructor).
class BSLimbIKModifierUtility {
public:
    virtual ~BSLimbIKModifierUtility();
};

extern BSLimbIKModifierUtility* g_145a58620;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer>
struct BSLimbIKModifierUtilitySingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLimbIKModifierUtilitySingleton::KillSDM()
{
    if (g_145a58620) {
        g_145a58620->~BSLimbIKModifierUtility();
        g_145a58620 = nullptr;
    }
}
}   // namespace f4m_140806e40

// @f4 0x140806e60
// BSTSingletonSDM<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140806e70 {
// BSiStateTaggingListenerSingleton: the singleton object (destroyed through its virtual destructor).
class BSiStateTaggingListenerSingleton {
public:
    virtual ~BSiStateTaggingListenerSingleton();
};

extern BSiStateTaggingListenerSingleton* g_145a58608;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSiStateTaggingListenerSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSiStateTaggingListenerSingletonSingleton::KillSDM()
{
    if (g_145a58608) {
        g_145a58608->~BSiStateTaggingListenerSingleton();
        g_145a58608 = nullptr;
    }
}
}   // namespace f4m_140806e70

// @f4 0x140806e90
// BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_140806ea0 {
// AnimationClipDataSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationClipDataSingleton {
public:
    virtual ~AnimationClipDataSingleton();
};

extern AnimationClipDataSingleton* g_1458d0770;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>
struct AnimationClipDataSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationClipDataSingletonSDMBase::KillSDM()
{
    if (g_1458d0770) {
        g_1458d0770->~AnimationClipDataSingleton();
        g_1458d0770 = nullptr;
    }
}
}   // namespace f4m_140806ea0

// @f4 0x140806ec0
// BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton,BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_140806ed0 {
extern void* DAT_1458ced70;
void BGSAnimationSubGraphDataSingleton_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_1458ced70 != 0)
    {
        BGSAnimationSubGraphDataSingleton_dtor(DAT_1458ced70);
        DAT_1458ced70 = 0;
    }
}
}   // namespace f4m_140806ed0

// @f4 0x140806ef0
// BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_140806f00 {
// BGSGamebryoSequenceGeneratorHolderSingleton: the singleton object (destroyed through its virtual destructor).
class BGSGamebryoSequenceGeneratorHolderSingleton {
public:
    virtual ~BGSGamebryoSequenceGeneratorHolderSingleton();
};

extern BGSGamebryoSequenceGeneratorHolderSingleton* g_145a58618;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>
struct BGSGamebryoSequenceGeneratorHolderSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSGamebryoSequenceGeneratorHolderSingletonSDMBase::KillSDM()
{
    if (g_145a58618) {
        g_145a58618->~BGSGamebryoSequenceGeneratorHolderSingleton();
        g_145a58618 = nullptr;
    }
}
}   // namespace f4m_140806f00

// @f4 0x140806f20
// BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140806f30 {
// BGSSynchronizedAnimationManager: the singleton object (destroyed through its virtual destructor).
class BGSSynchronizedAnimationManager {
public:
    virtual ~BGSSynchronizedAnimationManager();
};

extern BGSSynchronizedAnimationManager* g_1459d7608;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager>>>
struct BGSSynchronizedAnimationManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSSynchronizedAnimationManagerSDMBase::KillSDM()
{
    if (g_1459d7608) {
        g_1459d7608->~BGSSynchronizedAnimationManager();
        g_1459d7608 = nullptr;
    }
}
}   // namespace f4m_140806f30

// @f4 0x140806f50
// BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility> > >::KillSDM   bstsingleton.h:128
namespace f4m_140806f60 {
// BSLimbIKModifierUtility: the singleton object (destroyed through its virtual destructor).
class BSLimbIKModifierUtility {
public:
    virtual ~BSLimbIKModifierUtility();
};

extern BSLimbIKModifierUtility* g_145a58620;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>
struct BSLimbIKModifierUtilitySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLimbIKModifierUtilitySDMBase::KillSDM()
{
    if (g_145a58620) {
        g_145a58620->~BSLimbIKModifierUtility();
        g_145a58620 = nullptr;
    }
}
}   // namespace f4m_140806f60

// @f4 0x140806f80
// BSTSingletonSDMBase<BSTSDMTraits<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_140806f90 {
// BSiStateTaggingListenerSingleton: the singleton object (destroyed through its virtual destructor).
class BSiStateTaggingListenerSingleton {
public:
    virtual ~BSiStateTaggingListenerSingleton();
};

extern BSiStateTaggingListenerSingleton* g_145a58608;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>>>
struct BSiStateTaggingListenerSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSiStateTaggingListenerSingletonSDMBase::KillSDM()
{
    if (g_145a58608) {
        g_145a58608->~BSiStateTaggingListenerSingleton();
        g_145a58608 = nullptr;
    }
}
}   // namespace f4m_140806f90

// @f4 0x140806fb0
// BGSGamebryoSequenceGeneratorHolderSingleton::KillSDM   bgsgamebryosequencegeneratorholdersingleton.h:67
namespace f4m_140806fc0 {
struct Service
{
    virtual void unknown000(bool releaseMemory) = 0;
};

extern Service* DAT_145a58618;
extern void* IGamebryoSequenceGeneratorHolderSingleton_pInstance;

void BGSGamebryoSequenceGeneratorHolderSingleton_KillSDM()
{
    Service* object = DAT_145a58618;
    IGamebryoSequenceGeneratorHolderSingleton_pInstance = NULL;
    if (object != NULL)
    {
        object->unknown000(false);
        DAT_145a58618 = NULL;
    }
}
}   // namespace f4m_140806fc0

// @f4 0x140806ff0
// BSLimbIKModifierUtility::KillSDM   bslimbikmodifierutility.h:108
namespace f4m_140807000 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_145a58620;  // the cached result
extern void* BSILimbIKModifierSingleton_pInstanceS;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_145a58620). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BSLimbIKModifierUtility_KillSDM()
{
    LazyResult* result = DAT_145a58620;
    BSILimbIKModifierSingleton_pInstanceS = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_145a58620 = 0;
    }
}
}   // namespace f4m_140807000

// @f4 0x140807030
// BSiStateTaggingListenerSingleton::KillSDM   bsistatetagginglistenersingleton.h:58
namespace f4m_140807040 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_145a58608;  // the cached result
extern void* IiStateTaggingListenerSingleton_pInstance;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_145a58608). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BSiStateTaggingListenerSingleton_KillSDM()
{
    LazyResult* result = DAT_145a58608;
    IiStateTaggingListenerSingleton_pInstance = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_145a58608 = 0;
    }
}
}   // namespace f4m_140807040

// @f4 0x140807070
// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16> >::MoveItems   bstarray.inl:1478
namespace f4m_140807080 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x10 bytes inline (count after the inline space).
struct SmallArray10 : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x8-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_MoveItems(SmallArray10* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0x8);
}
}   // namespace f4m_140807080

// @f4 0x140807320
// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16> >::RemoveFast   bstarray.inl:1146
namespace f4m_140807330 {
struct SmallArray_140807330
{
    uint32_t flags;             // 0x00: bit 31 = elements live inline at 0x08
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[16];
    };
    BSTArrayBase base;          // 0x18

    void* Data() { return (flags & 0x80000000) ? (void*)inlineData : heapData; }

    void BSTArray_RemoveFast(uint32_t index, uint32_t count);
};

void SmallArray_140807330::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    uint32_t total = count;
    uint32_t remaining = size - index - count;
    if (remaining < count)
        count = remaining;
    uint32_t src = size - count;
    base.MoveItems(Data(), index, src, count, 8);
    base.size -= total;
}
}   // namespace f4m_140807330

// @f4 0x140807380
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140807390 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_140807390 {
    uint8_t items[0x600];
    Page_140807390* next;
};

struct ChunkQueue_140807390 {
    uint64_t unk00;
    Page_140807390* head;
    Page_140807390** tailNext;
    Page_140807390* tail;
    Page_140807390* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140807390(ChunkQueue_140807390* queue, bool freePages) {
    Page_140807390* cur = queue->head;
    Page_140807390* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_140807390

// @f4 0x140807480
// BSTObjectArena<AnimationGraphData::WeightedClipData,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140807490 {
// src: reasoned name. A block of a chunked queue: 0x600 bytes of items, then the link to the next block.
struct QueueBlock600 {
    char items[0x600];    // 000
    QueueBlock600* next;  // 600
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition600 {
    QueuePosition600(char* item, QueueBlock600* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock600* block;  // 08
};

// src: reasoned name. A chunked queue of 0x600-byte blocks.
struct ChunkedQueue600 {
    void* unk00;           // 00
    QueueBlock600* first;  // 08
    void* unk10;           // 10
    QueueBlock600* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue600Reader_140807490 : public ChunkedQueue600 {
public:
    QueuePosition600 BSTObjectArena_begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition600 ChunkedQueue600Reader_140807490::BSTObjectArena_begin()
{
    return writePosition == readPosition ? QueuePosition600(ReadStart(), 0)
                                         : QueuePosition600(first ? writePosition : 0, first);
}
}   // namespace f4m_140807490

// @f4 0x142a6ba80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6ba90 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6ba90

// @f4 0x142a6ba90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6baa0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6baa0

// @f4 0x142a6baa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6bab0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6bab0

// @f4 0x142a6bab0
// `anonymous namespace'::`dynamic initializer for 'ActionChangeAnimArchetypeDO_SC''   animationsystemutils.cpp:72
namespace f4m_142a6bac0 {
extern unsigned char DAT_145a581b0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionChangeAnimArchetypeDO_SC();

void init_ActionChangeAnimArchetypeDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a581b0, "ActionChangeAnimArchetype_DO", 6, "The action to get called to transition to a new anim archetype.");
    atexit_f(destroy_ActionChangeAnimArchetypeDO_SC);
}
}   // namespace f4m_142a6bac0

// @f4 0x142a6baf0
// `anonymous namespace'::`dynamic initializer for 'ActionChangeAnimFlavorDO_SC''   animationsystemutils.cpp:73
namespace f4m_142a6bb00 {
extern unsigned char DAT_145a581e8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionChangeAnimFlavorDO_SC();

void init_ActionChangeAnimFlavorDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a581e8, "ActionChangeAnimFlavor_DO", 6, "The action to get called to transition to a new anim flavor type.");
    atexit_f(destroy_ActionChangeAnimFlavorDO_SC);
}
}   // namespace f4m_142a6bb00

// @f4 0x142a6bb30
// `anonymous namespace'::`dynamic initializer for 'ActionDeferredKillDO_SC''   animationsystemutils.cpp:75
namespace f4m_142a6bb40 {
extern unsigned char DAT_145a58258[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionDeferredKillDO_SC();

void init_ActionDeferredKillDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58258, "ActionDeferredKill_DO", 6, "The action to get called when a deferred kill occurs.");
    atexit_f(destroy_ActionDeferredKillDO_SC);
}
}   // namespace f4m_142a6bb40

// @f4 0x142a6bb70
// `anonymous namespace'::`dynamic initializer for 'ActionEnterDialogueCameraStateDO_SC''   animationsystemutils.cpp:74
namespace f4m_142a6bb80 {
extern unsigned char DAT_145a58220[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionEnterDialogueCameraStateDO_SC();

void init_ActionEnterDialogueCameraStateDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58220, "ActionEnterDialogueCameraState_DO", 6, "The action to get called when entering the dialogue camera state.");
    atexit_f(destroy_ActionEnterDialogueCameraStateDO_SC);
}
}   // namespace f4m_142a6bb80

// @f4 0x142a6bbb0
// `anonymous namespace'::`dynamic initializer for 'ActionFlinchStartDO_SC''   animationsystemutils.cpp:81
namespace f4m_142a6bbc0 {
extern unsigned char DAT_145a583a8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionFlinchStartDO_SC();

void init_ActionFlinchStartDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a583a8, "ActionFlinchStart_DO", 6, "The action that gets called when an actor has been hit with a basic damaging attack.");
    atexit_f(destroy_ActionFlinchStartDO_SC);
}
}   // namespace f4m_142a6bbc0

// @f4 0x142a6bbf0
// `anonymous namespace'::`dynamic initializer for 'ActionIdleFlavorDO_SC''   animationsystemutils.cpp:71
namespace f4m_142a6bc00 {
extern unsigned char DAT_145a58178[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionIdleFlavorDO_SC();

void init_ActionIdleFlavorDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58178, "ActionIdleFlavor_DO", 6, "The action to get called to play a flavor idle.");
    atexit_f(destroy_ActionIdleFlavorDO_SC);
}
}   // namespace f4m_142a6bc00

// @f4 0x142a6bc30
// `anonymous namespace'::`dynamic initializer for 'ActionInitializeToBaseStateDO_SC''   animationsystemutils.cpp:69
namespace f4m_142a6bc40 {
extern unsigned char DAT_145a58108[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionInitializeToBaseStateDO_SC();

void init_ActionInitializeToBaseStateDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58108, "ActionInitializeToBaseState_DO", 6, "The action to get called to reinitialize the graph into it's current default state.");
    atexit_f(destroy_ActionInitializeToBaseStateDO_SC);
}
}   // namespace f4m_142a6bc40

// @f4 0x142a6bc70
// `anonymous namespace'::`dynamic initializer for 'ActionInstantAttackReset_DO''   animationsystemutils.cpp:78
namespace f4m_142a6bc80 {
extern unsigned char DAT_145a58300[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionInstantAttackReset_DO();

void init_ActionInstantAttackReset_DO()
{
    BGSDefaultObject_ctor(DAT_145a58300, "ActionInstantAttackReset_DO", 6, "The action to call when you only want to instant reset the graph's attack state.");
    atexit_f(destroy_ActionInstantAttackReset_DO);
}
}   // namespace f4m_142a6bc80

// @f4 0x142a6bcb0
// `anonymous namespace'::`dynamic initializer for 'ActionInstantInitializeToBaseStateDO_SC''   animationsystemutils.cpp:70
namespace f4m_142a6bcc0 {
extern unsigned char DAT_145a58140[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionInstantInitializeToBaseStateDO_SC();

void init_ActionInstantInitializeToBaseStateDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58140, "ActionInstantInitializeToBaseState_DO", 6, "The action to get called to reinitialize the graph into it's current default state instantly.");
    atexit_f(destroy_ActionInstantInitializeToBaseStateDO_SC);
}
}   // namespace f4m_142a6bcc0

// @f4 0x142a6bcf0
// `anonymous namespace'::`dynamic initializer for 'ActionPerkCannibalDO_SC''   animationsystemutils.cpp:79
namespace f4m_142a6bd00 {
extern unsigned char DAT_145a58338[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionPerkCannibalDO_SC();

void init_ActionPerkCannibalDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58338, "ActionPerkCannibal_DO", 6, "The action that gets called when beginning the cannibal state.");
    atexit_f(destroy_ActionPerkCannibalDO_SC);
}
}   // namespace f4m_142a6bd00

// @f4 0x142a6bd30
// `anonymous namespace'::`dynamic initializer for 'ActionPerkSandmanDO_SC''   animationsystemutils.cpp:80
namespace f4m_142a6bd40 {
extern unsigned char DAT_145a58370[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionPerkSandmanDO_SC();

void init_ActionPerkSandmanDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58370, "ActionPerkSandman_DO", 6, "The action that gets called when beginning a sandman kill.");
    atexit_f(destroy_ActionPerkSandmanDO_SC);
}
}   // namespace f4m_142a6bd40

// @f4 0x142a6bd70
// `anonymous namespace'::`dynamic initializer for 'ActionUnconsciousStateEndDO_SC''   animationsystemutils.cpp:77
namespace f4m_142a6bd80 {
extern unsigned char DAT_145a582c8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionUnconsciousStateEndDO_SC();

void init_ActionUnconsciousStateEndDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a582c8, "ActionUnconsciousStateEnd_DO", 6, "he action that gets called when exiting from the unconscious state.");
    atexit_f(destroy_ActionUnconsciousStateEndDO_SC);
}
}   // namespace f4m_142a6bd80

// @f4 0x142a6bdb0
// `anonymous namespace'::`dynamic initializer for 'ActionUnconsciousStateStartDO_SC''   animationsystemutils.cpp:76
namespace f4m_142a6bdc0 {
extern unsigned char DAT_145a58290[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ActionUnconsciousStateStartDO_SC();

void init_ActionUnconsciousStateStartDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58290, "ActionUnconsciousStateStart_DO", 6, "The action that gets called when entering into the unconscious state.");
    atexit_f(destroy_ActionUnconsciousStateStartDO_SC);
}
}   // namespace f4m_142a6bdc0

// @f4 0x142a6bdf0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6be00 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6be00

// @f4 0x142a6be10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6be20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6be20

// @f4 0x142a6be30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6be40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6be40

// @f4 0x142a6be90
// `anonymous namespace'::`dynamic initializer for 'IdleFemaleFrontBodyMenuDO_SC''   animationsystemutils.cpp:86
namespace f4m_142a6bea0 {
extern unsigned char DAT_145a58488[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IdleFemaleFrontBodyMenuDO_SC();

void init_IdleFemaleFrontBodyMenuDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58488, "IdleFemaleFrontBodyMenu_DO", 0x51, "Chargen Only: The idle to change the camera/actor into female body modification mode.");
    atexit_f(destroy_IdleFemaleFrontBodyMenuDO_SC);
}
}   // namespace f4m_142a6bea0

// @f4 0x142a6bed0
// `anonymous namespace'::`dynamic initializer for 'IdleFemaleToMaleSwitchDO_SC''   animationsystemutils.cpp:84
namespace f4m_142a6bee0 {
extern unsigned char DAT_145a58418[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IdleFemaleToMaleSwitchDO_SC();

void init_IdleFemaleToMaleSwitchDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58418, "IdleFemaleToMaleSwitch_DO", 0x51, "Chargen Only: The idle to change the female to male");
    atexit_f(destroy_IdleFemaleToMaleSwitchDO_SC);
}
}   // namespace f4m_142a6bee0

// @f4 0x142a6bf10
// `anonymous namespace'::`dynamic initializer for 'IdleMaleFrontBodyMenuDO_SC''   animationsystemutils.cpp:87
namespace f4m_142a6bf20 {
extern unsigned char DAT_145a584c0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IdleMaleFrontBodyMenuDO_SC();

void init_IdleMaleFrontBodyMenuDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a584c0, "IdleMaleFrontBodyMenu_DO", 0x51, "Chargen Only: The idle to change the camera/actor into male body modification mode.");
    atexit_f(destroy_IdleMaleFrontBodyMenuDO_SC);
}
}   // namespace f4m_142a6bf20

// @f4 0x142a6bf50
// `anonymous namespace'::`dynamic initializer for 'IdleMaleToFemaleSwitchDO_SC''   animationsystemutils.cpp:85
namespace f4m_142a6bf60 {
extern unsigned char DAT_145a58450[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IdleMaleToFemaleSwitchDO_SC();

void init_IdleMaleToFemaleSwitchDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58450, "IdleMaleToFemaleSwitch_DO", 0x51, "Chargen Only: The idle to change the male to female.");
    atexit_f(destroy_IdleMaleToFemaleSwitchDO_SC);
}
}   // namespace f4m_142a6bf60

// @f4 0x142a6bf90
// `anonymous namespace'::`dynamic initializer for 'IdleSurgeryMenuBodyCamEndDO_SC''   animationsystemutils.cpp:89
namespace f4m_142a6bfa0 {
extern unsigned char DAT_145a58530[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IdleSurgeryMenuBodyCamEndDO_SC();

void init_IdleSurgeryMenuBodyCamEndDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a58530, "IdleSurgeryMenuBodyCamEnd_DO", 0x51, "Plastic Surgery: The idle to change the camera/actor out of male body modification mode.");
    atexit_f(destroy_IdleSurgeryMenuBodyCamEndDO_SC);
}
}   // namespace f4m_142a6bfa0

// @f4 0x142a6bfd0
// `anonymous namespace'::`dynamic initializer for 'IdleSurgeryMenuBodyCamStartDO_SC''   animationsystemutils.cpp:88
namespace f4m_142a6bfe0 {
extern unsigned char DAT_145a584f8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IdleSurgeryMenuBodyCamStartDO_SC();

void init_IdleSurgeryMenuBodyCamStartDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a584f8, "IdleSurgeryMenuBodyCamStart_DO", 0x51, "Plastic Surgery: The idle to change the camera/actor into male body modification mode.");
    atexit_f(destroy_IdleSurgeryMenuBodyCamStartDO_SC);
}
}   // namespace f4m_142a6bfe0

// @f4 0x142a6c010
// `anonymous namespace'::`dynamic initializer for 'RobotModCameraSwitchDO_SC''   animationsystemutils.cpp:82
namespace f4m_142a6c020 {
extern unsigned char DAT_145a583e0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotModCameraSwitchDO_SC();

void init_RobotModCameraSwitchDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a583e0, "RobotModCameraSwitchDO_SC", 6, "The action that gets called when the player presses a camera switch button in robot mod menu.");
    atexit_f(destroy_RobotModCameraSwitchDO_SC);
}
}   // namespace f4m_142a6c020

// @f4 0x142a6c050
// `anonymous namespace'::`dynamic initializer for 'SyncPointEventNames''   animationsystemutils.cpp:100
namespace f4m_142a6c060 {
struct GlobalObject;
extern GlobalObject DAT_14374b490;
void BSTArrayBase_ctor(GlobalObject* object);
void destroy_SyncPointEventNames();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_SyncPointEventNames()
{
    BSTArrayBase_ctor(&DAT_14374b490);
    return atexit_f(destroy_SyncPointEventNames);
}
}   // namespace f4m_142a6c060

// @f4 0x142a6c070
// `anonymous namespace'::`dynamic initializer for 'bApplyFootSyncVelocityChangeS''   animationsystemutils.cpp:91
namespace f4m_142a6c080 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_14374b438;   // INISetting "bApplyFootSyncVelocityChange:Animation"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bApplyFootSyncVelocityChangeS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bApplyFootSyncVelocityChange:Animation": registers it with the INISettingCollection.
// src: STRING "bApplyFootSyncVelocityChange:Animation" (the key of the setting at DAT_14374b438)
void InitINISetting_bApplyFootSyncVelocityChange_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_14374b438);
    etMemContextS = uiSaved;
    atexit_f(destroy_bApplyFootSyncVelocityChangeS);
}
}   // namespace f4m_142a6c080

// @f4 0x142a6c0d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6c0e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6c0e0

// @f4 0x142a6c0f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6c100 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6c100

// @f4 0x142a6c110
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a6c120 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a6c120

// @f4 0x142a6c1a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6c1b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6c1b0

// @f4 0x142a6c1c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6c1d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6c1d0

// @f4 0x142a6c1e0
// `anonymous namespace'::`dynamic initializer for 'spQueuedAnimationTextData''   animationsystemutils.cpp:1502
namespace f4m_142a6c1f0 {
extern uint8_t destroy_spQueuedAnimationTextData;
void* atexit_f(void*);

void* init_spQueuedAnimationTextData(void) {
    return atexit_f(&destroy_spQueuedAnimationTextData);
}
}   // namespace f4m_142a6c1f0

// @f4 0x142a6c2b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6c2c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a58594;
extern float DAT_145a58598;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a58594 = fBS2HkScaleSC_f;
    DAT_145a58598 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6c2c0

// @f4 0x142a6c2e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6c2f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a58584;
extern float DAT_145a58588;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a58584 = fHk2BSScaleSC;
    DAT_145a58588 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6c2f0

// @f4 0x142bc2400
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc2410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc2410

// @f4 0x142bc2410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc2420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc2420

// @f4 0x142bc2420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc2430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc2430

// @f4 0x142bc2430
// `anonymous namespace'::`dynamic atexit destructor for 'ActionChangeAnimArchetypeDO_SC''
namespace f4m_142bc2440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a581b0;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionChangeAnimArchetypeDO_SC() { BGSDefaultObject_dtor(&DAT_145a581b0); }
}   // namespace f4m_142bc2440

// @f4 0x142bc2440
// `anonymous namespace'::`dynamic atexit destructor for 'ActionChangeAnimFlavorDO_SC''
namespace f4m_142bc2450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a581e8;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionChangeAnimFlavorDO_SC() { BGSDefaultObject_dtor(&DAT_145a581e8); }
}   // namespace f4m_142bc2450

// @f4 0x142bc2450
// `anonymous namespace'::`dynamic atexit destructor for 'ActionDeferredKillDO_SC''
namespace f4m_142bc2460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58258;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionDeferredKillDO_SC() { BGSDefaultObject_dtor(&DAT_145a58258); }
}   // namespace f4m_142bc2460

// @f4 0x142bc2460
// `anonymous namespace'::`dynamic atexit destructor for 'ActionEnterDialogueCameraStateDO_SC''
namespace f4m_142bc2470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58220;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionEnterDialogueCameraStateDO_SC() { BGSDefaultObject_dtor(&DAT_145a58220); }
}   // namespace f4m_142bc2470

// @f4 0x142bc2470
// `anonymous namespace'::`dynamic atexit destructor for 'ActionFlinchStartDO_SC''
namespace f4m_142bc2480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a583a8;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionFlinchStartDO_SC() { BGSDefaultObject_dtor(&DAT_145a583a8); }
}   // namespace f4m_142bc2480

// @f4 0x142bc2480
// `anonymous namespace'::`dynamic atexit destructor for 'ActionIdleFlavorDO_SC''
namespace f4m_142bc2490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58178;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionIdleFlavorDO_SC() { BGSDefaultObject_dtor(&DAT_145a58178); }
}   // namespace f4m_142bc2490

// @f4 0x142bc2490
// `anonymous namespace'::`dynamic atexit destructor for 'ActionInitializeToBaseStateDO_SC''
namespace f4m_142bc24a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58108;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionInitializeToBaseStateDO_SC() { BGSDefaultObject_dtor(&DAT_145a58108); }
}   // namespace f4m_142bc24a0

// @f4 0x142bc24a0
// `anonymous namespace'::`dynamic atexit destructor for 'ActionInstantAttackReset_DO''
namespace f4m_142bc24b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58300;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionInstantAttackReset_DO() { BGSDefaultObject_dtor(&DAT_145a58300); }
}   // namespace f4m_142bc24b0

// @f4 0x142bc24b0
// `anonymous namespace'::`dynamic atexit destructor for 'ActionInstantInitializeToBaseStateDO_SC''
namespace f4m_142bc24c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58140;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionInstantInitializeToBaseStateDO_SC() { BGSDefaultObject_dtor(&DAT_145a58140); }
}   // namespace f4m_142bc24c0

// @f4 0x142bc24c0
// `anonymous namespace'::`dynamic atexit destructor for 'ActionPerkCannibalDO_SC''
namespace f4m_142bc24d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58338;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionPerkCannibalDO_SC() { BGSDefaultObject_dtor(&DAT_145a58338); }
}   // namespace f4m_142bc24d0

// @f4 0x142bc24d0
// `anonymous namespace'::`dynamic atexit destructor for 'ActionPerkSandmanDO_SC''
namespace f4m_142bc24e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58370;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionPerkSandmanDO_SC() { BGSDefaultObject_dtor(&DAT_145a58370); }
}   // namespace f4m_142bc24e0

// @f4 0x142bc24e0
// `anonymous namespace'::`dynamic atexit destructor for 'ActionUnconsciousStateEndDO_SC''
namespace f4m_142bc24f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a582c8;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionUnconsciousStateEndDO_SC() { BGSDefaultObject_dtor(&DAT_145a582c8); }
}   // namespace f4m_142bc24f0

// @f4 0x142bc24f0
// `anonymous namespace'::`dynamic atexit destructor for 'ActionUnconsciousStateStartDO_SC''
namespace f4m_142bc2500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58290;
void BGSDefaultObject_dtor(void *object);

void destroy_ActionUnconsciousStateStartDO_SC() { BGSDefaultObject_dtor(&DAT_145a58290); }
}   // namespace f4m_142bc2500

// @f4 0x142bc2500
// `anonymous namespace'::`dynamic atexit destructor for 'IdleFemaleFrontBodyMenuDO_SC''
namespace f4m_142bc2510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58488;
void BGSDefaultObject_dtor(void *object);

void destroy_IdleFemaleFrontBodyMenuDO_SC() { BGSDefaultObject_dtor(&DAT_145a58488); }
}   // namespace f4m_142bc2510

// @f4 0x142bc2510
// `anonymous namespace'::`dynamic atexit destructor for 'IdleFemaleToMaleSwitchDO_SC''
namespace f4m_142bc2520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58418;
void BGSDefaultObject_dtor(void *object);

void destroy_IdleFemaleToMaleSwitchDO_SC() { BGSDefaultObject_dtor(&DAT_145a58418); }
}   // namespace f4m_142bc2520

// @f4 0x142bc2520
// `anonymous namespace'::`dynamic atexit destructor for 'IdleMaleFrontBodyMenuDO_SC''
namespace f4m_142bc2530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a584c0;
void BGSDefaultObject_dtor(void *object);

void destroy_IdleMaleFrontBodyMenuDO_SC() { BGSDefaultObject_dtor(&DAT_145a584c0); }
}   // namespace f4m_142bc2530

// @f4 0x142bc2530
// `anonymous namespace'::`dynamic atexit destructor for 'IdleMaleToFemaleSwitchDO_SC''
namespace f4m_142bc2540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58450;
void BGSDefaultObject_dtor(void *object);

void destroy_IdleMaleToFemaleSwitchDO_SC() { BGSDefaultObject_dtor(&DAT_145a58450); }
}   // namespace f4m_142bc2540

// @f4 0x142bc2540
// `anonymous namespace'::`dynamic atexit destructor for 'IdleSurgeryMenuBodyCamEndDO_SC''
namespace f4m_142bc2550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58530;
void BGSDefaultObject_dtor(void *object);

void destroy_IdleSurgeryMenuBodyCamEndDO_SC() { BGSDefaultObject_dtor(&DAT_145a58530); }
}   // namespace f4m_142bc2550

// @f4 0x142bc2550
// `anonymous namespace'::`dynamic atexit destructor for 'IdleSurgeryMenuBodyCamStartDO_SC''
namespace f4m_142bc2560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a584f8;
void BGSDefaultObject_dtor(void *object);

void destroy_IdleSurgeryMenuBodyCamStartDO_SC() { BGSDefaultObject_dtor(&DAT_145a584f8); }
}   // namespace f4m_142bc2560

// @f4 0x142bc2560
// `anonymous namespace'::`dynamic atexit destructor for 'RobotModCameraSwitchDO_SC''
namespace f4m_142bc2570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a583e0;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotModCameraSwitchDO_SC() { BGSDefaultObject_dtor(&DAT_145a583e0); }
}   // namespace f4m_142bc2570

// @f4 0x142bc2570
// `anonymous namespace'::`dynamic atexit destructor for 'SyncPointEventNames''
namespace f4m_142bc2580 {
// src: RTTI
class BSFixedString
{
public:
    ~BSFixedString();
    void* unk00;                     
};

extern "C" uint32_t DAT_14374b468;
extern "C" BSFixedString* DAT_14374b470;
extern "C" uint32_t DAT_14374b490;

extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);
extern "C" void BSTArrayBase_dtor(void* storage);

void destroy_SyncPointEventNames()
{
    uint32_t rawSize = DAT_14374b468;
    BSFixedString* stored = DAT_14374b470;
    uint32_t inlineFlag = rawSize >> 31;

    if (inlineFlag != 0 || stored != 0)
    {
        BSFixedString* elements = (BSFixedString*)&DAT_14374b470;
        if (inlineFlag == 0)
            elements = stored;

        uint32_t count = DAT_14374b490;
        for (uint32_t i = 0; i < count; ++i)
            elements[i].~BSFixedString();

        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_14374b468);
        DAT_14374b490 = 0;
    }

    BSTArrayBase_dtor(&DAT_14374b490);
}
}   // namespace f4m_142bc2580

// @f4 0x142bc2600
// `AnimationSystemUtils::QAllowRotationEvent'::`2'::`dynamic atexit destructor for 'allowRotationEventSC''
namespace f4m_142bc2610 {
struct GlobalObject;
extern GlobalObject DAT_145a585f0;
void BSFixedString_dtor(GlobalObject* object);
void FUN_145a585e8();
int BSFixedString_dtor(void (*function)());

// Constructs a global object and schedules its destruction.
int QAllowRotationEvent_2_destroy_allowRotationEventSC()
{
    BSFixedString_dtor(&DAT_145a585f0);
    return BSFixedString_dtor(FUN_145a585e8);
}
}   // namespace f4m_142bc2610

// @f4 0x142bc2620
// `AnimationSystemUtils::QAnimationDrivenEvent'::`2'::`dynamic atexit destructor for 'animationDrivenEventSC''
namespace f4m_142bc2630 {
struct GlobalObject;
extern GlobalObject DAT_145a585d0;
void BSFixedString_dtor(GlobalObject* object);
void FUN_145a585c8();
int BSFixedString_dtor(void (*function)());

// Constructs a global object and schedules its destruction.
int QAnimationDrivenEvent_2_destroy_animationDrivenEventSC()
{
    BSFixedString_dtor(&DAT_145a585d0);
    return BSFixedString_dtor(FUN_145a585c8);
}
}   // namespace f4m_142bc2630

// @f4 0x142bc2640
// `anonymous namespace'::`dynamic atexit destructor for 'bApplyFootSyncVelocityChangeS''
namespace f4m_142bc2650 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "bApplyFootSyncVelocityChange:Animation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374b438;

void SettingDestructor_bApplyFootSyncVelocityChange_Animation()
{
    DAT_14374b438 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_14374b438);

    Setting_dtor(&DAT_14374b438);
}
}   // namespace f4m_142bc2650

// @f4 0x142bc2680
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxVelocityChangePercentS''
namespace f4m_142bc2690 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fMaxVelocityAdjustPercent:Animation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374b450;

void SettingDestructor_fMaxVelocityAdjustPercent_Animation()
{
    DAT_14374b450 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_14374b450);

    Setting_dtor(&DAT_14374b450);
}
}   // namespace f4m_142bc2690

// @f4 0x142bc26c0
// `AnimationSystemUtils::QMotionDrivenEvent'::`2'::`dynamic atexit destructor for 'motionDrivenEventSC''
namespace f4m_142bc26d0 {
struct GlobalObject;
extern GlobalObject DAT_145a585b0;
void BSFixedString_dtor(GlobalObject* object);
void FUN_145a585a8();
int BSFixedString_dtor(void (*function)());

// Constructs a global object and schedules its destruction.
int QMotionDrivenEvent_2_destroy_motionDrivenEventSC()
{
    BSFixedString_dtor(&DAT_145a585b0);
    return BSFixedString_dtor(FUN_145a585a8);
}
}   // namespace f4m_142bc26d0

// @f4 0x142bc26e0
// `anonymous namespace'::`dynamic atexit destructor for 'spQueuedAnimationTextData''
namespace f4m_142bc26f0 {
struct Object_142bc26f0
{
    virtual ~Object_142bc26f0();
    unsigned char unknown[0x28];
    volatile long refs;
};
extern Object_142bc26f0* DAT_145a58570;

void destroy_spQueuedAnimationTextData_2()
{
    Object_142bc26f0* object = DAT_145a58570;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace f4m_142bc26f0
