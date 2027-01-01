#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141ef36f0
// hkbSenseHandleModifier::activate   hkbsensehandlemodifier.cpp:80
namespace f4m_141ef3700 {
class hkbContext;
class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    __forceinline void clear()
    {
        m_frame = 0;
        m_rigidBody = static_cast<hkReferencedObject*>(0);
        m_character = 0;
        m_animationBoneIndex = -1;
    }
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    short m_animationBoneIndex;
};

class hkbSenseHandleModifier
{
public:
    virtual void activate(const hkbContext& context);

private:
    char m_pad0[0x50];
    hkbHandle m_handle;
    char m_pad1[0xd8 - 0x88];
    float m_distanceOut;
    char m_pad2[0xe7 - 0xdc];
    hkBool m_foundHandleOut;
    float m_timeSinceLastModify;
    int m_rangeIndexForEventToSendNextUpdate;
};

// src: PC_PDB_2019 0x141ef3700
void hkbSenseHandleModifier::activate(const hkbContext& context)
{
    m_distanceOut = 0.0f;
    m_foundHandleOut = false;
    m_timeSinceLastModify = 0.0f;
    m_rangeIndexForEventToSendNextUpdate = -1;
    m_handle.clear();
}
}   // namespace f4m_141ef3700

// @f4 0x141ef3790
// hkbSenseHandleModifier::update   hkbsensehandlemodifier.cpp:92
namespace f4m_141ef37a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0;
    uint8_t pada8[0x40];
    float me8;
    int mec;
};

struct Object2
{
    Object4* m0;
    void* m8;
    Object3* m10;
    uint8_t pad18[0x8];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0xf0];
    Object5* mf0;
};

struct Object4
{
    uint8_t pad0[0x80];
    void* m80;
    uint8_t pad88[0x30];
    void* mb8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct StackObj20
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

extern "C" Object* hkbBehaviorGraph_getNodeTemplate(Object*, Object*);
extern "C" void hkQueue_enqueue(void*, void*);

void hkbSenseHandleModifier_update(Object* apArg1, Object2* apArg2, float apArg3)
{
    StackObj20 tmp;
    int rangeIndex = apArg1->mec;
    apArg1->me8 = apArg3 + apArg1->me8;
    if (rangeIndex != -1)
    {
        void* ranges = apArg1->ma0;
        __int64 byteOffset = ((__int64)rangeIndex) << 5;
        if ((*(int*)((uint8_t*)ranges + byteOffset)) != -1)
        {
            Object3* value3 = apArg2->m10;
            Object5* value5 = value3->mf0;
            void* value2 = apArg2->m8;
            if (value2 == 0)
            {
                value2 = apArg2->m0->m80;
            }
            void* value4 = apArg2->m20;
            if (value4 == 0)
            {
                value4 = apArg2->m0->mb8;
            }
            Object* result = hkbBehaviorGraph_getNodeTemplate((Object*)value2, apArg1);
            int eventId = (*(int*)((uint8_t*)ranges + byteOffset));
            void* eventData = (*(void**)((uint8_t*)ranges + byteOffset + 0x8));
            tmp.m0 = eventId;
            tmp.m8 = eventData;
            tmp.m10 = result;
            if (value5 != 0)
            {
                tmp.m0 = value5->vf4(eventId, eventData);
            }
            hkQueue_enqueue(value4, &tmp);
        }
        apArg1->mec = 0xffffffff;
    }
}
}   // namespace f4m_141ef37a0

// @f4 0x141ef3880
// hkbSenseHandleModifier::deactivate   hkbsensehandlemodifier.cpp:110
namespace f4m_141ef3890 {
// src: PC_PDB_2019 0x141ef3890

struct hkRefObj_141ef3890 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141ef3890 {
    hkRefObj_141ef3890* m_pntr;
    void operator=(hkRefObj_141ef3890* p) {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = p;
    }
};

struct hkbSenseHandleModifier_141ef3890 {
    uint8_t unk00[0x68];
    void* u68;
    hkRefPtr_141ef3890 p70;
    void* u78;
    int16_t u80;
    uint8_t unk82[0x2E];
    hkRefPtr_141ef3890 pB0;
    hkRefPtr_141ef3890 pB8;
};

void target_141ef3890(hkbSenseHandleModifier_141ef3890* self, void* ctx) {
    self->u68 = nullptr;
    self->p70 = nullptr;
    self->u78 = nullptr;
    self->u80 = -1;
    self->pB8 = nullptr;
    self->pB0 = nullptr;
}
}   // namespace f4m_141ef3890

// @f4 0x141ef3ac0
// hkbSenseHandleModifier::cloneNode   hkbsensehandlemodifier.cpp:161
namespace f4m_141ef3ad0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbSenseHandleModifier_ctor(uint64_t, uint64_t);

void hkbSenseHandleModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  hkbSenseHandleModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef3ad0

// @f4 0x141ef3c60
// hkbSenseHandleModifier::computeSensorPosWS   hkbsensehandlemodifier.cpp:213
namespace f4m_141ef3c70 {
struct hkaSkeleton_s {
  uint8_t pad00[0x30];
  int32_t numBones;
};

struct hkbCharacterSetup_s {
  uint8_t pad00[0x20];
  hkaSkeleton_s *animationSkeleton;
};

struct hkbGeneratorOutputHeader_s {
  uint8_t pad00[0x14];
  int16_t worldFromModelOffset;
};

struct hkbGeneratorOutput_s {
  hkbGeneratorOutputHeader_s *tracks;
};

struct hkbRagdollInterface_s {
  virtual void v00();
  virtual void v08();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void *getRigidBodyOfBone(int boneIndex);
  virtual void v40();
  virtual void v48();
  virtual hkaSkeleton_s *getSkeleton();
};

struct hkLocalFrame_s {
  virtual void v00();
  virtual void v08();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void getNearbyFrames(const __m128 *target, float maxDist, void *collector);
};

struct hkbPhysicsInterface_s {
  virtual void v00();
  virtual void v08();
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void v38();
  virtual void v40();
  virtual void v48();
  virtual void v50();
  virtual void v58();
  virtual void v60();
  virtual void v68();
  virtual void getRigidBodyTransform(void *rb, void *transformOut);
  virtual void v78();
  virtual hkLocalFrame_s *getLocalFrame(void *rb);
  virtual void v88();
  virtual void getRigidBodyLinearVelocity(void *rb, __m128 *velOut);
};

struct hkbCharacter_s {
  uint8_t pad00[0x30];
  hkbGeneratorOutput_s *worldFromModel;
  uint8_t pad38[0x10];
  hkbRagdollInterface_s *ragdollInterface;
  uint8_t pad50[0x28];
  hkbCharacterSetup_s *setup;
};

struct hkbContext_s {
  hkbCharacter_s *character;
  inline hkbRagdollInterface_s *getRagdollInterface() const {
    return character ? character->ragdollInterface : 0;
  }
};

struct hkbSenseHandleModifier_s {
  uint8_t pad00[0x90];
  __m128 sensorLocalOffset;
  uint8_t padA0[0x28];
  uint64_t sensorLocalFrameName;
  uint8_t padD0[0x10];
  int16_t sensorRagdollBoneIndex;
  int16_t sensorAnimationBoneIndex;
  uint8_t padE4;
  uint8_t extrapolateSensorPosition;
  uint8_t padE6[2];
  float timeSinceLastModify;
};

struct __declspec(align(16)) hkQsTransform_s {
  __m128 m[3];
};

struct __declspec(align(16)) hkTransform_s {
  __m128 m[4];
};

struct __declspec(align(16)) hkbClosestLocalFrameCollector_s {
  uint8_t pad00[0x20];
  void *closestLocalFrame;
  uint8_t pad28[0x68];
};

extern float DAT_142cbf224;
extern void hkVector4f_setTransformedPos(__m128 *, const hkTransform_s *, const __m128 *);
extern void hkVector4f_setTransformedPos_2(__m128 *, const void *, const __m128 *);
extern hkbPhysicsInterface_s *hkbContext_getPhysicsInterface(const hkbContext_s *);
extern void hkbLodUtils_transformLocalBoneToModelBone(int, const hkbGeneratorOutput_s *, const hkaSkeleton_s *, hkQsTransform_s *);
extern void hkLocalFrame_getTransformToRoot(void *, hkTransform_s *);
extern void hkbClosestLocalFrameCollector_dtor(hkbClosestLocalFrameCollector_s *);
extern void hkbClosestLocalFrameCollector_ctor(hkbClosestLocalFrameCollector_s *, const char *);
extern void hkbClosestLocalFrameCollector_setRigidBody(hkbClosestLocalFrameCollector_s *, void *);

void hkbSenseHandleModifier_computeSensorPosWS(hkbSenseHandleModifier_s *self, const hkbContext_s *context, const hkbGeneratorOutput_s *genOutput, __m128 *sensorPosWSOut)
{
  hkaSkeleton_s *skeleton = context->character->setup->animationSkeleton;
  int16_t animBoneIndex = self->sensorAnimationBoneIndex;
  hkQsTransform_s transform;
  if ((animBoneIndex >= 0) && ((int)animBoneIndex < skeleton->numBones)) {
    hkbLodUtils_transformLocalBoneToModelBone((int)animBoneIndex, genOutput, skeleton, &transform);
    hkVector4f_setTransformedPos_2(sensorPosWSOut, &transform, &self->sensorLocalOffset);
    hkbGeneratorOutputHeader_s *hdr = genOutput->tracks;
    hkVector4f_setTransformedPos_2(sensorPosWSOut, (const uint8_t *)hdr + hdr->worldFromModelOffset, sensorPosWSOut);
  }
  else {
    if (self->sensorRagdollBoneIndex >= 0) {
      hkbRagdollInterface_s *ragdoll = context->getRagdollInterface();
      hkbPhysicsInterface_s *physics = hkbContext_getPhysicsInterface(context);
      if (physics && ragdoll) {
        hkaSkeleton_s *ragdollSkel = ragdoll->getSkeleton();
        if ((self->sensorRagdollBoneIndex < (int16_t)ragdollSkel->numBones) &&
            (ragdoll->getRigidBodyOfBone(self->sensorRagdollBoneIndex) != 0)) {
          void *rb = ragdoll->getRigidBodyOfBone(self->sensorRagdollBoneIndex);
          physics->getRigidBodyTransform(rb, &transform);
          hkVector4f_setTransformedPos_2(sensorPosWSOut, &transform, &self->sensorLocalOffset);
          if ((self->sensorLocalFrameName & 0xfffffffffffffffeULL) != 0) {
            hkLocalFrame_s *localFrame = physics->getLocalFrame(rb);
            if (localFrame != 0) {
              hkbClosestLocalFrameCollector_s collector;
              hkbClosestLocalFrameCollector_ctor(&collector, (const char *)(self->sensorLocalFrameName & 0xfffffffffffffffeULL));
              hkbClosestLocalFrameCollector_setRigidBody(&collector, rb);
              localFrame->getNearbyFrames(&self->sensorLocalOffset, DAT_142cbf224, &collector);
              if (collector.closestLocalFrame != 0) {
                hkTransform_s frameTransform;
                hkLocalFrame_getTransformToRoot(collector.closestLocalFrame, &frameTransform);
                hkVector4f_setTransformedPos(sensorPosWSOut, &frameTransform, &self->sensorLocalOffset);
                hkVector4f_setTransformedPos_2(sensorPosWSOut, &transform, sensorPosWSOut);
              }
              hkbClosestLocalFrameCollector_dtor(&collector);
            }
          }
          if (self->extrapolateSensorPosition != 0) {
            __m128 linVel;
            physics->getRigidBodyLinearVelocity(rb, &linVel);
            *sensorPosWSOut = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(self->timeSinceLastModify), linVel), *sensorPosWSOut);
          }
          return;
        }
      }
    }
    hkbGeneratorOutputHeader_s *hdr = context->character->worldFromModel->tracks;
    hkVector4f_setTransformedPos_2(sensorPosWSOut, (const uint8_t *)hdr + hdr->worldFromModelOffset, &self->sensorLocalOffset);
  }
}
}   // namespace f4m_141ef3c70

// @f4 0x141ef4bb0
// hkbSenseHandleModifier::senseInSkeleton   hkbsensehandlemodifier.cpp:620
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ef4bc0 {
#define g_vectorfConstants g_vectorfConstants_f

class hkbCharacter;

class hkLocalFrameCollector
{
public:
    virtual void v0();
};

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void getNearbyFrames(const hkVector4f& target, float maxDistance, hkLocalFrameCollector& collector) const;
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector
{
public:
    void setCharacterAndBone(hkbCharacter* character, short animationBoneIndex);
};

struct hkaLocalFrameOnBone
{
    hkLocalFrame* m_localFrame;
    short m_boneIndex;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    char m_pad0[0x18 - 0x10];
    hkArray<short> m_parentIndices;
    char m_pad1[0x68 - 0x28];
    hkArray<hkaLocalFrameOnBone> m_localFrames;
};

class hkaSkeletonUtils
{
public:
    static void transformLocalBoneToModelBone(int boneIndex, const short* parentIndices, const hkQsTransformf* poseLocal, hkQsTransformf& boneModelOut);
};

struct hkbTrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    char m_flags;
    char m_type;
    char m_pad[2];
};

struct hkbTracks
{
    int m_numBytes;
    int m_numTracks;
    char m_unused[8];
    hkbTrackHeader m_trackHeaders[1];
};

class hkbGeneratorOutput
{
public:
    hkbTracks* m_tracks;
};

class hkbCharacterSetup
{
public:
    char m_pad[0x20];
    const hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter
{
public:
    char m_pad0[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    char m_pad1[0x78 - 0x38];
    hkbCharacterSetup* m_setup;
};

class hkbSenseHandleModifier
{
private:
    void senseInSkeleton(const hkVector4f& sensorPosWS, float maxDistance, hkbCharacter& c, hkbClosestLocalFrameCollector& collector);
};

// src: PC_PDB_2019 0x141ef4bc0
void hkbSenseHandleModifier::senseInSkeleton(const hkVector4f& sensorPosWS, float maxDistance, hkbCharacter& c, hkbClosestLocalFrameCollector& collector)
{
    const hkaSkeleton* skeleton = c.m_setup->m_animationSkeleton;
    if (skeleton && c.m_generatorOutput->m_tracks->m_numTracks > 2 && !(c.m_generatorOutput->m_tracks->m_trackHeaders[2].m_flags & 0x10))
    {
        for (int i = 0; i < skeleton->m_localFrames.getSize(); ++i)
        {
            hkQsTransformf boneModel;
            const hkbTracks* tracks = c.m_generatorOutput->m_tracks;
            const hkQsTransformf* poseLocal = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(tracks) + tracks->m_trackHeaders[2].m_dataOffset);
            hkaSkeletonUtils::transformLocalBoneToModelBone(skeleton->m_localFrames[i].m_boneIndex, skeleton->m_parentIndices.begin(), poseLocal, boneModel);

            tracks = c.m_generatorOutput->m_tracks;
            const hkQsTransformf* worldFromModel = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(tracks) + tracks->m_trackHeaders[0].m_dataOffset);
            hkQsTransformf boneWorld;
            boneWorld.setMul(*worldFromModel, boneModel);

            hkVector4f localPos;
            localPos.setTransformedInversePos(boneWorld, sensorPosWS);
            collector.setCharacterAndBone(&c, skeleton->m_localFrames[i].m_boneIndex);
            skeleton->m_localFrames[i].m_localFrame->getNearbyFrames(localPos, maxDistance, collector);
        }
    }
}
}   // namespace f4m_141ef4bc0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ef5290
// hkbSenseHandleModifier::Range::Range
namespace f4m_141ef52a0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object2* hkbSenseHandleModifier_Range_ctor(Object2* apArg1, Object* apArg2)
{
    int value = apArg2->m0;
    apArg1->m8 = 0;
    apArg1->m0 = value;
    void* value3 = apArg2->m8;
    if (apArg2->m8 != 0)
    {
        void* value2 = apArg2->m8;
        HkAddReference(apArg2->m8);
        value3 = value2;
    }
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = value3;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_141ef52a0

// @f4 0x141ef5600
// hkbSenseHandleModifier::Range::operator=
namespace f4m_141ef5610 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        *this = rp.m_pntr;
    }

    T* m_pntr;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbSenseHandleModifier
{
public:
    struct Range
    {
        Range& operator=(const Range& __that);

        hkbEventProperty m_event;
        float            m_minDistance;
        float            m_maxDistance;
        hkBool           m_ignoreHandle;
    };
};

// The member-wise copy assignment (implicit in Havok's source).
// src: PC_PDB_2019 0x141ef5610
hkbSenseHandleModifier::Range& hkbSenseHandleModifier::Range::operator=(const Range& __that)
{
    m_event.m_id = __that.m_event.m_id;
    m_event.m_payload = __that.m_event.m_payload;
    m_minDistance = __that.m_minDistance;
    m_maxDistance = __that.m_maxDistance;
    m_ignoreHandle = __that.m_ignoreHandle;
    return *this;
}
}   // namespace f4m_141ef5610

// @f4 0x141ef56f0
// hkbSenseHandleModifier::`scalar deleting destructor'
namespace f4m_141ef5700 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbSenseHandleModifier_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ef5700(hkObj* self, uint32_t flags) {
    hkbSenseHandleModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef5700

// @f4 0x141ef5a00
// hkArrayBase<hkbSenseHandleModifier::Range>::copy   hkarray.inl:99
namespace f4m_141ef5a10 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbEventPayload : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    void operator=(const hkRefPtr<T>& p)
    {
        T* e = p.m_pntr;
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* m_pntr;
};

struct hkBool
{
    char m_bool;
};

class hkbEventBase
{
public:
    int m_id;                               // 0x00
    hkRefPtr<hkbEventPayload> m_payload;    // 0x08
};

class hkbEventProperty : public hkbEventBase
{
};

namespace hkbSenseHandleModifier
{
    struct Range
    {
        hkbEventProperty m_event;   // 0x00
        float m_minDistance;        // 0x10
        float m_maxDistance;        // 0x14
        hkBool m_ignoreHandle;      // 0x18
    };
}

template <class T>
struct hkArrayBase
{
    static void copy(T* dst, const T* src, int n);
};

// src: PC_PDB_2019 0x141ef5a10
template <>
void hkArrayBase<hkbSenseHandleModifier::Range>::copy(hkbSenseHandleModifier::Range* dst, const hkbSenseHandleModifier::Range* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i].m_event.m_id = src[i].m_event.m_id;
        dst[i].m_event.m_payload = src[i].m_event.m_payload.m_pntr;
        dst[i].m_minDistance = src[i].m_minDistance;
        dst[i].m_maxDistance = src[i].m_maxDistance;
        dst[i].m_ignoreHandle = src[i].m_ignoreHandle;
    }
}
}   // namespace f4m_141ef5a10

// @f4 0x141ef5c60
// hkbSenseHandleModifier::senseInRigidBody   hkbsensehandlemodifier.cpp:592
namespace f4m_141ef5c70 {
struct Local20_141ef5c70 {
    uint64_t unk00;  
    uint64_t unk08;  
};

struct Local30_141ef5c70 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
};

struct Result_141ef5c70;
struct Arg6_141ef5c70;

struct Arg2_141ef5c70 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30();  
    virtual void unk38();  
    virtual void unk40();  
    virtual void unk48();  
    virtual void unk50();  
    virtual void unk58();  
    virtual void unk60();  
    virtual void unk68();  
    virtual void unk70(void* arg, Local30_141ef5c70* out);  
    virtual void unk78();  
    virtual Result_141ef5c70* unk80(void* arg);  
};

struct Result_141ef5c70 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30();  
    virtual void unk38(Local20_141ef5c70* out, float value, Arg6_141ef5c70* extra);  
};

void hkVector4f_setTransformedInversePos(Local20_141ef5c70* out, Local30_141ef5c70* in, void* context);
void hkbClosestLocalFrameCollector_setRigidBody(Arg6_141ef5c70* extra, void* target);

void hkbSenseHandleModifier_senseInRigidBody(void* arg1, Arg2_141ef5c70* arg2, void* arg3, float arg4, void* arg5, Arg6_141ef5c70* arg6)
{
    Local20_141ef5c70 local20;
    Local30_141ef5c70 local30;
    if (arg5 != 0) {
        arg2->unk70(arg5, &local30);
        Result_141ef5c70* result = arg2->unk80(arg5);
        hkVector4f_setTransformedInversePos(&local20, &local30, arg3);
        if (result != 0) {
            hkbClosestLocalFrameCollector_setRigidBody(arg6, arg5);
            result->unk38(&local20, arg4, arg6);
        }
    }
}
}   // namespace f4m_141ef5c70
