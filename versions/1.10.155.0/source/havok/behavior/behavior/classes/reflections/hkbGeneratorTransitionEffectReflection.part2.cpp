#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de40c0
// finishLoadedObjecthkbGeneratorTransitionEffect   hkbgeneratortransitioneffectreflection.cpp:196
namespace f4m_141de40d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGeneratorTransitionEffect_ctor(void* apThis);

void finishLoadedObjecthkbGeneratorTransitionEffect_f(void* apThis)
{
	if (apThis)
		hkbGeneratorTransitionEffect_ctor(apThis);
}
}   // namespace f4m_141de40d0

// @f4 0x141de40e0
// cleanupLoadedObjecthkbGeneratorTransitionEffect   hkbgeneratortransitioneffectreflection.cpp:202
namespace f4m_141de40f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGeneratorTransitionEffect_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de40f0

// @f4 0x141de40f0
// getVtablehkbGeneratorTransitionEffect   hkbgeneratortransitioneffectreflection.cpp:206
namespace f4m_141de4100 {
// src: REASONED - constructs an hkbGeneratorTransitionEffect on the stack (zeroed finish flag) and
// returns the pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbGeneratorTransitionEffect
{
public:
    hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *getVtablehkbGeneratorTransitionEffect_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbGeneratorTransitionEffect tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de4100

// @f4 0x142afc810
// `dynamic initializer for 'hkbGeneratorTransitionEffectClass''   hkbgeneratortransitioneffectreflection.cpp:186
namespace f4m_142afc820 {
extern unsigned char hkbGeneratorTransitionEffect_Members[];
extern unsigned char hkbGeneratorTransitionEffectEnums[];
extern unsigned char hkbGeneratorTransitionEffect_Default[];
extern unsigned char hkbTransitionEffectClass[];
extern unsigned char hkbGeneratorTransitionEffectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbGeneratorTransitionEffectClass()
{
    hkClass_ctor(hkbGeneratorTransitionEffectClass_f, "hkbGeneratorTransitionEffect", hkbTransitionEffectClass, 216, 0, 0, hkbGeneratorTransitionEffectEnums, 3, hkbGeneratorTransitionEffect_Members, 15, hkbGeneratorTransitionEffect_Default, 0, 0, 3);
}
}   // namespace f4m_142afc820

// @f4 0x142afc890
// `dynamic initializer for 'hkbGeneratorTransitionEffectTypeInfo''   hkbgeneratortransitioneffectreflection.cpp:228
namespace f4m_142afc8a0 {
extern const char* hkbGeneratorTransitionEffectTypeInfo_f;
extern const char* DAT_1465676a8;
extern void* DAT_1465676b0;
extern void* DAT_1465676b8;
extern void* DAT_1465676c0;
extern unsigned __int64 DAT_1465676c8;
void* getVtablehkbGeneratorTransitionEffect_f();
void finishLoadedObjecthkbGeneratorTransitionEffect_f(void* apObject);
void cleanupLoadedObjecthkbGeneratorTransitionEffect_f(void* apObject);

void init_hkbGeneratorTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbGeneratorTransitionEffect_f();
	hkbGeneratorTransitionEffectTypeInfo_f = "hkbGeneratorTransitionEffect";
	DAT_1465676a8 = "!hkbGeneratorTransitionEffect";
	DAT_1465676b0 = finishLoadedObjecthkbGeneratorTransitionEffect_f;
	DAT_1465676b8 = cleanupLoadedObjecthkbGeneratorTransitionEffect_f;
	DAT_1465676c0 = pType;
	DAT_1465676c8 = 0xd8;
}
}   // namespace f4m_142afc8a0
