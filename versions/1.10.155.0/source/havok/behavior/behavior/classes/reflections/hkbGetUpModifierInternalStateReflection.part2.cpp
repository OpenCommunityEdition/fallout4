#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4280
// finishLoadedObjecthkbGetUpModifierInternalState   hkbgetupmodifierinternalstatereflection.cpp:68
namespace f4m_141de4290 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e54700;

void finishLoadedObjecthkbGetUpModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e54700;
    }
}
}   // namespace f4m_141de4290

// @f4 0x141de42a0
// cleanupLoadedObjecthkbGetUpModifierInternalState   hkbgetupmodifierinternalstatereflection.cpp:74
namespace f4m_141de42b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetUpModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de42b0

// @f4 0x141de42b0
// getVtablehkbGetUpModifierInternalState   hkbgetupmodifierinternalstatereflection.cpp:78
namespace f4m_141de42c0 {
extern unsigned char DAT_142e54700[];

void* getVtablehkbGetUpModifierInternalState_f()
{
    return DAT_142e54700;
}
}   // namespace f4m_141de42c0

// @f4 0x142afcb90
// `dynamic initializer for 'hkbGetUpModifierInternalStateClass''   hkbgetupmodifierinternalstatereflection.cpp:58
namespace f4m_142afcba0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbGetUpModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbGetUpModifierInternalStateClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbGetUpModifierInternalStateClass()
{
    hkClass_ctor(hkbGetUpModifierInternalStateClass_f, "hkbGetUpModifierInternalState", hkReferencedObjectClass_f, 32,
                  0, 0, 0, 0, hkbGetUpModifierInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afcba0

// @f4 0x142afcc00
// `dynamic initializer for 'hkbGetUpModifierInternalStateTypeInfo''   hkbgetupmodifierinternalstatereflection.cpp:100
namespace f4m_142afcc10 {
extern const char* hkbGetUpModifierInternalStateTypeInfo_f;
extern const char* DAT_1465678a8;
extern void* DAT_1465678b0;
extern void* DAT_1465678b8;
extern void* DAT_1465678c0;
extern unsigned __int64 DAT_1465678c8;
void* getVtablehkbGetUpModifierInternalState_f();
void finishLoadedObjecthkbGetUpModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbGetUpModifierInternalState_f(void* apObject);

void init_hkbGetUpModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbGetUpModifierInternalState_f();
	hkbGetUpModifierInternalStateTypeInfo_f = "hkbGetUpModifierInternalState";
	DAT_1465678a8 = "!hkbGetUpModifierInternalState";
	DAT_1465678b0 = finishLoadedObjecthkbGetUpModifierInternalState_f;
	DAT_1465678b8 = cleanupLoadedObjecthkbGetUpModifierInternalState_f;
	DAT_1465678c0 = pType;
	DAT_1465678c8 = 0x20;
}
}   // namespace f4m_142afcc10
