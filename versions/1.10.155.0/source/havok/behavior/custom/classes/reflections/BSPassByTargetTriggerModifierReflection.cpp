#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1df0
// finishLoadedObjectBSPassByTargetTriggerModifier   bspassbytargettriggermodifierreflection.cpp:141
namespace f4m_141df1e00 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSPassByTargetTriggerModifier_ctor(void* apThis);

void finishLoadedObjectBSPassByTargetTriggerModifier_f(void* apThis)
{
	if (apThis)
		BSPassByTargetTriggerModifier_ctor(apThis);
}
}   // namespace f4m_141df1e00

// @f4 0x141df1e10
// cleanupLoadedObjectBSPassByTargetTriggerModifier   bspassbytargettriggermodifierreflection.cpp:147
namespace f4m_141df1e20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSPassByTargetTriggerModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1e20

// @f4 0x141df1e20
// getVtableBSPassByTargetTriggerModifier   bspassbytargettriggermodifierreflection.cpp:151
namespace f4m_141df1e30 {
// src: PC_PDB_2019 0x141df1e30

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSPassByTargetTriggerModifier
{
public:
    BSPassByTargetTriggerModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtableBSPassByTargetTriggerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSPassByTargetTriggerModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df1e30

// @f4 0x142b07ff0
// `dynamic initializer for 'BSPassByTargetTriggerModifierClass''   bspassbytargettriggermodifierreflection.cpp:131
namespace f4m_142b08000 {
extern unsigned char BSPassByTargetTriggerModifier_Default[];
extern unsigned char BSPassByTargetTriggerModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSPassByTargetTriggerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSPassByTargetTriggerModifierClass()
{
    hkClass_ctor(BSPassByTargetTriggerModifierClass_f, "BSPassByTargetTriggerModifier", hkbModifierClass, 176, 0, 0, 0, 0, BSPassByTargetTriggerModifierClass_Members, 5, BSPassByTargetTriggerModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b08000

// @f4 0x142b08060
// `dynamic initializer for 'BSPassByTargetTriggerModifierTypeInfo''   bspassbytargettriggermodifierreflection.cpp:173
namespace f4m_142b08070 {
extern const void* BSPassByTargetTriggerModifierTypeInfo_f;
extern const void* DAT_14656ed88;
extern void (*DAT_14656ed90)();
extern void (*DAT_14656ed98)();
extern void* DAT_14656eda0;
extern unsigned __int64 DAT_14656eda8;
extern char DAT_142e7baf8[];
extern char DAT_142e7bb18[];
void* getVtableBSPassByTargetTriggerModifier_f();
void finishLoadedObjectBSPassByTargetTriggerModifier_f();
void cleanupLoadedObjectBSPassByTargetTriggerModifier_f();

void init_BSPassByTargetTriggerModifierTypeInfo()
{
	void* pResult = getVtableBSPassByTargetTriggerModifier_f();
	BSPassByTargetTriggerModifierTypeInfo_f = DAT_142e7baf8;
	DAT_14656ed88 = DAT_142e7bb18;
	DAT_14656ed90 = finishLoadedObjectBSPassByTargetTriggerModifier_f;
	DAT_14656ed98 = cleanupLoadedObjectBSPassByTargetTriggerModifier_f;
	DAT_14656eda0 = pResult;
	DAT_14656eda8 = 0xb0;
}
}   // namespace f4m_142b08070
