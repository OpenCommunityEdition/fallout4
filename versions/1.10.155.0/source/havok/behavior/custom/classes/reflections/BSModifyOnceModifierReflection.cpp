#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df19f0
// finishLoadedObjectBSModifyOnceModifier   bsmodifyoncemodifierreflection.cpp:111
namespace f4m_141df1a00 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSModifyOnceModifier_ctor(void* apThis);

void finishLoadedObjectBSModifyOnceModifier_f(void* apThis)
{
	if (apThis)
		BSModifyOnceModifier_ctor(apThis);
}
}   // namespace f4m_141df1a00

// @f4 0x141df1a10
// cleanupLoadedObjectBSModifyOnceModifier   bsmodifyoncemodifierreflection.cpp:117
namespace f4m_141df1a20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSModifyOnceModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1a20

// @f4 0x141df1a20
// getVtableBSModifyOnceModifier   bsmodifyoncemodifierreflection.cpp:121
namespace f4m_141df1a30 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x78];
};

void BSModifyOnceModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSModifyOnceModifier_f()
{
    Result result;
    BSModifyOnceModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1a30

// @f4 0x142b07c30
// `dynamic initializer for 'BSModifyOnceModifierClass''   bsmodifyoncemodifierreflection.cpp:101
namespace f4m_142b07c40 {
// init_BSModifyOnceModifierClass: static initialiser for the reflection class record of "BSModifyOnceModifier".

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char BSModifyOnceModifierClass_Members[];
extern unsigned char BSModifyOnceModifier_Default[];
extern hkClassRecord hkbModifierClass;
extern hkClassRecord BSModifyOnceModifierClass_f;

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_BSModifyOnceModifierClass()
{
    hkClass_ctor(&BSModifyOnceModifierClass_f, "BSModifyOnceModifier", &hkbModifierClass, 0x80, 0, 0, 0, 0, BSModifyOnceModifierClass_Members, 2, BSModifyOnceModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b07c40

// @f4 0x142b07ca0
// `dynamic initializer for 'BSModifyOnceModifierTypeInfo''   bsmodifyoncemodifierreflection.cpp:143
namespace f4m_142b07cb0 {
extern const void* BSModifyOnceModifierTypeInfo_f;
extern const void* DAT_14656eb38;
extern void (*DAT_14656eb40)();
extern void (*DAT_14656eb48)();
extern void* DAT_14656eb50;
extern unsigned __int64 DAT_14656eb58;
extern char DAT_142e7abd0[];
extern char DAT_142e7abe8[];
void* getVtableBSModifyOnceModifier_f();
void finishLoadedObjectBSModifyOnceModifier_f();
void cleanupLoadedObjectBSModifyOnceModifier_f();

void init_BSModifyOnceModifierTypeInfo()
{
	void* pResult = getVtableBSModifyOnceModifier_f();
	BSModifyOnceModifierTypeInfo_f = DAT_142e7abd0;
	DAT_14656eb38 = DAT_142e7abe8;
	DAT_14656eb40 = finishLoadedObjectBSModifyOnceModifier_f;
	DAT_14656eb48 = cleanupLoadedObjectBSModifyOnceModifier_f;
	DAT_14656eb50 = pResult;
	DAT_14656eb58 = 0x80;
}
}   // namespace f4m_142b07cb0
