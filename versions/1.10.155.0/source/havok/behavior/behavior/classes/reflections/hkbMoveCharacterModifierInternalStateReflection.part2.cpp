#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5ad0
// finishLoadedObjecthkbMoveCharacterModifierInternalState   hkbmovecharactermodifierinternalstatereflection.cpp:66
namespace f4m_141de5ae0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e596c0;

void finishLoadedObjecthkbMoveCharacterModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e596c0;
    }
}
}   // namespace f4m_141de5ae0

// @f4 0x141de5af0
// cleanupLoadedObjecthkbMoveCharacterModifierInternalState   hkbmovecharactermodifierinternalstatereflection.cpp:72
namespace f4m_141de5b00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMoveCharacterModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5b00

// @f4 0x141de5b00
// getVtablehkbMoveCharacterModifierInternalState   hkbmovecharactermodifierinternalstatereflection.cpp:76
namespace f4m_141de5b10 {
extern unsigned char DAT_142e596c0[];

void* getVtablehkbMoveCharacterModifierInternalState_f()
{
    return DAT_142e596c0;
}
}   // namespace f4m_141de5b10

// @f4 0x142afe210
// `dynamic initializer for 'hkbMoveCharacterModifierInternalStateClass''   hkbmovecharactermodifierinternalstatereflection.cpp:56
namespace f4m_142afe220 {
extern unsigned char hkbMoveCharacterModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbMoveCharacterModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbMoveCharacterModifierInternalStateClass()
{
    hkClass_ctor(hkbMoveCharacterModifierInternalStateClass_f, "hkbMoveCharacterModifierInternalState", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hkbMoveCharacterModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afe220

// @f4 0x142afe280
// `dynamic initializer for 'hkbMoveCharacterModifierInternalStateTypeInfo''   hkbmovecharactermodifierinternalstatereflection.cpp:98
namespace f4m_142afe290 {
extern const char* hkbMoveCharacterModifierInternalStateTypeInfo_f;
extern const char* DAT_146568678;
extern void* DAT_146568680;
extern void* DAT_146568688;
extern void* DAT_146568690;
extern unsigned __int64 DAT_146568698;
void* getVtablehkbMoveCharacterModifierInternalState_f();
void finishLoadedObjecthkbMoveCharacterModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbMoveCharacterModifierInternalState_f(void* apObject);

void init_hkbMoveCharacterModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbMoveCharacterModifierInternalState_f();
	hkbMoveCharacterModifierInternalStateTypeInfo_f = "hkbMoveCharacterModifierInternalState";
	DAT_146568678 = "!hkbMoveCharacterModifierInternalState";
	DAT_146568680 = finishLoadedObjecthkbMoveCharacterModifierInternalState_f;
	DAT_146568688 = cleanupLoadedObjecthkbMoveCharacterModifierInternalState_f;
	DAT_146568690 = pType;
	DAT_146568698 = 0x18;
}
}   // namespace f4m_142afe290
