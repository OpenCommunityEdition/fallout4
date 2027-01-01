#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1630
// finishLoadedObjectBSInterpValueModifier   bsinterpvaluemodifierreflection.cpp:138
namespace f4m_141df1640 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSInterpValueModifier_ctor(void* apThis);

void finishLoadedObjectBSInterpValueModifier_f(void* apThis)
{
	if (apThis)
		BSInterpValueModifier_ctor(apThis);
}
}   // namespace f4m_141df1640

// @f4 0x141df1650
// cleanupLoadedObjectBSInterpValueModifier   bsinterpvaluemodifierreflection.cpp:144
namespace f4m_141df1660 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSInterpValueModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1660

// @f4 0x141df1660
// getVtableBSInterpValueModifier   bsinterpvaluemodifierreflection.cpp:148
namespace f4m_141df1670 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void BSInterpValueModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSInterpValueModifier_f()
{
    Result result;
    BSInterpValueModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1670

// @f4 0x142b07570
// `dynamic initializer for 'BSInterpValueModifierClass''   bsinterpvaluemodifierreflection.cpp:128
namespace f4m_142b07580 {
extern unsigned char BSInterpValueModifierClass_Members[];
extern unsigned char BSInterpValueModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSInterpValueModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSInterpValueModifierClass()
{
    hkClass_ctor(BSInterpValueModifierClass_f, "BSInterpValueModifier", hkbModifierClass, 112, 0, 0, 0, 0, BSInterpValueModifierClass_Members, 5, BSInterpValueModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142b07580

// @f4 0x142b075e0
// `dynamic initializer for 'BSInterpValueModifierTypeInfo''   bsinterpvaluemodifierreflection.cpp:170
namespace f4m_142b075f0 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo BSInterpValueModifierTypeInfo_f;
const void* getVtableBSInterpValueModifier_f();
void finishLoadedObjectBSInterpValueModifier_2(void* object, int finishing);
void cleanupLoadedObjectBSInterpValueModifier_2(void* object);

// src: string ("BSInterpValueModifier" type info registration)
void InitTypeInfo_BSInterpValueModifier()
{
    const void* vtable = getVtableBSInterpValueModifier_f();
    BSInterpValueModifierTypeInfo_f.typeName = "BSInterpValueModifier";
    BSInterpValueModifierTypeInfo_f.scopedName = "!BSInterpValueModifier";
    BSInterpValueModifierTypeInfo_f.finishLoadedObject = finishLoadedObjectBSInterpValueModifier_2;
    BSInterpValueModifierTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjectBSInterpValueModifier_2;
    BSInterpValueModifierTypeInfo_f.vtable = vtable;
    BSInterpValueModifierTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142b075f0
