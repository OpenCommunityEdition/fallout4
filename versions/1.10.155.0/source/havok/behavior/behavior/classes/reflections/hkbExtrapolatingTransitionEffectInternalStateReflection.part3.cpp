#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de38d0
// finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:81
namespace f4m_141de38e0 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkbGeneratorSyncInfo_ctor(uint64_t);

extern unsigned char DAT_142e51770[];

void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e51770);
        hkbGeneratorSyncInfo_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141de38e0

// @f4 0x141de3900
// cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:87
namespace f4m_141de3910 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3910

// @f4 0x141de3910
// getVtablehkbExtrapolatingTransitionEffectInternalState   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:91
namespace f4m_141de3920 {
extern "C" void hkbGeneratorSyncInfo_ctor(void* self, int flag);
extern "C" char DAT_142e51770;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x10];
    char m_rest[0x160];
};

// src: PC_PDB_2019 0x141de3920
void* getVtablehkbExtrapolatingTransitionEffectInternalState_f()
{
    hkObj obj;
    obj.m_vtable = &DAT_142e51770;
    hkbGeneratorSyncInfo_ctor((char*)&obj + 0x10, 0);
    return obj.m_vtable;
}
}   // namespace f4m_141de3920

// @f4 0x142afc300
// `dynamic initializer for 'hkbExtrapolatingTransitionEffectInternalStateClass''   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:71
namespace f4m_142afc310 {
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbExtrapolatingTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbExtrapolatingTransitionEffectInternalStateClass_f, "hkbExtrapolatingTransitionEffectInternalState", hkReferencedObjectClass_f, 384, 0, 0, 0, 0, hkbExtrapolatingTransitionEffectInternalStateClass_Members, 11, 0, 0, 0, 1);
}
}   // namespace f4m_142afc310

// @f4 0x142afc370
// `dynamic initializer for 'hkbExtrapolatingTransitionEffectInternalStateTypeInfo''   hkbextrapolatingtransitioneffectinternalstatereflection.cpp:113
namespace f4m_142afc380 {
extern const char* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_f;
extern const char* DAT_146567368;
extern void* DAT_146567370;
extern void* DAT_146567378;
extern void* DAT_146567380;
extern unsigned __int64 DAT_146567388;
void* getVtablehkbExtrapolatingTransitionEffectInternalState_f();
void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f(void* apObject);
void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f(void* apObject);

void init_hkbExtrapolatingTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbExtrapolatingTransitionEffectInternalState_f();
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_f = "hkbExtrapolatingTransitionEffectInternalState";
	DAT_146567368 = "!hkbExtrapolatingTransitionEffectInternalState";
	DAT_146567370 = finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f;
	DAT_146567378 = cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState_f;
	DAT_146567380 = pType;
	DAT_146567388 = 0x180;
}
}   // namespace f4m_142afc380
