#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0e70
// finishLoadedObjectBSComputeAddBoneAnimModifier   bscomputeaddboneanimmodifierreflection.cpp:146
namespace f4m_141df0e80 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSComputeAddBoneAnimModifier_ctor(void* apThis);

void finishLoadedObjectBSComputeAddBoneAnimModifier_f(void* apThis)
{
	if (apThis)
		BSComputeAddBoneAnimModifier_ctor(apThis);
}
}   // namespace f4m_141df0e80

// @f4 0x141df0e90
// cleanupLoadedObjectBSComputeAddBoneAnimModifier   bscomputeaddboneanimmodifierreflection.cpp:152
namespace f4m_141df0ea0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSComputeAddBoneAnimModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0ea0

// @f4 0x141df0ea0
// getVtableBSComputeAddBoneAnimModifier   bscomputeaddboneanimmodifierreflection.cpp:156
namespace f4m_141df0eb0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void BSComputeAddBoneAnimModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSComputeAddBoneAnimModifier_f()
{
    Result result;
    BSComputeAddBoneAnimModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0eb0

// @f4 0x142b06810
// `dynamic initializer for 'BSComputeAddBoneAnimModifierClass''   bscomputeaddboneanimmodifierreflection.cpp:136
namespace f4m_142b06820 {
extern unsigned char BSComputeAddBoneAnimModifier_Members[];
extern unsigned char BSComputeAddBoneAnimModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSComputeAddBoneAnimModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSComputeAddBoneAnimModifierClass()
{
    hkClass_ctor(BSComputeAddBoneAnimModifierClass_f, "BSComputeAddBoneAnimModifier", hkbModifierClass, 160, 0, 0, 0, 0, BSComputeAddBoneAnimModifier_Members, 5, BSComputeAddBoneAnimModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b06820

// @f4 0x142b06880
// `dynamic initializer for 'BSComputeAddBoneAnimModifierTypeInfo''   bscomputeaddboneanimmodifierreflection.cpp:178
namespace f4m_142b06890 {
extern const void* BSComputeAddBoneAnimModifierTypeInfo_f;
extern const void* DAT_14656ded8;
extern void (*DAT_14656dee0)();
extern void (*DAT_14656dee8)();
extern void* DAT_14656def0;
extern unsigned __int64 DAT_14656def8;
extern char DAT_142e74a38[];
extern char DAT_142e74a58[];
void* getVtableBSComputeAddBoneAnimModifier_f();
void finishLoadedObjectBSComputeAddBoneAnimModifier_f();
void cleanupLoadedObjectBSComputeAddBoneAnimModifier_f();

void init_BSComputeAddBoneAnimModifierTypeInfo()
{
	void* pResult = getVtableBSComputeAddBoneAnimModifier_f();
	BSComputeAddBoneAnimModifierTypeInfo_f = DAT_142e74a38;
	DAT_14656ded8 = DAT_142e74a58;
	DAT_14656dee0 = finishLoadedObjectBSComputeAddBoneAnimModifier_f;
	DAT_14656dee8 = cleanupLoadedObjectBSComputeAddBoneAnimModifier_f;
	DAT_14656def0 = pResult;
	DAT_14656def8 = 0xa0;
}
}   // namespace f4m_142b06890
