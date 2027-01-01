#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de2740
// finishLoadedObjecthkbEventDrivenModifierInternalState   hkbeventdrivenmodifierinternalstatereflection.cpp:66
namespace f4m_141de2750 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e502f0;

void finishLoadedObjecthkbEventDrivenModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e502f0;
    }
}
}   // namespace f4m_141de2750

// @f4 0x141de2760
// cleanupLoadedObjecthkbEventDrivenModifierInternalState   hkbeventdrivenmodifierinternalstatereflection.cpp:72
namespace f4m_141de2770 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventDrivenModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2770

// @f4 0x141de2770
// getVtablehkbEventDrivenModifierInternalState   hkbeventdrivenmodifierinternalstatereflection.cpp:76
namespace f4m_141de2780 {
extern unsigned char DAT_142e502f0[];

void* getVtablehkbEventDrivenModifierInternalState_f()
{
    return DAT_142e502f0;
}
}   // namespace f4m_141de2780

// @f4 0x142afbb90
// `dynamic initializer for 'hkbEventDrivenModifierInternalStateClass''   hkbeventdrivenmodifierinternalstatereflection.cpp:56
namespace f4m_142afbba0 {
extern unsigned char hkbEventDrivenModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbEventDrivenModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventDrivenModifierInternalStateClass()
{
    hkClass_ctor(hkbEventDrivenModifierInternalStateClass_f, "hkbEventDrivenModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbEventDrivenModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afbba0

// @f4 0x142afbc00
// `dynamic initializer for 'hkbEventDrivenModifierInternalStateTypeInfo''   hkbeventdrivenmodifierinternalstatereflection.cpp:98
namespace f4m_142afbc10 {
extern const char* hkbEventDrivenModifierInternalStateTypeInfo_f;
extern const char* DAT_146566ec8;
extern void* DAT_146566ed0;
extern void* DAT_146566ed8;
extern void* DAT_146566ee0;
extern unsigned __int64 DAT_146566ee8;
void* getVtablehkbEventDrivenModifierInternalState_f();
void finishLoadedObjecthkbEventDrivenModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbEventDrivenModifierInternalState_f(void* apObject);

void init_hkbEventDrivenModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEventDrivenModifierInternalState_f();
	hkbEventDrivenModifierInternalStateTypeInfo_f = "hkbEventDrivenModifierInternalState";
	DAT_146566ec8 = "!hkbEventDrivenModifierInternalState";
	DAT_146566ed0 = finishLoadedObjecthkbEventDrivenModifierInternalState_f;
	DAT_146566ed8 = cleanupLoadedObjecthkbEventDrivenModifierInternalState_f;
	DAT_146566ee0 = pType;
	DAT_146566ee8 = 0x18;
}
}   // namespace f4m_142afbc10
