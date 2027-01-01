#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5590
// finishLoadedObjecthkbManualSelectorTransitionEffectInternalState   hkbmanualselectortransitioneffectinternalstatereflection.cpp:66
namespace f4m_141de55a0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e58f10;

void finishLoadedObjecthkbManualSelectorTransitionEffectInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e58f10;
    }
}
}   // namespace f4m_141de55a0

// @f4 0x141de55b0
// cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState   hkbmanualselectortransitioneffectinternalstatereflection.cpp:72
namespace f4m_141de55c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de55c0

// @f4 0x141de55c0
// getVtablehkbManualSelectorTransitionEffectInternalState   hkbmanualselectortransitioneffectinternalstatereflection.cpp:76
namespace f4m_141de55d0 {
extern unsigned char DAT_142e58f10[];

void* getVtablehkbManualSelectorTransitionEffectInternalState_f()
{
    return DAT_142e58f10;
}
}   // namespace f4m_141de55d0

// @f4 0x142afdc60
// `dynamic initializer for 'hkbManualSelectorTransitionEffectInternalStateClass''   hkbmanualselectortransitioneffectinternalstatereflection.cpp:56
namespace f4m_142afdc70 {
void hkClass_ctor(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char hkbManualSelectorTransitionEffectInternalStateClass_f;
extern char hkReferencedObjectClass_f;
extern char hkbManualSelectorTransitionEffectInternalStateClass_Members;

// Static initializer: registers the hkbManualSelectorTransitionEffectInternalState class description.
void init_hkbManualSelectorTransitionEffectInternalStateClass()
{
    hkClass_ctor(&hkbManualSelectorTransitionEffectInternalStateClass_f, "hkbManualSelectorTransitionEffectInternalState", &hkReferencedObjectClass_f, 0x18, 0, 0, 0, 0, &hkbManualSelectorTransitionEffectInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afdc70

// @f4 0x142afdcd0
// `dynamic initializer for 'hkbManualSelectorTransitionEffectInternalStateTypeInfo''   hkbmanualselectortransitioneffectinternalstatereflection.cpp:98
namespace f4m_142afdce0 {
extern const char* hkbManualSelectorTransitionEffectInternalStateTypeInfo_f;
extern const char* DAT_1465682f8;
extern void* DAT_146568300;
extern void* DAT_146568308;
extern void* DAT_146568310;
extern unsigned __int64 DAT_146568318;
void* getVtablehkbManualSelectorTransitionEffectInternalState_f();
void finishLoadedObjecthkbManualSelectorTransitionEffectInternalState_f(void* apObject);
void cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState_f(void* apObject);

void init_hkbManualSelectorTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbManualSelectorTransitionEffectInternalState_f();
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_f = "hkbManualSelectorTransitionEffectInternalState";
	DAT_1465682f8 = "!hkbManualSelectorTransitionEffectInternalState";
	DAT_146568300 = finishLoadedObjecthkbManualSelectorTransitionEffectInternalState_f;
	DAT_146568308 = cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState_f;
	DAT_146568310 = pType;
	DAT_146568318 = 0x18;
}
}   // namespace f4m_142afdce0
