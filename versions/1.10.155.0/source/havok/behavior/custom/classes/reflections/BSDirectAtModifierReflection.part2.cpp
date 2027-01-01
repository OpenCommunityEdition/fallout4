#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df10f0
// finishLoadedObjectBSDirectAtModifier   bsdirectatmodifierreflection.cpp:567
namespace f4m_141df1100 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSDirectAtModifier_ctor(void* apThis);

void finishLoadedObjectBSDirectAtModifier_f(void* apThis)
{
	if (apThis)
		BSDirectAtModifier_ctor(apThis);
}
}   // namespace f4m_141df1100

// @f4 0x141df1110
// cleanupLoadedObjectBSDirectAtModifier   bsdirectatmodifierreflection.cpp:573
namespace f4m_141df1120 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSDirectAtModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1120

// @f4 0x141df1120
// getVtableBSDirectAtModifier   bsdirectatmodifierreflection.cpp:577
namespace f4m_141df1130 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x1a8];
};

void BSDirectAtModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDirectAtModifier_f()
{
    Result result;
    BSDirectAtModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1130

// @f4 0x142b06cb0
// `dynamic initializer for 'BSDirectAtModifier::Members''   bsdirectatmodifierreflection.cpp:460
namespace f4m_142b06cc0 {
extern uint64_t BSDirectAtModifierTARGETEnum;
extern uint64_t DAT_14385d288;
extern uint64_t BSDirectAtModifierCONTEXTEnum;
extern uint64_t DAT_14385d2b0;

// src: REASONED; Copies two static values in order.
void init_Members() {
    DAT_14385d288 = BSDirectAtModifierTARGETEnum;
    DAT_14385d2b0 = BSDirectAtModifierCONTEXTEnum;
}
}   // namespace f4m_142b06cc0

// @f4 0x142b06cd0
// `dynamic initializer for 'BSDirectAtModifierClass''   bsdirectatmodifierreflection.cpp:557
namespace f4m_142b06ce0 {
extern unsigned char BSDirectAtModifierEnums[];
extern unsigned char BSDirectAtModifier_Default[];
extern unsigned char BSDirectAtModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSDirectAtModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSDirectAtModifierClass()
{
    hkClass_ctor(BSDirectAtModifierClass_f, "BSDirectAtModifier", hkbModifierClass, 432, 0, 0, BSDirectAtModifierEnums, 2, BSDirectAtModifier_Members, 45, BSDirectAtModifier_Default, 0, 0, 3);
}
}   // namespace f4m_142b06ce0

// @f4 0x142b06d50
// `dynamic initializer for 'BSDirectAtModifierTypeInfo''   bsdirectatmodifierreflection.cpp:599
namespace f4m_142b06d60 {
extern const char* BSDirectAtModifierTypeInfo_f;
extern const char* DAT_14656e1a8;
extern void* DAT_14656e1b0;
extern void* DAT_14656e1b8;
extern void* DAT_14656e1c0;
extern unsigned __int64 DAT_14656e1c8;
void* getVtableBSDirectAtModifier_f();
void finishLoadedObjectBSDirectAtModifier_f(void* apObject);
void cleanupLoadedObjectBSDirectAtModifier_f(void* apObject);

void init_BSDirectAtModifierTypeInfo()
{
	void* pType = getVtableBSDirectAtModifier_f();
	BSDirectAtModifierTypeInfo_f = "BSDirectAtModifier";
	DAT_14656e1a8 = "!BSDirectAtModifier";
	DAT_14656e1b0 = finishLoadedObjectBSDirectAtModifier_f;
	DAT_14656e1b8 = cleanupLoadedObjectBSDirectAtModifier_f;
	DAT_14656e1c0 = pType;
	DAT_14656e1c8 = 0x1b0;
}
}   // namespace f4m_142b06d60
