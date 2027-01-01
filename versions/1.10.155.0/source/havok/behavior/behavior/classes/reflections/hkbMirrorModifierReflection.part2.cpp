#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de56c0
// finishLoadedObjecthkbMirrorModifier   hkbmirrormodifierreflection.cpp:97
namespace f4m_141de56d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbMirrorModifier_ctor(void* apThis);

void finishLoadedObjecthkbMirrorModifier_f(void* apThis)
{
	if (apThis)
		hkbMirrorModifier_ctor(apThis);
}
}   // namespace f4m_141de56d0

// @f4 0x141de56e0
// cleanupLoadedObjecthkbMirrorModifier   hkbmirrormodifierreflection.cpp:103
namespace f4m_141de56f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMirrorModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de56f0

// @f4 0x141de56f0
// getVtablehkbMirrorModifier   hkbmirrormodifierreflection.cpp:107
namespace f4m_141de5700 {
// src: REASONED - constructs an hkbMirrorModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbMirrorModifier
{
public:
    hkbMirrorModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0xa];    // 0x08
};

void *getVtablehkbMirrorModifier_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbMirrorModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de5700

// @f4 0x142afdd30
// `dynamic initializer for 'hkbMirrorModifierClass''   hkbmirrormodifierreflection.cpp:87
namespace f4m_142afdd40 {
extern unsigned char hkbMirrorModifierClass_Members[];
extern unsigned char hkbMirrorModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbMirrorModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbMirrorModifierClass()
{
    hkClass_ctor(hkbMirrorModifierClass_f, "hkbMirrorModifier", hkbModifierClass, 96, 0, 0, 0, 0, hkbMirrorModifierClass_Members, 1, hkbMirrorModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afdd40

// @f4 0x142afdda0
// `dynamic initializer for 'hkbMirrorModifierTypeInfo''   hkbmirrormodifierreflection.cpp:129
namespace f4m_142afddb0 {
extern const char* hkbMirrorModifierTypeInfo_f;
extern const char* DAT_146568378;
extern void* DAT_146568380;
extern void* DAT_146568388;
extern void* DAT_146568390;
extern unsigned __int64 DAT_146568398;
void* getVtablehkbMirrorModifier_f();
void finishLoadedObjecthkbMirrorModifier_f(void* apObject);
void cleanupLoadedObjecthkbMirrorModifier_f(void* apObject);

void init_hkbMirrorModifierTypeInfo()
{
	void* pType = getVtablehkbMirrorModifier_f();
	hkbMirrorModifierTypeInfo_f = "hkbMirrorModifier";
	DAT_146568378 = "!hkbMirrorModifier";
	DAT_146568380 = finishLoadedObjecthkbMirrorModifier_f;
	DAT_146568388 = cleanupLoadedObjecthkbMirrorModifier_f;
	DAT_146568390 = pType;
	DAT_146568398 = 0x60;
}
}   // namespace f4m_142afddb0
