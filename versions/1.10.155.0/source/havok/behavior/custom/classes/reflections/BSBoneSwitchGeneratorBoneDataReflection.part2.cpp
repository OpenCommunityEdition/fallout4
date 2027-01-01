#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0d90
// finishLoadedObjectBSBoneSwitchGeneratorBoneData   bsboneswitchgeneratorbonedatareflection.cpp:78
namespace f4m_141df0da0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSBoneSwitchGeneratorBoneData_ctor(void* apThis);

void finishLoadedObjectBSBoneSwitchGeneratorBoneData_f(void* apThis)
{
	if (apThis)
		BSBoneSwitchGeneratorBoneData_ctor(apThis);
}
}   // namespace f4m_141df0da0

// @f4 0x141df0db0
// cleanupLoadedObjectBSBoneSwitchGeneratorBoneData   bsboneswitchgeneratorbonedatareflection.cpp:84
namespace f4m_141df0dc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSBoneSwitchGeneratorBoneData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0dc0

// @f4 0x141df0dc0
// getVtableBSBoneSwitchGeneratorBoneData   bsboneswitchgeneratorbonedatareflection.cpp:88
namespace f4m_141df0dd0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void BSBoneSwitchGeneratorBoneData_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSBoneSwitchGeneratorBoneData_f()
{
    Result result;
    BSBoneSwitchGeneratorBoneData_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0dd0

// @f4 0x142b06670
// `dynamic initializer for 'BSBoneSwitchGeneratorBoneDataClass''   bsboneswitchgeneratorbonedatareflection.cpp:68
namespace f4m_142b06680 {
extern unsigned char BSBoneSwitchGeneratorBoneDataClass_Members[];
extern unsigned char hkbBindableClass[];
extern unsigned char BSBoneSwitchGeneratorBoneDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_BSBoneSwitchGeneratorBoneDataClass()
{
    hkClass_ctor(BSBoneSwitchGeneratorBoneDataClass_f, "BSBoneSwitchGeneratorBoneData", hkbBindableClass, 64, 0, 0, 0, 0, BSBoneSwitchGeneratorBoneDataClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b06680

// @f4 0x142b066e0
// `dynamic initializer for 'BSBoneSwitchGeneratorBoneDataTypeInfo''   bsboneswitchgeneratorbonedatareflection.cpp:110
namespace f4m_142b066f0 {
extern const char* BSBoneSwitchGeneratorBoneDataTypeInfo_f;
extern const char* DAT_14656ddd8;
extern void* DAT_14656dde0;
extern void* DAT_14656dde8;
extern void* DAT_14656ddf0;
extern unsigned __int64 DAT_14656ddf8;
void* getVtableBSBoneSwitchGeneratorBoneData_f();
void finishLoadedObjectBSBoneSwitchGeneratorBoneData_f(void* apObject);
void cleanupLoadedObjectBSBoneSwitchGeneratorBoneData_f(void* apObject);

void init_BSBoneSwitchGeneratorBoneDataTypeInfo()
{
	void* pType = getVtableBSBoneSwitchGeneratorBoneData_f();
	BSBoneSwitchGeneratorBoneDataTypeInfo_f = "BSBoneSwitchGeneratorBoneData";
	DAT_14656ddd8 = "!BSBoneSwitchGeneratorBoneData";
	DAT_14656dde0 = finishLoadedObjectBSBoneSwitchGeneratorBoneData_f;
	DAT_14656dde8 = cleanupLoadedObjectBSBoneSwitchGeneratorBoneData_f;
	DAT_14656ddf0 = pType;
	DAT_14656ddf8 = 0x40;
}
}   // namespace f4m_142b066f0
