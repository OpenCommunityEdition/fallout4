#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3580
// finishLoadedObjecthkbExtrapolatingTransitionEffect   hkbextrapolatingtransitioneffectreflection.cpp:81
namespace f4m_141de3590 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbExtrapolatingTransitionEffect_ctor(void* apThis);

void finishLoadedObjecthkbExtrapolatingTransitionEffect_f(void* apThis)
{
	if (apThis)
		hkbExtrapolatingTransitionEffect_ctor(apThis);
}
}   // namespace f4m_141de3590

// @f4 0x141de35a0
// cleanupLoadedObjecthkbExtrapolatingTransitionEffect   hkbextrapolatingtransitioneffectreflection.cpp:87
namespace f4m_141de35b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtrapolatingTransitionEffect_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de35b0

// @f4 0x141de35b0
// getVtablehkbExtrapolatingTransitionEffect   hkbextrapolatingtransitioneffectreflection.cpp:91
namespace f4m_141de35c0 {
void hkbExtrapolatingTransitionEffect_ctor(void* pObject, int flag);

void* getVtablehkbExtrapolatingTransitionEffect_f()
{
    char object[0x2b0];
    hkbExtrapolatingTransitionEffect_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de35c0

// @f4 0x141de35d0
// hkbExtrapolatingTransitionEffect::hkbExtrapolatingTransitionEffect   hkbextrapolatingtransitioneffect.h:147
namespace f4m_141de35e0 {
extern uint8_t DAT_142e51418[];
extern void hkbGeneratorPartitionInfo_ctor(uint64_t);
extern void hkbGeneratorSyncInfo_ctor(uint64_t);
extern void hkbBlendingTransitionEffect_ctor(void);

uint64_t * hkbExtrapolatingTransitionEffect_ctor(uint64_t *argument1)
{
  hkbBlendingTransitionEffect_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e51418);
  hkbGeneratorSyncInfo_ctor((uint64_t)(argument1 + 0x28));
  hkbGeneratorPartitionInfo_ctor((uint64_t)(argument1 + 0x3d));
  *(uint32_t *)((int64_t)argument1 + 0x27c) = 0x80000000;
  argument1[0x4e] = 0;
  *(uint32_t *)(argument1 + 0x4f) = 0;
  argument1[0x50] = 0;
  *(uint32_t *)(argument1 + 0x51) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x28c) = 0x80000000;
  argument1[0x52] = 0;
  *(uint32_t *)(argument1 + 0x53) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x29c) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141de35e0

// @f4 0x141de3700
// hkbExtrapolatingTransitionEffect::~hkbExtrapolatingTransitionEffect
namespace f4m_141de3710 {
class hkMemoryAllocator {
public:
    virtual void* allocate(int numBytes);
    virtual void* allocateAligned(int numBytes, int alignment);
    virtual void* blockAllocate(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void deallocate(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkQsTransformf {
    float m_elems[12];
};

struct hkArrayQsTransform {
    hkQsTransformf* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArrayQsTransform()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hkQsTransformf));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayFloat {
    float* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArrayFloat()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(float));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkbBlendingTransitionEffect {
public:
    virtual ~hkbBlendingTransitionEffect();
    char m_padding[616];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    hkArrayQsTransform m_pose;
    hkArrayQsTransform m_additivePose;
    hkArrayFloat m_boneWeights;
    float m_toGeneratorDuration;
};

void hkbBlendingTransitionEffect_dtor(hkbExtrapolatingTransitionEffect* p);

// src: PC_PDB_2019 0x141de3710
void hkbExtrapolatingTransitionEffect_dtor(hkbExtrapolatingTransitionEffect* p)
{
    p->m_boneWeights.~hkArrayFloat();
    p->m_additivePose.~hkArrayQsTransform();
    p->m_pose.~hkArrayQsTransform();
    hkbBlendingTransitionEffect_dtor(p);
}
}   // namespace f4m_141de3710

// @f4 0x142afc230
// `dynamic initializer for 'hkbExtrapolatingTransitionEffectClass''   hkbextrapolatingtransitioneffectreflection.cpp:71
namespace f4m_142afc240 {
extern unsigned char hkbExtrapolatingTransitionEffect_Members[];
extern unsigned char hkbBlendingTransitionEffectClass[];
extern unsigned char hkbExtrapolatingTransitionEffectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbExtrapolatingTransitionEffectClass()
{
    hkClass_ctor(hkbExtrapolatingTransitionEffectClass_f, "hkbExtrapolatingTransitionEffect", hkbBlendingTransitionEffectClass, 688, 0, 0, 0, 0, hkbExtrapolatingTransitionEffect_Members, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142afc240

// @f4 0x142afc2a0
// `dynamic initializer for 'hkbExtrapolatingTransitionEffectTypeInfo''   hkbextrapolatingtransitioneffectreflection.cpp:113
namespace f4m_142afc2b0 {
extern const char* hkbExtrapolatingTransitionEffectTypeInfo_f;
extern const char* DAT_1465672e8;
extern void* DAT_1465672f0;
extern void* DAT_1465672f8;
extern void* DAT_146567300;
extern unsigned __int64 DAT_146567308;
void* getVtablehkbExtrapolatingTransitionEffect_f();
void finishLoadedObjecthkbExtrapolatingTransitionEffect_f(void* apObject);
void cleanupLoadedObjecthkbExtrapolatingTransitionEffect_f(void* apObject);

void init_hkbExtrapolatingTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbExtrapolatingTransitionEffect_f();
	hkbExtrapolatingTransitionEffectTypeInfo_f = "hkbExtrapolatingTransitionEffect";
	DAT_1465672e8 = "!hkbExtrapolatingTransitionEffect";
	DAT_1465672f0 = finishLoadedObjecthkbExtrapolatingTransitionEffect_f;
	DAT_1465672f8 = cleanupLoadedObjecthkbExtrapolatingTransitionEffect_f;
	DAT_146567300 = pType;
	DAT_146567308 = 0x2b0;
}
}   // namespace f4m_142afc2b0
