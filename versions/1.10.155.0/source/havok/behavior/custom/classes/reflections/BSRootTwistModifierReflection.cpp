#include "f4_common.h"


// @f4 0x141df29a0
// finishLoadedObjectBSRootTwistModifier   bsroottwistmodifierreflection.cpp:129
namespace f4m_141df29b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRootTwistModifier_ctor(void* apThis);

void finishLoadedObjectBSRootTwistModifier_f(void* apThis)
{
	if (apThis)
		BSRootTwistModifier_ctor(apThis);
}
}   // namespace f4m_141df29b0

// @f4 0x141df29c0
// cleanupLoadedObjectBSRootTwistModifier   bsroottwistmodifierreflection.cpp:135
namespace f4m_141df29d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRootTwistModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df29d0

// @f4 0x141df29d0
// getVtableBSRootTwistModifier   bsroottwistmodifierreflection.cpp:139
namespace f4m_141df29e0 {
// src: PC_PDB_2019 0x141df29e0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSRootTwistModifier
{
public:
    BSRootTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x90];
};

void* getVtableBSRootTwistModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSRootTwistModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df29e0

// @f4 0x142b08b60
// `dynamic initializer for 'BSRootTwistModifier::Members''   bsroottwistmodifierreflection.cpp:80
namespace f4m_142b08b70 {
extern uint64_t BSRootTwistModifierSetTwistMethodEnum;
extern uint64_t DAT_14385e6f8;

// src: REASONED; Copies the static scalar value.
void init_Members() {
    DAT_14385e6f8 = BSRootTwistModifierSetTwistMethodEnum;
}
}   // namespace f4m_142b08b70

// @f4 0x142b08b70
// `dynamic initializer for 'BSRootTwistModifierClass''   bsroottwistmodifierreflection.cpp:119
namespace f4m_142b08b80 {
extern const char BSRootTwistModifierEnums[];
extern unsigned char BSRootTwistModifier_Default[];
extern unsigned char BSRootTwistModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSRootTwistModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSRootTwistModifierClass()
{
    hkClass_ctor(BSRootTwistModifierClass_f, "BSRootTwistModifier", hkbModifierClass, 144, 0, 0, BSRootTwistModifierEnums, 1, BSRootTwistModifier_Members, 3, BSRootTwistModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b08b80

// @f4 0x142b08bf0
// `dynamic initializer for 'BSRootTwistModifierTypeInfo''   bsroottwistmodifierreflection.cpp:161
namespace f4m_142b08c00 {
extern const void* BSRootTwistModifierTypeInfo_f;
extern const void* DAT_14656f4f8;
extern void (*DAT_14656f500)();
extern void (*DAT_14656f508)();
extern void* DAT_14656f510;
extern unsigned __int64 DAT_14656f518;
extern char DAT_142e7e6d8[];
extern char DAT_142e7e6f0[];
void* getVtableBSRootTwistModifier_f();
void finishLoadedObjectBSRootTwistModifier_f();
void cleanupLoadedObjectBSRootTwistModifier_f();

void init_BSRootTwistModifierTypeInfo()
{
	void* pResult = getVtableBSRootTwistModifier_f();
	BSRootTwistModifierTypeInfo_f = DAT_142e7e6d8;
	DAT_14656f4f8 = DAT_142e7e6f0;
	DAT_14656f500 = finishLoadedObjectBSRootTwistModifier_f;
	DAT_14656f508 = cleanupLoadedObjectBSRootTwistModifier_f;
	DAT_14656f510 = pResult;
	DAT_14656f518 = 0x90;
}
}   // namespace f4m_142b08c00
