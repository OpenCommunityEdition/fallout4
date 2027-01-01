#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0fc0
// finishLoadedObjectBSDecomposeVectorModifier   bsdecomposevectormodifierreflection.cpp:154
namespace f4m_141df0fd0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSDecomposeVectorModifier_ctor(void* apThis);

void finishLoadedObjectBSDecomposeVectorModifier_f(void* apThis)
{
	if (apThis)
		BSDecomposeVectorModifier_ctor(apThis);
}
}   // namespace f4m_141df0fd0

// @f4 0x141df0fe0
// cleanupLoadedObjectBSDecomposeVectorModifier   bsdecomposevectormodifierreflection.cpp:160
namespace f4m_141df0ff0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSDecomposeVectorModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0ff0

// @f4 0x141df0ff0
// getVtableBSDecomposeVectorModifier   bsdecomposevectormodifierreflection.cpp:164
namespace f4m_141df1000 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x78];
};

void BSDecomposeVectorModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDecomposeVectorModifier_f()
{
    Result result;
    BSDecomposeVectorModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1000

// @f4 0x142b06aa0
// `dynamic initializer for 'BSDecomposeVectorModifierClass''   bsdecomposevectormodifierreflection.cpp:144
namespace f4m_142b06ab0 {
extern unsigned char BSDecomposeVectorModifierClass_Members[];
extern unsigned char BSDecomposeVectorModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSDecomposeVectorModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSDecomposeVectorModifierClass()
{
    hkClass_ctor(BSDecomposeVectorModifierClass_f, "BSDecomposeVectorModifier", hkbModifierClass, 128, 0, 0, 0, 0, BSDecomposeVectorModifierClass_Members, 5, BSDecomposeVectorModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142b06ab0

// @f4 0x142b06b10
// `dynamic initializer for 'BSDecomposeVectorModifierTypeInfo''   bsdecomposevectormodifierreflection.cpp:186
namespace f4m_142b06b20 {
extern const void* BSDecomposeVectorModifierTypeInfo_f;
extern const void* DAT_14656e058;
extern void (*DAT_14656e060)();
extern void (*DAT_14656e068)();
extern void* DAT_14656e070;
extern unsigned __int64 DAT_14656e078;
extern char DAT_142e75618[];
extern char DAT_142e75638[];
void* getVtableBSDecomposeVectorModifier_f();
void finishLoadedObjectBSDecomposeVectorModifier_f();
void cleanupLoadedObjectBSDecomposeVectorModifier_f();

void init_BSDecomposeVectorModifierTypeInfo()
{
	void* pResult = getVtableBSDecomposeVectorModifier_f();
	BSDecomposeVectorModifierTypeInfo_f = DAT_142e75618;
	DAT_14656e058 = DAT_142e75638;
	DAT_14656e060 = finishLoadedObjectBSDecomposeVectorModifier_f;
	DAT_14656e068 = cleanupLoadedObjectBSDecomposeVectorModifier_f;
	DAT_14656e070 = pResult;
	DAT_14656e078 = 0x80;
}
}   // namespace f4m_142b06b20
