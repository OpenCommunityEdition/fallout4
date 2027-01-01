#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedbc0
// finishLoadedObjecthkbAlignBoneModifier   hkbalignbonemodifierreflection.cpp:113
namespace f4m_141dedbd0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbAlignBoneModifier_ctor(void* apThis);

void finishLoadedObjecthkbAlignBoneModifier_f(void* apThis)
{
	if (apThis)
		hkbAlignBoneModifier_ctor(apThis);
}
}   // namespace f4m_141dedbd0

// @f4 0x141dedbe0
// cleanupLoadedObjecthkbAlignBoneModifier   hkbalignbonemodifierreflection.cpp:119
namespace f4m_141dedbf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAlignBoneModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedbf0

// @f4 0x141dedbf0
// getVtablehkbAlignBoneModifier   hkbalignbonemodifierreflection.cpp:123
namespace f4m_141dedc00 {
// src: PC_PDB_2019 0x141dedc00

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbAlignBoneModifier
{
public:
    hkbAlignBoneModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtablehkbAlignBoneModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAlignBoneModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141dedc00

// @f4 0x142b03aa0
// `dynamic initializer for 'hkbAlignBoneModifier::Members''   hkbalignbonemodifierreflection.cpp:76
namespace f4m_142b03ab0 {
extern uint64_t hkbAlignBoneModifierAlignModeABAMEnum;
extern uint64_t DAT_14385b6d0;
extern uint64_t hkbAlignBoneModifierAlignTargetModeEnum;
extern uint64_t DAT_14385b6f8;

// src: REASONED; Copies two static values in order.
void init_Members() {
    DAT_14385b6d0 = hkbAlignBoneModifierAlignModeABAMEnum;
    DAT_14385b6f8 = hkbAlignBoneModifierAlignTargetModeEnum;
}
}   // namespace f4m_142b03ab0

// @f4 0x142b03ac0
// `dynamic initializer for 'hkbAlignBoneModifierClass''   hkbalignbonemodifierreflection.cpp:103
namespace f4m_142b03ad0 {
extern unsigned char hkbAlignBoneModifierEnums[];
extern unsigned char hkbAlignBoneModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbAlignBoneModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAlignBoneModifierClass()
{
    hkClass_ctor(hkbAlignBoneModifierClass_f, "hkbAlignBoneModifier", hkbModifierClass, 176, 0, 0, hkbAlignBoneModifierEnums, 2, hkbAlignBoneModifier_Members, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b03ad0

// @f4 0x142b03b30
// `dynamic initializer for 'hkbAlignBoneModifierTypeInfo''   hkbalignbonemodifierreflection.cpp:145
namespace f4m_142b03b40 {
extern const void* hkbAlignBoneModifierTypeInfo_f;
extern const void* DAT_14656c148;
extern void (*DAT_14656c150)();
extern void (*DAT_14656c158)();
extern void* DAT_14656c160;
extern unsigned __int64 DAT_14656c168;
extern char DAT_142e67858[];
extern char DAT_142e67870[];
void* getVtablehkbAlignBoneModifier_f();
void finishLoadedObjecthkbAlignBoneModifier_f();
void cleanupLoadedObjecthkbAlignBoneModifier_f();

void init_hkbAlignBoneModifierTypeInfo()
{
	void* pResult = getVtablehkbAlignBoneModifier_f();
	hkbAlignBoneModifierTypeInfo_f = DAT_142e67858;
	DAT_14656c148 = DAT_142e67870;
	DAT_14656c150 = finishLoadedObjecthkbAlignBoneModifier_f;
	DAT_14656c158 = cleanupLoadedObjecthkbAlignBoneModifier_f;
	DAT_14656c160 = pResult;
	DAT_14656c168 = 0xb0;
}
}   // namespace f4m_142b03b40
