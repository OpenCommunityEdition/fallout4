#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5c00
// finishLoadedObjecthkbParametricMotionGenerator   hkbparametricmotiongeneratorreflection.cpp:124
namespace f4m_141de5c10 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbParametricMotionGenerator_ctor(void* apThis);

void finishLoadedObjecthkbParametricMotionGenerator_f(void* apThis)
{
	if (apThis)
		hkbParametricMotionGenerator_ctor(apThis);
}
}   // namespace f4m_141de5c10

// @f4 0x141de5c20
// cleanupLoadedObjecthkbParametricMotionGenerator   hkbparametricmotiongeneratorreflection.cpp:130
namespace f4m_141de5c30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbParametricMotionGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5c30

// @f4 0x141de5c30
// getVtablehkbParametricMotionGenerator   hkbparametricmotiongeneratorreflection.cpp:134
namespace f4m_141de5c40 {
void hkbParametricMotionGenerator_ctor(void* buffer, uint32_t flags);

void* getVtablehkbParametricMotionGenerator_f()
{
    uint8_t buffer[0xF0];
    hkbParametricMotionGenerator_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de5c40

// @f4 0x142afe2e0
// `dynamic initializer for 'hkbParametricMotionGenerator::Members''   hkbparametricmotiongeneratorreflection.cpp:71
namespace f4m_142afe2f0 {
extern uint64_t hkbParametricMotionGeneratorMotionSpaceTypeEnum;
extern uint64_t DAT_143858af0;

void init_Members()
{
    DAT_143858af0 = hkbParametricMotionGeneratorMotionSpaceTypeEnum;
}
}   // namespace f4m_142afe2f0

// @f4 0x142afe2f0
// `dynamic initializer for 'hkbParametricMotionGeneratorClass''   hkbparametricmotiongeneratorreflection.cpp:114
namespace f4m_142afe300 {
extern unsigned char hkbParametricMotionGenerator_Default[];
extern unsigned char hkbParametricMotionGeneratorEnums[];
extern unsigned char hkbParametricMotionGenerator_Members[];
extern unsigned char hkbProceduralBlenderGeneratorClass[];
extern unsigned char hkbParametricMotionGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbParametricMotionGeneratorClass()
{
    hkClass_ctor(hkbParametricMotionGeneratorClass_f, "hkbParametricMotionGenerator", hkbProceduralBlenderGeneratorClass, 240, 0, 0, hkbParametricMotionGeneratorEnums, 1, hkbParametricMotionGenerator_Members, 7, hkbParametricMotionGenerator_Default, 0, 0, 2);
}
}   // namespace f4m_142afe300

// @f4 0x142afe370
// `dynamic initializer for 'hkbParametricMotionGeneratorTypeInfo''   hkbparametricmotiongeneratorreflection.cpp:156
namespace f4m_142afe380 {
extern const void* hkbParametricMotionGeneratorTypeInfo_f;
extern const void* DAT_1465686f8;
extern void (*DAT_146568700)();
extern void (*DAT_146568708)();
extern void* DAT_146568710;
extern unsigned __int64 DAT_146568718;
extern char DAT_142e599b0[];
extern char DAT_142e599d0[];
void* getVtablehkbParametricMotionGenerator_f();
void finishLoadedObjecthkbParametricMotionGenerator_f();
void cleanupLoadedObjecthkbParametricMotionGenerator_f();

void init_hkbParametricMotionGeneratorTypeInfo()
{
	void* pResult = getVtablehkbParametricMotionGenerator_f();
	hkbParametricMotionGeneratorTypeInfo_f = DAT_142e599b0;
	DAT_1465686f8 = DAT_142e599d0;
	DAT_146568700 = finishLoadedObjecthkbParametricMotionGenerator_f;
	DAT_146568708 = cleanupLoadedObjecthkbParametricMotionGenerator_f;
	DAT_146568710 = pResult;
	DAT_146568718 = 0xf0;
}
}   // namespace f4m_142afe380
