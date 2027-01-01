#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0610
// finishLoadedObjectBSAssignVariablesModifier   bsassignvariablesmodifierreflection.cpp:757
namespace f4m_141df0620 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSAssignVariablesModifier_ctor(void* apThis);

void finishLoadedObjectBSAssignVariablesModifier_f(void* apThis)
{
	if (apThis)
		BSAssignVariablesModifier_ctor(apThis);
}
}   // namespace f4m_141df0620

// @f4 0x141df0630
// cleanupLoadedObjectBSAssignVariablesModifier   bsassignvariablesmodifierreflection.cpp:763
namespace f4m_141df0640 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSAssignVariablesModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0640

// @f4 0x141df0640
// getVtableBSAssignVariablesModifier   bsassignvariablesmodifierreflection.cpp:767
namespace f4m_141df0650 {
// src: PC_PDB_2019 0x141df0650

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class BSAssignVariablesModifier
{
public:
    BSAssignVariablesModifier(hkFinishLoadedObjectFlag flag);

private:
    uint8_t m_body[0x118];
};

const void* getVtableBSAssignVariablesModifier()
{
    BSAssignVariablesModifier u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df0650

// @f4 0x142b06040
// `dynamic initializer for 'BSAssignVariablesModifierClass''   bsassignvariablesmodifierreflection.cpp:747
namespace f4m_142b06050 {
extern unsigned char BSAssignVariablesModifierClass_Members[];
extern unsigned char BSAssignVariablesModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSAssignVariablesModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSAssignVariablesModifierClass()
{
    hkClass_ctor(BSAssignVariablesModifierClass_f, "BSAssignVariablesModifier", hkbModifierClass, 280, 0, 0, 0, 0, BSAssignVariablesModifierClass_Members, 48, BSAssignVariablesModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b06050

// @f4 0x142b060b0
// `dynamic initializer for 'BSAssignVariablesModifierTypeInfo''   bsassignvariablesmodifierreflection.cpp:789
namespace f4m_142b060c0 {
extern const char* BSAssignVariablesModifierTypeInfo_f;
extern const char* DAT_14656d9d8;
extern void* DAT_14656d9e0;
extern void* DAT_14656d9e8;
extern void* DAT_14656d9f0;
extern unsigned __int64 DAT_14656d9f8;
void* getVtableBSAssignVariablesModifier_f();
void finishLoadedObjectBSAssignVariablesModifier_f(void* apObject);
void cleanupLoadedObjectBSAssignVariablesModifier_f(void* apObject);

void init_BSAssignVariablesModifierTypeInfo()
{
	void* pType = getVtableBSAssignVariablesModifier_f();
	BSAssignVariablesModifierTypeInfo_f = "BSAssignVariablesModifier";
	DAT_14656d9d8 = "!BSAssignVariablesModifier";
	DAT_14656d9e0 = finishLoadedObjectBSAssignVariablesModifier_f;
	DAT_14656d9e8 = cleanupLoadedObjectBSAssignVariablesModifier_f;
	DAT_14656d9f0 = pType;
	DAT_14656d9f8 = 0x118;
}
}   // namespace f4m_142b060c0
