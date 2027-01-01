#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5a60
// finishLoadedObjecthkbMoveCharacterModifier   hkbmovecharactermodifierreflection.cpp:99
namespace f4m_141de5a70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbMoveCharacterModifier_ctor(void* apThis);

void finishLoadedObjecthkbMoveCharacterModifier_f(void* apThis)
{
	if (apThis)
		hkbMoveCharacterModifier_ctor(apThis);
}
}   // namespace f4m_141de5a70

// @f4 0x141de5a80
// cleanupLoadedObjecthkbMoveCharacterModifier   hkbmovecharactermodifierreflection.cpp:105
namespace f4m_141de5a90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMoveCharacterModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5a90

// @f4 0x141de5a90
// getVtablehkbMoveCharacterModifier   hkbmovecharactermodifierreflection.cpp:109
namespace f4m_141de5aa0 {
// src: PC_PDB_2019 0x141de5aa0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbMoveCharacterModifier
{
public:
	hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbMoveCharacterModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbMoveCharacterModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de5aa0

// @f4 0x142afe140
// `dynamic initializer for 'hkbMoveCharacterModifierClass''   hkbmovecharactermodifierreflection.cpp:89
namespace f4m_142afe150 {
extern unsigned char hkbMoveCharacterModifier_Members[];
extern unsigned char hkbMoveCharacterModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbMoveCharacterModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbMoveCharacterModifierClass()
{
    hkClass_ctor(hkbMoveCharacterModifierClass_f, "hkbMoveCharacterModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbMoveCharacterModifier_Members, 2, hkbMoveCharacterModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afe150

// @f4 0x142afe1b0
// `dynamic initializer for 'hkbMoveCharacterModifierTypeInfo''   hkbmovecharactermodifierreflection.cpp:131
namespace f4m_142afe1c0 {
// init_hkbMoveCharacterModifierTypeInfo: registers a Havok behaviour modifier type in the engine's type
// registry.  // src: the strings "hkbMoveCharacterModifier" in the executable.

extern "C" {
void* getVtablehkbMoveCharacterModifier_f();
extern char finishLoadedObjecthkbMoveCharacterModifier_2;
extern char cleanupLoadedObjecthkbMoveCharacterModifier_2;
extern void* hkbMoveCharacterModifierTypeInfo_f;
extern void* DAT_1465685f8;
extern void* DAT_146568600;
extern void* DAT_146568608;
extern void* DAT_146568610;
extern void* DAT_146568618;
}

void init_hkbMoveCharacterModifierTypeInfo() {
    void* obj = getVtablehkbMoveCharacterModifier_f();
    hkbMoveCharacterModifierTypeInfo_f = (void*)"hkbMoveCharacterModifier";
    DAT_146568618 = (void*)0x80;
    DAT_1465685f8 = (void*)"!hkbMoveCharacterModifier";
    DAT_146568600 = &finishLoadedObjecthkbMoveCharacterModifier_2;
    DAT_146568608 = &cleanupLoadedObjecthkbMoveCharacterModifier_2;
    DAT_146568610 = obj;
}
}   // namespace f4m_142afe1c0
