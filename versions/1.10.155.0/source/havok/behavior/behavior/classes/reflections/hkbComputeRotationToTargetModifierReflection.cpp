#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1500
// finishLoadedObjecthkbComputeRotationToTargetModifier   hkbcomputerotationtotargetmodifierreflection.cpp:179
namespace f4m_141de1510 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbComputeRotationToTargetModifier_ctor(void* apThis);

void finishLoadedObjecthkbComputeRotationToTargetModifier_f(void* apThis)
{
	if (apThis)
		hkbComputeRotationToTargetModifier_ctor(apThis);
}
}   // namespace f4m_141de1510

// @f4 0x141de1520
// cleanupLoadedObjecthkbComputeRotationToTargetModifier   hkbcomputerotationtotargetmodifierreflection.cpp:185
namespace f4m_141de1530 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationToTargetModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1530

// @f4 0x142afae30
// `dynamic initializer for 'hkbComputeRotationToTargetModifierClass''   hkbcomputerotationtotargetmodifierreflection.cpp:169
namespace f4m_142afae40 {
extern unsigned char hkbComputeRotationToTargetModifierClass_Members[];
extern unsigned char hkbComputeRotationToTargetModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbComputeRotationToTargetModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbComputeRotationToTargetModifierClass()
{
    hkClass_ctor(hkbComputeRotationToTargetModifierClass_f, "hkbComputeRotationToTargetModifier", hkbModifierClass, 208, 0, 0, 0, 0, hkbComputeRotationToTargetModifierClass_Members, 7, hkbComputeRotationToTargetModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afae40

// @f4 0x142afaea0
// `dynamic initializer for 'hkbComputeRotationToTargetModifierTypeInfo''   hkbcomputerotationtotargetmodifierreflection.cpp:211
namespace f4m_142afaeb0 {
extern const void* hkbComputeRotationToTargetModifierTypeInfo_f;
extern const void* DAT_1465666a8;
extern void (*DAT_1465666b0)();
extern void (*DAT_1465666b8)();
extern void* DAT_1465666c0;
extern unsigned __int64 DAT_1465666c8;
extern char DAT_142e4d868[];
extern char DAT_142e4d890[];
void* getVtablehkbComputeRotationToTargetModifier();
void finishLoadedObjecthkbComputeRotationToTargetModifier_f();
void cleanupLoadedObjecthkbComputeRotationToTargetModifier_f();

void init_hkbComputeRotationToTargetModifierTypeInfo()
{
	void* pResult = getVtablehkbComputeRotationToTargetModifier();
	hkbComputeRotationToTargetModifierTypeInfo_f = DAT_142e4d868;
	DAT_1465666a8 = DAT_142e4d890;
	DAT_1465666b0 = finishLoadedObjecthkbComputeRotationToTargetModifier_f;
	DAT_1465666b8 = cleanupLoadedObjecthkbComputeRotationToTargetModifier_f;
	DAT_1465666c0 = pResult;
	DAT_1465666c8 = 0xd0;
}
}   // namespace f4m_142afaeb0
