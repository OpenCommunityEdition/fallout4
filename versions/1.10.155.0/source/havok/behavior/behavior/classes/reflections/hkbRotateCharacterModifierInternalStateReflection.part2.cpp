#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6200
// finishLoadedObjecthkbRotateCharacterModifierInternalState   hkbrotatecharactermodifierinternalstatereflection.cpp:66
namespace f4m_141de6210 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e5a970;

void finishLoadedObjecthkbRotateCharacterModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e5a970;
    }
}
}   // namespace f4m_141de6210

// @f4 0x141de6220
// cleanupLoadedObjecthkbRotateCharacterModifierInternalState   hkbrotatecharactermodifierinternalstatereflection.cpp:72
namespace f4m_141de6230 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRotateCharacterModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6230

// @f4 0x141de6230
// getVtablehkbRotateCharacterModifierInternalState   hkbrotatecharactermodifierinternalstatereflection.cpp:76
namespace f4m_141de6240 {
extern unsigned char DAT_142e5a970[];

void* getVtablehkbRotateCharacterModifierInternalState_f()
{
    return DAT_142e5a970;
}
}   // namespace f4m_141de6240

// @f4 0x142afebe0
// `dynamic initializer for 'hkbRotateCharacterModifierInternalStateClass''   hkbrotatecharactermodifierinternalstatereflection.cpp:56
namespace f4m_142afebf0 {
extern unsigned char hkbRotateCharacterModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbRotateCharacterModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRotateCharacterModifierInternalStateClass()
{
    hkClass_ctor(hkbRotateCharacterModifierInternalStateClass_f, "hkbRotateCharacterModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbRotateCharacterModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afebf0

// @f4 0x142afec50
// `dynamic initializer for 'hkbRotateCharacterModifierInternalStateTypeInfo''   hkbrotatecharactermodifierinternalstatereflection.cpp:98
namespace f4m_142afec60 {
extern const char* hkbRotateCharacterModifierInternalStateTypeInfo_f;
extern const char* DAT_146568cb8;
extern void* DAT_146568cc0;
extern void* DAT_146568cc8;
extern void* DAT_146568cd0;
extern unsigned __int64 DAT_146568cd8;
void* getVtablehkbRotateCharacterModifierInternalState_f();
void finishLoadedObjecthkbRotateCharacterModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbRotateCharacterModifierInternalState_f(void* apObject);

void init_hkbRotateCharacterModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbRotateCharacterModifierInternalState_f();
	hkbRotateCharacterModifierInternalStateTypeInfo_f = "hkbRotateCharacterModifierInternalState";
	DAT_146568cb8 = "!hkbRotateCharacterModifierInternalState";
	DAT_146568cc0 = finishLoadedObjecthkbRotateCharacterModifierInternalState_f;
	DAT_146568cc8 = cleanupLoadedObjecthkbRotateCharacterModifierInternalState_f;
	DAT_146568cd0 = pType;
	DAT_146568cd8 = 0x18;
}
}   // namespace f4m_142afec60
