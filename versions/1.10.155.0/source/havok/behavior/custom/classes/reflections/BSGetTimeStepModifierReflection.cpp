#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1390
// finishLoadedObjectBSGetTimeStepModifier   bsgettimestepmodifierreflection.cpp:99
namespace f4m_141df13a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSGetTimeStepModifier_ctor(void* apThis);

void finishLoadedObjectBSGetTimeStepModifier_f(void* apThis)
{
	if (apThis)
		BSGetTimeStepModifier_ctor(apThis);
}
}   // namespace f4m_141df13a0

// @f4 0x141df13b0
// cleanupLoadedObjectBSGetTimeStepModifier   bsgettimestepmodifierreflection.cpp:105
namespace f4m_141df13c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSGetTimeStepModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df13c0

// @f4 0x141df13c0
// getVtableBSGetTimeStepModifier   bsgettimestepmodifierreflection.cpp:109
namespace f4m_141df13d0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void BSGetTimeStepModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSGetTimeStepModifier_f()
{
    Result result;
    BSGetTimeStepModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df13d0

// @f4 0x142b071c0
// `dynamic initializer for 'BSGetTimeStepModifierClass''   bsgettimestepmodifierreflection.cpp:89
namespace f4m_142b071d0 {
extern unsigned char BSGetTimeStepModifierClass_Members[];
extern unsigned char BSGetTimeStepModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSGetTimeStepModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSGetTimeStepModifierClass()
{
    hkClass_ctor(BSGetTimeStepModifierClass_f, "BSGetTimeStepModifier", hkbModifierClass, 96, 0, 0, 0, 0, BSGetTimeStepModifierClass_Members, 1, BSGetTimeStepModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142b071d0

// @f4 0x142b07230
// `dynamic initializer for 'BSGetTimeStepModifierTypeInfo''   bsgettimestepmodifierreflection.cpp:131
namespace f4m_142b07240 {
extern const char* BSGetTimeStepModifierTypeInfo_f;
extern const char* DAT_14656e4a8;
extern void* DAT_14656e4b0;
extern void* DAT_14656e4b8;
extern void* DAT_14656e4c0;
extern unsigned __int64 DAT_14656e4c8;
void* getVtableBSGetTimeStepModifier_f();
void finishLoadedObjectBSGetTimeStepModifier_f(void* apObject);
void cleanupLoadedObjectBSGetTimeStepModifier_f(void* apObject);

void init_BSGetTimeStepModifierTypeInfo()
{
	void* pType = getVtableBSGetTimeStepModifier_f();
	BSGetTimeStepModifierTypeInfo_f = "BSGetTimeStepModifier";
	DAT_14656e4a8 = "!BSGetTimeStepModifier";
	DAT_14656e4b0 = finishLoadedObjectBSGetTimeStepModifier_f;
	DAT_14656e4b8 = cleanupLoadedObjectBSGetTimeStepModifier_f;
	DAT_14656e4c0 = pType;
	DAT_14656e4c8 = 0x60;
}
}   // namespace f4m_142b07240
