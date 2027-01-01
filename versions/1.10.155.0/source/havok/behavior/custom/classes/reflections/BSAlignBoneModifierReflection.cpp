#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0290
// finishLoadedObjectBSAlignBoneModifier   bsalignbonemodifierreflection.cpp:260
namespace f4m_141df02a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSAlignBoneModifier_ctor(void* apThis);

void finishLoadedObjectBSAlignBoneModifier_f(void* apThis)
{
	if (apThis)
		BSAlignBoneModifier_ctor(apThis);
}
}   // namespace f4m_141df02a0

// @f4 0x141df02b0
// cleanupLoadedObjectBSAlignBoneModifier   bsalignbonemodifierreflection.cpp:266
namespace f4m_141df02c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSAlignBoneModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df02c0

// @f4 0x141df02c0
// getVtableBSAlignBoneModifier   bsalignbonemodifierreflection.cpp:270
namespace f4m_141df02d0 {
// src: REASONED - constructs a BSAlignBoneModifier on the stack (zeroed align mode) and returns the
// pointer-sized field at its start.

struct AlignMode141f5b420
{
    unsigned char m_mode;   // 0x00
};

class BSAlignBoneModifier
{
public:
    BSAlignBoneModifier(AlignMode141f5b420 mode);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *getVtableBSAlignBoneModifier_f()
{
    AlignMode141f5b420 mode = { 0 };
    BSAlignBoneModifier tmp(mode);
    return tmp.m_first;
}
}   // namespace f4m_141df02d0

// @f4 0x142b05e00
// `dynamic initializer for 'BSAlignBoneModifier::Members''   bsalignbonemodifierreflection.cpp:193
namespace f4m_142b05e10 {
extern void* BSAlignBoneModifierCONTEXTEnum;
extern void* DAT_14385c9a0;

void* init_Members()
{
    DAT_14385c9a0 = BSAlignBoneModifierCONTEXTEnum;
    return BSAlignBoneModifierCONTEXTEnum;
}
}   // namespace f4m_142b05e10

// @f4 0x142b05e10
// `dynamic initializer for 'BSAlignBoneModifierClass''   bsalignbonemodifierreflection.cpp:250
namespace f4m_142b05e20 {
extern unsigned char BSAlignBoneModifierEnums[];
extern unsigned char BSAlignBoneModifier_Default[];
extern unsigned char BSAlignBoneModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSAlignBoneModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSAlignBoneModifierClass()
{
    hkClass_ctor(BSAlignBoneModifierClass_f, "BSAlignBoneModifier", hkbModifierClass, 224, 0, 0, BSAlignBoneModifierEnums, 1, BSAlignBoneModifier_Members, 14, BSAlignBoneModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b05e20

// @f4 0x142b05e90
// `dynamic initializer for 'BSAlignBoneModifierTypeInfo''   bsalignbonemodifierreflection.cpp:292
namespace f4m_142b05ea0 {
extern const void* BSAlignBoneModifierTypeInfo_f;
extern const void* DAT_14656d828;
extern void (*DAT_14656d830)();
extern void (*DAT_14656d838)();
extern void* DAT_14656d840;
extern unsigned __int64 DAT_14656d848;
extern char DAT_142e71d60[];
extern char DAT_142e71d78[];
void* getVtableBSAlignBoneModifier_f();
void finishLoadedObjectBSAlignBoneModifier_f();
void cleanupLoadedObjectBSAlignBoneModifier_f();

void init_BSAlignBoneModifierTypeInfo()
{
	void* pResult = getVtableBSAlignBoneModifier_f();
	BSAlignBoneModifierTypeInfo_f = DAT_142e71d60;
	DAT_14656d828 = DAT_142e71d78;
	DAT_14656d830 = finishLoadedObjectBSAlignBoneModifier_f;
	DAT_14656d838 = cleanupLoadedObjectBSAlignBoneModifier_f;
	DAT_14656d840 = pResult;
	DAT_14656d848 = 0xe0;
}
}   // namespace f4m_142b05ea0
