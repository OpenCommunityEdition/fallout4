#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de49d0
// finishLoadedObjecthkbJigglerModifier   hkbjigglermodifierreflection.cpp:134
namespace f4m_141de49e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbJigglerModifier_ctor(void* apThis);

void finishLoadedObjecthkbJigglerModifier_f(void* apThis)
{
	if (apThis)
		hkbJigglerModifier_ctor(apThis);
}
}   // namespace f4m_141de49e0

// @f4 0x141de49f0
// cleanupLoadedObjecthkbJigglerModifier   hkbjigglermodifierreflection.cpp:140
namespace f4m_141de4a00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbJigglerModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4a00

// @f4 0x141de4a00
// getVtablehkbJigglerModifier   hkbjigglermodifierreflection.cpp:144
namespace f4m_141de4a10 {
// src: REASONED - constructs an hkbJigglerModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbJigglerModifier
{
public:
    hkbJigglerModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void *getVtablehkbJigglerModifier_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbJigglerModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de4a10

// @f4 0x142afd230
// `dynamic initializer for 'hkbJigglerModifier::Members''   hkbjigglermodifierreflection.cpp:82
namespace f4m_142afd240 {
extern uint64_t hkbJigglerModifierJiggleCoordinatesEnum;
extern uint64_t DAT_143858468;

void init_Members()
{
    DAT_143858468 = hkbJigglerModifierJiggleCoordinatesEnum;
}
}   // namespace f4m_142afd240

// @f4 0x142afd240
// `dynamic initializer for 'hkbJigglerModifierClass''   hkbjigglermodifierreflection.cpp:124
namespace f4m_142afd250 {
extern unsigned char hkbJigglerModifier_Default[];
extern unsigned char hkbJigglerModifierEnums[];
extern unsigned char hkbJigglerModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbJigglerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbJigglerModifierClass()
{
    hkClass_ctor(hkbJigglerModifierClass_f, "hkbJigglerModifier", hkbModifierClass, 152, 0, 0, hkbJigglerModifierEnums, 1, hkbJigglerModifier_Members, 6, hkbJigglerModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142afd250

// @f4 0x142afd2c0
// `dynamic initializer for 'hkbJigglerModifierTypeInfo''   hkbjigglermodifierreflection.cpp:166
namespace f4m_142afd2d0 {
extern const char* hkbJigglerModifierTypeInfo_f;
extern const char* DAT_146567cc8;
extern void* DAT_146567cd0;
extern void* DAT_146567cd8;
extern void* DAT_146567ce0;
extern unsigned __int64 DAT_146567ce8;
void* getVtablehkbJigglerModifier_f();
void finishLoadedObjecthkbJigglerModifier_f(void* apObject);
void cleanupLoadedObjecthkbJigglerModifier_f(void* apObject);

void init_hkbJigglerModifierTypeInfo()
{
	void* pType = getVtablehkbJigglerModifier_f();
	hkbJigglerModifierTypeInfo_f = "hkbJigglerModifier";
	DAT_146567cc8 = "!hkbJigglerModifier";
	DAT_146567cd0 = finishLoadedObjecthkbJigglerModifier_f;
	DAT_146567cd8 = cleanupLoadedObjecthkbJigglerModifier_f;
	DAT_146567ce0 = pType;
	DAT_146567ce8 = 0x98;
}
}   // namespace f4m_142afd2d0
