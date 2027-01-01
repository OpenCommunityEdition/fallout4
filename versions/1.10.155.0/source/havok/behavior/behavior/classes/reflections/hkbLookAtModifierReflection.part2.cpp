#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5140
// finishLoadedObjecthkbLookAtModifier   hkblookatmodifierreflection.cpp:343
namespace f4m_141de5150 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbLookAtModifier_ctor(void* apThis);

void finishLoadedObjecthkbLookAtModifier_f(void* apThis)
{
	if (apThis)
		hkbLookAtModifier_ctor(apThis);
}
}   // namespace f4m_141de5150

// @f4 0x141de5160
// cleanupLoadedObjecthkbLookAtModifier   hkblookatmodifierreflection.cpp:349
namespace f4m_141de5170 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLookAtModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5170

// @f4 0x141de5170
// getVtablehkbLookAtModifier   hkblookatmodifierreflection.cpp:353
namespace f4m_141de5180 {
void hkbLookAtModifier_ctor(void* pObject, int flag);

void* getVtablehkbLookAtModifier_f()
{
    char object[0x100];
    hkbLookAtModifier_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de5180

// @f4 0x142afd840
// `dynamic initializer for 'hkbLookAtModifierClass''   hkblookatmodifierreflection.cpp:333
namespace f4m_142afd850 {
extern unsigned char hkbLookAtModifier_Members[];
extern const char hkbLookAtModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbLookAtModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbLookAtModifierClass()
{
    hkClass_ctor(hkbLookAtModifierClass_f, "hkbLookAtModifier", hkbModifierClass, 256, 0, 0, 0, 0, hkbLookAtModifier_Members, 20, hkbLookAtModifier_Default, 0, 0, 3);
}
}   // namespace f4m_142afd850

// @f4 0x142afd8b0
// `dynamic initializer for 'hkbLookAtModifierTypeInfo''   hkblookatmodifierreflection.cpp:375
namespace f4m_142afd8c0 {
extern const void* hkbLookAtModifierTypeInfo_f;
extern const void* DAT_146568078;
extern void (*DAT_146568080)();
extern void (*DAT_146568088)();
extern void* DAT_146568090;
extern unsigned __int64 DAT_146568098;
extern char DAT_142ddc1c0[];
extern char DAT_142e58460[];
void* getVtablehkbLookAtModifier_f();
void finishLoadedObjecthkbLookAtModifier_f();
void cleanupLoadedObjecthkbLookAtModifier_f();

void init_hkbLookAtModifierTypeInfo()
{
	void* pResult = getVtablehkbLookAtModifier_f();
	hkbLookAtModifierTypeInfo_f = DAT_142ddc1c0;
	DAT_146568078 = DAT_142e58460;
	DAT_146568080 = finishLoadedObjecthkbLookAtModifier_f;
	DAT_146568088 = cleanupLoadedObjecthkbLookAtModifier_f;
	DAT_146568090 = pResult;
	DAT_146568098 = 0x100;
}
}   // namespace f4m_142afd8c0
