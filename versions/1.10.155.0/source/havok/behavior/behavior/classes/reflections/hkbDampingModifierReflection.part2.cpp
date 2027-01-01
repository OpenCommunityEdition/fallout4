#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de16a0
// finishLoadedObjecthkbDampingModifier   hkbdampingmodifierreflection.cpp:273
namespace f4m_141de16b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbDampingModifier_ctor(void* apThis);

void finishLoadedObjecthkbDampingModifier_f(void* apThis)
{
	if (apThis)
		hkbDampingModifier_ctor(apThis);
}
}   // namespace f4m_141de16b0

// @f4 0x141de16c0
// cleanupLoadedObjecthkbDampingModifier   hkbdampingmodifierreflection.cpp:279
namespace f4m_141de16d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDampingModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de16d0

// @f4 0x141de16d0
// getVtablehkbDampingModifier   hkbdampingmodifierreflection.cpp:283
namespace f4m_141de16e0 {
void hkbDampingModifier_ctor(void* out, int value);

void* getVtablehkbDampingModifier_f()
{
    uint8_t buffer[0xb8];
    hkbDampingModifier_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de16e0

// @f4 0x142afafd0
// `dynamic initializer for 'hkbDampingModifierClass''   hkbdampingmodifierreflection.cpp:263
namespace f4m_142afafe0 {
extern unsigned char hkbDampingModifier_Members[];
extern const char hkbDampingModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbDampingModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbDampingModifierClass()
{
    hkClass_ctor(hkbDampingModifierClass_f, "hkbDampingModifier", hkbModifierClass, 192, 0, 0, 0, 0, hkbDampingModifier_Members, 13, hkbDampingModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142afafe0

// @f4 0x142afb040
// `dynamic initializer for 'hkbDampingModifierTypeInfo''   hkbdampingmodifierreflection.cpp:305
namespace f4m_142afb050 {
extern const char* hkbDampingModifierTypeInfo_f;
extern const char* DAT_1465667a8;
extern void* DAT_1465667b0;
extern void* DAT_1465667b8;
extern void* DAT_1465667c0;
extern unsigned __int64 DAT_1465667c8;
void* getVtablehkbDampingModifier_f();
void finishLoadedObjecthkbDampingModifier_f(void* apObject);
void cleanupLoadedObjecthkbDampingModifier_f(void* apObject);

void init_hkbDampingModifierTypeInfo()
{
	void* pType = getVtablehkbDampingModifier_f();
	hkbDampingModifierTypeInfo_f = "hkbDampingModifier";
	DAT_1465667a8 = "!hkbDampingModifier";
	DAT_1465667b0 = finishLoadedObjecthkbDampingModifier_f;
	DAT_1465667b8 = cleanupLoadedObjecthkbDampingModifier_f;
	DAT_1465667c0 = pType;
	DAT_1465667c8 = 0xc0;
}
}   // namespace f4m_142afb050
