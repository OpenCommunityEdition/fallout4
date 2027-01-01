#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1860
// finishLoadedObjectBSLookAtModifier   bslookatmodifierreflection.cpp:512
namespace f4m_141df1870 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLookAtModifier_ctor(void* apThis);

void finishLoadedObjectBSLookAtModifier_f(void* apThis)
{
	if (apThis)
		BSLookAtModifier_ctor(apThis);
}
}   // namespace f4m_141df1870

// @f4 0x141df1880
// cleanupLoadedObjectBSLookAtModifier   bslookatmodifierreflection.cpp:518
namespace f4m_141df1890 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLookAtModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1890

// @f4 0x141df1890
// getVtableBSLookAtModifier   bslookatmodifierreflection.cpp:522
namespace f4m_141df18a0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x328];
};

void BSLookAtModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLookAtModifier_f()
{
    Result result;
    BSLookAtModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df18a0

// @f4 0x142b07980
// `dynamic initializer for 'BSLookAtModifierClass''   bslookatmodifierreflection.cpp:502
namespace f4m_142b07990 {
extern unsigned char BSLookAtModifierEnums[];
extern unsigned char BSLookAtModifier_Default[];
extern unsigned char BSLookAtModifierClass_Members_f[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSLookAtModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSLookAtModifierClass()
{
    hkClass_ctor(BSLookAtModifierClass_f, "BSLookAtModifier", hkbModifierClass, 816, 0, 0, BSLookAtModifierEnums, 2, BSLookAtModifierClass_Members_f, 38, BSLookAtModifier_Default, 0, 0, 5);
}
}   // namespace f4m_142b07990

// @f4 0x142b07a00
// `dynamic initializer for 'BSLookAtModifierClass_Members''   bslookatmodifierreflection.cpp:419
namespace f4m_142b07a10 {
extern uint64_t BSLookAtModifierTARGETEnum;
extern uint64_t DAT_14385dcc0;
extern uint64_t BSLookAtModifierCHARACTER_TYPEEnum;
extern uint64_t DAT_14385dd38;

// src: REASONED; Copies two static values in order.
void init_BSLookAtModifierClass_Members() {
    DAT_14385dcc0 = BSLookAtModifierTARGETEnum;
    DAT_14385dd38 = BSLookAtModifierCHARACTER_TYPEEnum;
}
}   // namespace f4m_142b07a10

// @f4 0x142b07a20
// `dynamic initializer for 'BSLookAtModifierTypeInfo''   bslookatmodifierreflection.cpp:544
namespace f4m_142b07a30 {
extern const char* BSLookAtModifierTypeInfo_f;
extern const char* DAT_14656e998;
extern void* DAT_14656e9a0;
extern void* DAT_14656e9a8;
extern void* DAT_14656e9b0;
extern unsigned __int64 DAT_14656e9b8;
void* getVtableBSLookAtModifier_f();
void finishLoadedObjectBSLookAtModifier_f(void* apObject);
void cleanupLoadedObjectBSLookAtModifier_f(void* apObject);

void init_BSLookAtModifierTypeInfo()
{
	void* pType = getVtableBSLookAtModifier_f();
	BSLookAtModifierTypeInfo_f = "BSLookAtModifier";
	DAT_14656e998 = "!BSLookAtModifier";
	DAT_14656e9a0 = finishLoadedObjectBSLookAtModifier_f;
	DAT_14656e9a8 = cleanupLoadedObjectBSLookAtModifier_f;
	DAT_14656e9b0 = pType;
	DAT_14656e9b8 = 0x330;
}
}   // namespace f4m_142b07a30
