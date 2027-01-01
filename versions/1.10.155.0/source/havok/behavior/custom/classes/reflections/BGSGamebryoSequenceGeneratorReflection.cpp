#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df01b0
// finishLoadedObjectBGSGamebryoSequenceGenerator   bgsgamebryosequencegeneratorreflection.cpp:184
namespace f4m_141df01c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BGSGamebryoSequenceGenerator_ctor(void* apThis);

void finishLoadedObjectBGSGamebryoSequenceGenerator_f(void* apThis)
{
	if (apThis)
		BGSGamebryoSequenceGenerator_ctor(apThis);
}
}   // namespace f4m_141df01c0

// @f4 0x141df01d0
// cleanupLoadedObjectBGSGamebryoSequenceGenerator   bgsgamebryosequencegeneratorreflection.cpp:190
namespace f4m_141df01e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBGSGamebryoSequenceGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df01e0

// @f4 0x141df01e0
// getVtableBGSGamebryoSequenceGenerator   bgsgamebryosequencegeneratorreflection.cpp:194
namespace f4m_141df01f0 {
void BGSGamebryoSequenceGenerator_ctor(void* out, int value);

void* getVtableBGSGamebryoSequenceGenerator_f()
{
    uint8_t buffer[0xb8];
    BGSGamebryoSequenceGenerator_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141df01f0

// @f4 0x142b05c30
// `dynamic initializer for 'BGSGamebryoSequenceGenerator::Members''   bgsgamebryosequencegeneratorreflection.cpp:130
namespace f4m_142b05c40 {
extern uint64_t BGSGamebryoSequenceGeneratorBlendModeFunctionEnum;
extern uint64_t DAT_14385c828;
extern uint64_t BGSGamebryoSequenceGeneratorUseTimeVariableEnum;
extern uint64_t DAT_14385c878;

// src: REASONED; Copies two static values in order.
void init_Members() {
    DAT_14385c828 = BGSGamebryoSequenceGeneratorBlendModeFunctionEnum;
    DAT_14385c878 = BGSGamebryoSequenceGeneratorUseTimeVariableEnum;
}
}   // namespace f4m_142b05c40

// @f4 0x142b05c50
// `dynamic initializer for 'BGSGamebryoSequenceGeneratorClass''   bgsgamebryosequencegeneratorreflection.cpp:174
namespace f4m_142b05c60 {
extern unsigned char BGSGamebryoSequenceGeneratorEnums[];
extern unsigned char BGSGamebryoSequenceGenerator_Default[];
extern unsigned char BGSGamebryoSequenceGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char BGSGamebryoSequenceGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BGSGamebryoSequenceGeneratorClass()
{
    hkClass_ctor(BGSGamebryoSequenceGeneratorClass_f, "BGSGamebryoSequenceGenerator", hkbGeneratorClass, 184, 0, 0, BGSGamebryoSequenceGeneratorEnums, 2, BGSGamebryoSequenceGenerator_Members, 9, BGSGamebryoSequenceGenerator_Default, 0, 0, 2);
}
}   // namespace f4m_142b05c60

// @f4 0x142b05cd0
// `dynamic initializer for 'BGSGamebryoSequenceGeneratorTypeInfo''   bgsgamebryosequencegeneratorreflection.cpp:216
namespace f4m_142b05ce0 {
extern const void* BGSGamebryoSequenceGeneratorTypeInfo_f;
extern const void* DAT_14656d728;
extern void (*DAT_14656d730)();
extern void (*DAT_14656d738)();
extern void* DAT_14656d740;
extern unsigned __int64 DAT_14656d748;
extern char DAT_142e71520[];
extern char DAT_142e71540[];
void* getVtableBGSGamebryoSequenceGenerator_f();
void finishLoadedObjectBGSGamebryoSequenceGenerator_f();
void cleanupLoadedObjectBGSGamebryoSequenceGenerator_f();

void init_BGSGamebryoSequenceGeneratorTypeInfo()
{
	void* pResult = getVtableBGSGamebryoSequenceGenerator_f();
	BGSGamebryoSequenceGeneratorTypeInfo_f = DAT_142e71520;
	DAT_14656d728 = DAT_142e71540;
	DAT_14656d730 = finishLoadedObjectBGSGamebryoSequenceGenerator_f;
	DAT_14656d738 = cleanupLoadedObjectBGSGamebryoSequenceGenerator_f;
	DAT_14656d740 = pResult;
	DAT_14656d748 = 0xb8;
}
}   // namespace f4m_142b05ce0
