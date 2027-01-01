#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dede40
// finishLoadedObjecthkbComputeWorldFromModelModifier   hkbcomputeworldfrommodelmodifierreflection.cpp:91
namespace f4m_141dede50 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbComputeWorldFromModelModifier_ctor(void* apThis);

void finishLoadedObjecthkbComputeWorldFromModelModifier_f(void* apThis)
{
	if (apThis)
		hkbComputeWorldFromModelModifier_ctor(apThis);
}
}   // namespace f4m_141dede50

// @f4 0x141dede60
// cleanupLoadedObjecthkbComputeWorldFromModelModifier   hkbcomputeworldfrommodelmodifierreflection.cpp:97
namespace f4m_141dede70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeWorldFromModelModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dede70

// @f4 0x141dede70
// getVtablehkbComputeWorldFromModelModifier   hkbcomputeworldfrommodelmodifierreflection.cpp:101
namespace f4m_141dede80 {
// src: PC_PDB_2019 0x141dede80

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbComputeWorldFromModelModifier
{
public:
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehkbComputeWorldFromModelModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbComputeWorldFromModelModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141dede80

// @f4 0x142b03e00
// `dynamic initializer for 'hkbComputeWorldFromModelModifierClass''   hkbcomputeworldfrommodelmodifierreflection.cpp:81
namespace f4m_142b03e10 {
extern unsigned char hkbComputeWorldFromModelModifierClass_Members[];
extern unsigned char hkbComputeWorldFromModelModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbComputeWorldFromModelModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbComputeWorldFromModelModifierClass()
{
    hkClass_ctor(hkbComputeWorldFromModelModifierClass_f, "hkbComputeWorldFromModelModifier", hkbModifierClass, 96, 0, 0, 0, 0, hkbComputeWorldFromModelModifierClass_Members, 3, hkbComputeWorldFromModelModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142b03e10

// @f4 0x142b03e70
// `dynamic initializer for 'hkbComputeWorldFromModelModifierTypeInfo''   hkbcomputeworldfrommodelmodifierreflection.cpp:123
namespace f4m_142b03e80 {
extern const char* hkbComputeWorldFromModelModifierTypeInfo_f;
extern const char* DAT_14656c348;
extern void* DAT_14656c350;
extern void* DAT_14656c358;
extern void* DAT_14656c360;
extern unsigned __int64 DAT_14656c368;
void* getVtablehkbComputeWorldFromModelModifier_f();
void finishLoadedObjecthkbComputeWorldFromModelModifier_f(void* apObject);
void cleanupLoadedObjecthkbComputeWorldFromModelModifier_f(void* apObject);

void init_hkbComputeWorldFromModelModifierTypeInfo()
{
	void* pType = getVtablehkbComputeWorldFromModelModifier_f();
	hkbComputeWorldFromModelModifierTypeInfo_f = "hkbComputeWorldFromModelModifier";
	DAT_14656c348 = "!hkbComputeWorldFromModelModifier";
	DAT_14656c350 = finishLoadedObjecthkbComputeWorldFromModelModifier_f;
	DAT_14656c358 = cleanupLoadedObjecthkbComputeWorldFromModelModifier_f;
	DAT_14656c360 = pType;
	DAT_14656c368 = 0x60;
}
}   // namespace f4m_142b03e80
