#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0a90
// finishLoadedObjectBSBoneSwitchGenerator   bsboneswitchgeneratorreflection.cpp:90
namespace f4m_141df0aa0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSBoneSwitchGenerator_ctor(void* apThis);

void finishLoadedObjectBSBoneSwitchGenerator_f(void* apThis)
{
	if (apThis)
		BSBoneSwitchGenerator_ctor(apThis);
}
}   // namespace f4m_141df0aa0

// @f4 0x141df0ab0
// cleanupLoadedObjectBSBoneSwitchGenerator   bsboneswitchgeneratorreflection.cpp:96
namespace f4m_141df0ac0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSBoneSwitchGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0ac0

// @f4 0x141df0ac0
// getVtableBSBoneSwitchGenerator   bsboneswitchgeneratorreflection.cpp:100
namespace f4m_141df0ad0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xa8];
};

void BSBoneSwitchGenerator_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSBoneSwitchGenerator_f()
{
    Result result;
    BSBoneSwitchGenerator_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0ad0

// @f4 0x142b063b0
// `dynamic initializer for 'BSBoneSwitchGeneratorClass''   bsboneswitchgeneratorreflection.cpp:80
namespace f4m_142b063c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char BSBoneSwitchGeneratorClass_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char BSBoneSwitchGeneratorClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_BSBoneSwitchGeneratorClass()
{
    hkClass_ctor(BSBoneSwitchGeneratorClass_f, "BSBoneSwitchGenerator", hkbGeneratorClass, 0xb0,
                  0, 0, 0, 0, BSBoneSwitchGeneratorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b063c0

// @f4 0x142b06420
// `dynamic initializer for 'BSBoneSwitchGeneratorTypeInfo''   bsboneswitchgeneratorreflection.cpp:122
namespace f4m_142b06430 {
extern const void* BSBoneSwitchGeneratorTypeInfo_f;
extern const void* DAT_14656dbe8;
extern void (*DAT_14656dbf0)();
extern void (*DAT_14656dbf8)();
extern void* DAT_14656dc00;
extern unsigned __int64 DAT_14656dc08;
extern char DAT_142e73f88[];
extern char DAT_142e73fa0[];
void* getVtableBSBoneSwitchGenerator_f();
void finishLoadedObjectBSBoneSwitchGenerator_f();
void cleanupLoadedObjectBSBoneSwitchGenerator_f();

void init_BSBoneSwitchGeneratorTypeInfo()
{
	void* pResult = getVtableBSBoneSwitchGenerator_f();
	BSBoneSwitchGeneratorTypeInfo_f = DAT_142e73f88;
	DAT_14656dbe8 = DAT_142e73fa0;
	DAT_14656dbf0 = finishLoadedObjectBSBoneSwitchGenerator_f;
	DAT_14656dbf8 = cleanupLoadedObjectBSBoneSwitchGenerator_f;
	DAT_14656dc00 = pResult;
	DAT_14656dc08 = 0xb0;
}
}   // namespace f4m_142b06430
