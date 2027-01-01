#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de18b0
// finishLoadedObjecthkbDelayedModifierInternalState   hkbdelayedmodifierinternalstatereflection.cpp:67
namespace f4m_141de18c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4e788;

void finishLoadedObjecthkbDelayedModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4e788;
    }
}
}   // namespace f4m_141de18c0

// @f4 0x141de18d0
// cleanupLoadedObjecthkbDelayedModifierInternalState   hkbdelayedmodifierinternalstatereflection.cpp:73
namespace f4m_141de18e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDelayedModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de18e0

// @f4 0x141de18e0
// getVtablehkbDelayedModifierInternalState   hkbdelayedmodifierinternalstatereflection.cpp:77
namespace f4m_141de18f0 {
extern unsigned char DAT_142e4e788[];

void* getVtablehkbDelayedModifierInternalState_f()
{
    return DAT_142e4e788;
}
}   // namespace f4m_141de18f0

// @f4 0x142afb240
// `dynamic initializer for 'hkbDelayedModifierInternalStateClass''   hkbdelayedmodifierinternalstatereflection.cpp:57
namespace f4m_142afb250 {
extern unsigned char hkbDelayedModifierInternalStateClass_Members[];
extern unsigned char hkbDelayedModifierInternalStateClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDelayedModifierInternalStateClass()
{
    hkClass_ctor(hkbDelayedModifierInternalStateClass_f, "hkbDelayedModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbDelayedModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afb250

// @f4 0x142afb2b0
// `dynamic initializer for 'hkbDelayedModifierInternalStateTypeInfo''   hkbdelayedmodifierinternalstatereflection.cpp:99
namespace f4m_142afb2c0 {
extern const char* hkbDelayedModifierInternalStateTypeInfo_f;
extern const char* DAT_146566928;
extern void* DAT_146566930;
extern void* DAT_146566938;
extern void* DAT_146566940;
extern unsigned __int64 DAT_146566948;
void* getVtablehkbDelayedModifierInternalState_f();
void finishLoadedObjecthkbDelayedModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbDelayedModifierInternalState_f(void* apObject);

void init_hkbDelayedModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbDelayedModifierInternalState_f();
	hkbDelayedModifierInternalStateTypeInfo_f = "hkbDelayedModifierInternalState";
	DAT_146566928 = "!hkbDelayedModifierInternalState";
	DAT_146566930 = finishLoadedObjecthkbDelayedModifierInternalState_f;
	DAT_146566938 = cleanupLoadedObjecthkbDelayedModifierInternalState_f;
	DAT_146566940 = pType;
	DAT_146566948 = 0x18;
}
}   // namespace f4m_142afb2c0
