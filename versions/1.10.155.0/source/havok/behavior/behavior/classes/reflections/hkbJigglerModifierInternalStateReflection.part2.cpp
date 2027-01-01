#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4a40
// finishLoadedObjecthkbJigglerModifierInternalState   hkbjigglermodifierinternalstatereflection.cpp:72
namespace f4m_141de4a50 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e566e8;

void finishLoadedObjecthkbJigglerModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e566e8;
    }
}
}   // namespace f4m_141de4a50

// @f4 0x141de4a60
// cleanupLoadedObjecthkbJigglerModifierInternalState   hkbjigglermodifierinternalstatereflection.cpp:78
namespace f4m_141de4a70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbJigglerModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4a70

// @f4 0x141de4a70
// getVtablehkbJigglerModifierInternalState   hkbjigglermodifierinternalstatereflection.cpp:82
namespace f4m_141de4a80 {
extern unsigned char DAT_142e566e8[];

void* getVtablehkbJigglerModifierInternalState_f()
{
    return DAT_142e566e8;
}
}   // namespace f4m_141de4a80

// @f4 0x142afd320
// `dynamic initializer for 'hkbJigglerModifierInternalStateClass''   hkbjigglermodifierinternalstatereflection.cpp:62
namespace f4m_142afd330 {
extern unsigned char hkbJigglerModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbJigglerModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbJigglerModifierInternalStateClass()
{
    hkClass_ctor(hkbJigglerModifierInternalStateClass_f, "hkbJigglerModifierInternalState", hkReferencedObjectClass_f, 56, 0, 0, 0, 0, hkbJigglerModifierInternalStateClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afd330

// @f4 0x142afd390
// `dynamic initializer for 'hkbJigglerModifierInternalStateTypeInfo''   hkbjigglermodifierinternalstatereflection.cpp:104
namespace f4m_142afd3a0 {
extern const void* hkbJigglerModifierInternalStateTypeInfo_f;
extern const void* DAT_146567d48;
extern void (*DAT_146567d50)();
extern void (*DAT_146567d58)();
extern void* DAT_146567d60;
extern unsigned __int64 DAT_146567d68;
extern char DAT_142e56708[];
extern char DAT_142e56728[];
void* getVtablehkbJigglerModifierInternalState_f();
void finishLoadedObjecthkbJigglerModifierInternalState_f();
void cleanupLoadedObjecthkbJigglerModifierInternalState_f();

void init_hkbJigglerModifierInternalStateTypeInfo()
{
	void* pResult = getVtablehkbJigglerModifierInternalState_f();
	hkbJigglerModifierInternalStateTypeInfo_f = DAT_142e56708;
	DAT_146567d48 = DAT_142e56728;
	DAT_146567d50 = finishLoadedObjecthkbJigglerModifierInternalState_f;
	DAT_146567d58 = cleanupLoadedObjecthkbJigglerModifierInternalState_f;
	DAT_146567d60 = pResult;
	DAT_146567d68 = 0x38;
}
}   // namespace f4m_142afd3a0
