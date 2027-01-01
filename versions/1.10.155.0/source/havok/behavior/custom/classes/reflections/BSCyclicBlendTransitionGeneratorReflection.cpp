#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0f50
// finishLoadedObjectBSCyclicBlendTransitionGenerator   bscyclicblendtransitiongeneratorreflection.cpp:216
namespace f4m_141df0f60 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSCyclicBlendTransitionGenerator_ctor(void* apThis);

void finishLoadedObjectBSCyclicBlendTransitionGenerator_f(void* apThis)
{
	if (apThis)
		BSCyclicBlendTransitionGenerator_ctor(apThis);
}
}   // namespace f4m_141df0f60

// @f4 0x141df0f70
// cleanupLoadedObjectBSCyclicBlendTransitionGenerator   bscyclicblendtransitiongeneratorreflection.cpp:222
namespace f4m_141df0f80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSCyclicBlendTransitionGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0f80

// @f4 0x141df0f80
// getVtableBSCyclicBlendTransitionGenerator   bscyclicblendtransitiongeneratorreflection.cpp:226
namespace f4m_141df0f90 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x118];
};

void BSCyclicBlendTransitionGenerator_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSCyclicBlendTransitionGenerator_f()
{
    Result result;
    BSCyclicBlendTransitionGenerator_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0f90

// @f4 0x142b069b0
// `dynamic initializer for 'BSCyclicBlendTransitionGenerator::Members''   bscyclicblendtransitiongeneratorreflection.cpp:163
namespace f4m_142b069c0 {
extern void* hkbBlendCurveUtilsBlendCurveEnum;
extern void* DAT_14385d128;

void* init_Members()
{
    DAT_14385d128 = hkbBlendCurveUtilsBlendCurveEnum;
    return hkbBlendCurveUtilsBlendCurveEnum;
}
}   // namespace f4m_142b069c0

// @f4 0x142b069c0
// `dynamic initializer for 'BSCyclicBlendTransitionGeneratorClass''   bscyclicblendtransitiongeneratorreflection.cpp:206
namespace f4m_142b069d0 {
extern unsigned char BSCyclicBlendTransitionGeneratorEnums[];
extern unsigned char BSCyclicBlendTransitionGenerator_Default[];
extern unsigned char BSCyclicBlendTransitionGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char BSCyclicBlendTransitionGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSCyclicBlendTransitionGeneratorClass()
{
    hkClass_ctor(BSCyclicBlendTransitionGeneratorClass_f, "BSCyclicBlendTransitionGenerator", hkbGeneratorClass, 288, 0, 0, BSCyclicBlendTransitionGeneratorEnums, 1, BSCyclicBlendTransitionGenerator_Members, 12, BSCyclicBlendTransitionGenerator_Default, 0, 0, 1);
}
}   // namespace f4m_142b069d0

// @f4 0x142b06a40
// `dynamic initializer for 'BSCyclicBlendTransitionGeneratorTypeInfo''   bscyclicblendtransitiongeneratorreflection.cpp:248
namespace f4m_142b06a50 {
extern const void* BSCyclicBlendTransitionGeneratorTypeInfo_f;
extern const void* DAT_14656dfd8;
extern void (*DAT_14656dfe0)();
extern void (*DAT_14656dfe8)();
extern void* DAT_14656dff0;
extern unsigned __int64 DAT_14656dff8;
extern char DAT_142e75298[];
extern char DAT_142e752c0[];
void* getVtableBSCyclicBlendTransitionGenerator_f();
void finishLoadedObjectBSCyclicBlendTransitionGenerator_f();
void cleanupLoadedObjectBSCyclicBlendTransitionGenerator_f();

void init_BSCyclicBlendTransitionGeneratorTypeInfo()
{
	void* pResult = getVtableBSCyclicBlendTransitionGenerator_f();
	BSCyclicBlendTransitionGeneratorTypeInfo_f = DAT_142e75298;
	DAT_14656dfd8 = DAT_142e752c0;
	DAT_14656dfe0 = finishLoadedObjectBSCyclicBlendTransitionGenerator_f;
	DAT_14656dfe8 = cleanupLoadedObjectBSCyclicBlendTransitionGenerator_f;
	DAT_14656dff0 = pResult;
	DAT_14656dff8 = 0x120;
}
}   // namespace f4m_142b06a50
