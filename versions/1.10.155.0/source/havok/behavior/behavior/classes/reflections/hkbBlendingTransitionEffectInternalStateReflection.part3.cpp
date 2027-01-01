#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141de05c0
// finishLoadedObjecthkbBlendingTransitionEffectInternalState   hkbblendingtransitioneffectinternalstatereflection.cpp:82
namespace f4m_141de05d0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e49638;

void finishLoadedObjecthkbBlendingTransitionEffectInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e49638;
    }
}
}   // namespace f4m_141de05d0

// @f4 0x141de05e0
// cleanupLoadedObjecthkbBlendingTransitionEffectInternalState   hkbblendingtransitioneffectinternalstatereflection.cpp:88
namespace f4m_141de05f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBlendingTransitionEffectInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de05f0

// @f4 0x141de05f0
// getVtablehkbBlendingTransitionEffectInternalState   hkbblendingtransitioneffectinternalstatereflection.cpp:92
namespace f4m_141de0600 {
extern unsigned char DAT_142e49638[];

void* getVtablehkbBlendingTransitionEffectInternalState_f()
{
    return DAT_142e49638;
}
}   // namespace f4m_141de0600

// @f4 0x142af9f60
// `dynamic initializer for 'hkbBlendingTransitionEffectInternalStateClass''   hkbblendingtransitioneffectinternalstatereflection.cpp:72
namespace f4m_142af9f70 {
extern unsigned char hkbBlendingTransitionEffectInternalStateClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbBlendingTransitionEffectInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBlendingTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbBlendingTransitionEffectInternalStateClass_f, "hkbBlendingTransitionEffectInternalState", hkReferencedObjectClass_f, 144, 0, 0, 0, 0, hkbBlendingTransitionEffectInternalStateClass_Members_f, 13, 0, 0, 0, 2);
}
}   // namespace f4m_142af9f70

// @f4 0x142af9fd0
// `dynamic initializer for 'hkbBlendingTransitionEffectInternalStateClass_Members''   hkbblendingtransitioneffectinternalstatereflection.cpp:52
namespace f4m_142af9fe0 {
extern uint64_t hkbTransitionEffectSelfTransitionModeEnum;
extern uint64_t DAT_143856728;

void init_hkbBlendingTransitionEffectInternalStateClass_Members()
{
    DAT_143856728 = hkbTransitionEffectSelfTransitionModeEnum;
}
}   // namespace f4m_142af9fe0

// @f4 0x142af9fe0
// `dynamic initializer for 'hkbBlendingTransitionEffectInternalStateTypeInfo''   hkbblendingtransitioneffectinternalstatereflection.cpp:114
namespace f4m_142af9ff0 {
extern const char* hkbBlendingTransitionEffectInternalStateTypeInfo_f;
extern const char* DAT_146565db8;
extern void* DAT_146565dc0;
extern void* DAT_146565dc8;
extern void* DAT_146565dd0;
extern unsigned __int64 DAT_146565dd8;
void* getVtablehkbBlendingTransitionEffectInternalState_f();
void finishLoadedObjecthkbBlendingTransitionEffectInternalState_f(void* apObject);
void cleanupLoadedObjecthkbBlendingTransitionEffectInternalState_f(void* apObject);

void init_hkbBlendingTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbBlendingTransitionEffectInternalState_f();
	hkbBlendingTransitionEffectInternalStateTypeInfo_f = "hkbBlendingTransitionEffectInternalState";
	DAT_146565db8 = "!hkbBlendingTransitionEffectInternalState";
	DAT_146565dc0 = finishLoadedObjecthkbBlendingTransitionEffectInternalState_f;
	DAT_146565dc8 = cleanupLoadedObjecthkbBlendingTransitionEffectInternalState_f;
	DAT_146565dd0 = pType;
	DAT_146565dd8 = 0x90;
}
}   // namespace f4m_142af9ff0
