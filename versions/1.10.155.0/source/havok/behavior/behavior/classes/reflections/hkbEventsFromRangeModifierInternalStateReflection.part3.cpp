#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3220
// finishLoadedObjecthkbEventsFromRangeModifierInternalState   hkbeventsfromrangemodifierinternalstatereflection.cpp:69
namespace f4m_141de3230 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e50ba0;

void finishLoadedObjecthkbEventsFromRangeModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e50ba0;
    }
}
}   // namespace f4m_141de3230

// @f4 0x141de3240
// cleanupLoadedObjecthkbEventsFromRangeModifierInternalState   hkbeventsfromrangemodifierinternalstatereflection.cpp:75
namespace f4m_141de3250 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3250

// @f4 0x141de3250
// getVtablehkbEventsFromRangeModifierInternalState   hkbeventsfromrangemodifierinternalstatereflection.cpp:79
namespace f4m_141de3260 {
extern unsigned char DAT_142e50ba0[];

void* getVtablehkbEventsFromRangeModifierInternalState_f()
{
    return DAT_142e50ba0;
}
}   // namespace f4m_141de3260

// @f4 0x142afbf50
// `dynamic initializer for 'hkbEventsFromRangeModifierInternalStateClass''   hkbeventsfromrangemodifierinternalstatereflection.cpp:59
namespace f4m_142afbf60 {
extern unsigned char hkbEventsFromRangeModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbEventsFromRangeModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventsFromRangeModifierInternalStateClass()
{
    hkClass_ctor(hkbEventsFromRangeModifierInternalStateClass_f, "hkbEventsFromRangeModifierInternalState", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkbEventsFromRangeModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afbf60

// @f4 0x142afbfc0
// `dynamic initializer for 'hkbEventsFromRangeModifierInternalStateTypeInfo''   hkbeventsfromrangemodifierinternalstatereflection.cpp:101
namespace f4m_142afbfd0 {
extern const char* hkbEventsFromRangeModifierInternalStateTypeInfo_f;
extern const char* DAT_146567118;
extern void* DAT_146567120;
extern void* DAT_146567128;
extern void* DAT_146567130;
extern unsigned __int64 DAT_146567138;
void* getVtablehkbEventsFromRangeModifierInternalState_f();
void finishLoadedObjecthkbEventsFromRangeModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState_f(void* apObject);

void init_hkbEventsFromRangeModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEventsFromRangeModifierInternalState_f();
	hkbEventsFromRangeModifierInternalStateTypeInfo_f = "hkbEventsFromRangeModifierInternalState";
	DAT_146567118 = "!hkbEventsFromRangeModifierInternalState";
	DAT_146567120 = finishLoadedObjecthkbEventsFromRangeModifierInternalState_f;
	DAT_146567128 = cleanupLoadedObjecthkbEventsFromRangeModifierInternalState_f;
	DAT_146567130 = pType;
	DAT_146567138 = 0x20;
}
}   // namespace f4m_142afbfd0
