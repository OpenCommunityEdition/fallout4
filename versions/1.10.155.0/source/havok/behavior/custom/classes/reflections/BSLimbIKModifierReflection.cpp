#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1780
// finishLoadedObjectBSLimbIKModifier   bslimbikmodifierreflection.cpp:178
namespace f4m_141df1790 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLimbIKModifier_ctor(void* apThis);

void finishLoadedObjectBSLimbIKModifier_f(void* apThis)
{
	if (apThis)
		BSLimbIKModifier_ctor(apThis);
}
}   // namespace f4m_141df1790

// @f4 0x141df17a0
// cleanupLoadedObjectBSLimbIKModifier   bslimbikmodifierreflection.cpp:184
namespace f4m_141df17b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLimbIKModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df17b0

// @f4 0x141df17b0
// getVtableBSLimbIKModifier   bslimbikmodifierreflection.cpp:188
namespace f4m_141df17c0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x78];
};

void BSLimbIKModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLimbIKModifier_f()
{
    Result result;
    BSLimbIKModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df17c0

// @f4 0x142b077e0
// `dynamic initializer for 'BSLimbIKModifierClass''   bslimbikmodifierreflection.cpp:168
namespace f4m_142b077f0 {
extern unsigned char BSLimbIKModifier_Members[];
extern const char BSLimbIKModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSLimbIKModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_BSLimbIKModifierClass()
{
    hkClass_ctor(BSLimbIKModifierClass_f, "BSLimbIKModifier", hkbModifierClass, 128, 0, 0, 0, 0, BSLimbIKModifier_Members, 9, BSLimbIKModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142b077f0

// @f4 0x142b07850
// `dynamic initializer for 'BSLimbIKModifierTypeInfo''   bslimbikmodifierreflection.cpp:210
namespace f4m_142b07860 {
extern const void* BSLimbIKModifierTypeInfo_f;
extern const void* DAT_14656e898;
extern void (*DAT_14656e8a0)();
extern void (*DAT_14656e8a8)();
extern void* DAT_14656e8b0;
extern unsigned __int64 DAT_14656e8b8;
extern char DAT_142e793f8[];
extern char DAT_142e79410[];
void* getVtableBSLimbIKModifier_f();
void finishLoadedObjectBSLimbIKModifier_f();
void cleanupLoadedObjectBSLimbIKModifier_f();

void init_BSLimbIKModifierTypeInfo()
{
	void* pResult = getVtableBSLimbIKModifier_f();
	BSLimbIKModifierTypeInfo_f = DAT_142e793f8;
	DAT_14656e898 = DAT_142e79410;
	DAT_14656e8a0 = finishLoadedObjectBSLimbIKModifier_f;
	DAT_14656e8a8 = cleanupLoadedObjectBSLimbIKModifier_f;
	DAT_14656e8b0 = pResult;
	DAT_14656e8b8 = 0x80;
}
}   // namespace f4m_142b07860
