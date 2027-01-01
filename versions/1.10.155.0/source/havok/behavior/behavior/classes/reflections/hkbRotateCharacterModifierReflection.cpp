#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6190
// finishLoadedObjecthkbRotateCharacterModifier   hkbrotatecharactermodifierreflection.cpp:131
namespace f4m_141de61a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbRotateCharacterModifier_ctor(void* apThis);

void finishLoadedObjecthkbRotateCharacterModifier_f(void* apThis)
{
	if (apThis)
		hkbRotateCharacterModifier_ctor(apThis);
}
}   // namespace f4m_141de61a0

// @f4 0x141de61b0
// cleanupLoadedObjecthkbRotateCharacterModifier   hkbrotatecharactermodifierreflection.cpp:137
namespace f4m_141de61c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRotateCharacterModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de61c0

// @f4 0x141de61c0
// getVtablehkbRotateCharacterModifier   hkbrotatecharactermodifierreflection.cpp:141
namespace f4m_141de61d0 {
// src: REASONED 0x141de61d0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbRotateCharacterModifier
{
public:
	hkbRotateCharacterModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbRotateCharacterModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbRotateCharacterModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de61d0

// @f4 0x142afeb10
// `dynamic initializer for 'hkbRotateCharacterModifierClass''   hkbrotatecharactermodifierreflection.cpp:121
namespace f4m_142afeb20 {
extern unsigned char hkbRotateCharacterModifier_Members[];
extern unsigned char hkbRotateCharacterModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbRotateCharacterModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbRotateCharacterModifierClass()
{
    hkClass_ctor(hkbRotateCharacterModifierClass_f, "hkbRotateCharacterModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbRotateCharacterModifier_Members, 4, hkbRotateCharacterModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142afeb20

// @f4 0x142afeb80
// `dynamic initializer for 'hkbRotateCharacterModifierTypeInfo''   hkbrotatecharactermodifierreflection.cpp:163
namespace f4m_142afeb90 {
extern const void* hkbRotateCharacterModifierTypeInfo_f;
extern const void* DAT_146568c38;
extern void (*DAT_146568c40)();
extern void (*DAT_146568c48)();
extern void* DAT_146568c50;
extern unsigned __int64 DAT_146568c58;
extern char DAT_142ddd528[];
extern char DAT_142e5a920[];
void* getVtablehkbRotateCharacterModifier_f();
void finishLoadedObjecthkbRotateCharacterModifier_f();
void cleanupLoadedObjecthkbRotateCharacterModifier_f();

void init_hkbRotateCharacterModifierTypeInfo()
{
	void* pResult = getVtablehkbRotateCharacterModifier_f();
	hkbRotateCharacterModifierTypeInfo_f = DAT_142ddd528;
	DAT_146568c38 = DAT_142e5a920;
	DAT_146568c40 = finishLoadedObjecthkbRotateCharacterModifier_f;
	DAT_146568c48 = cleanupLoadedObjecthkbRotateCharacterModifier_f;
	DAT_146568c50 = pResult;
	DAT_146568c58 = 0x80;
}
}   // namespace f4m_142afeb90
