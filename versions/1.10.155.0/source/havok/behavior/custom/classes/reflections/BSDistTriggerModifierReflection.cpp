#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1160
// finishLoadedObjectBSDistTriggerModifier   bsdisttriggermodifierreflection.cpp:141
namespace f4m_141df1170 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSDistTriggerModifier_ctor(void* apThis);

void finishLoadedObjectBSDistTriggerModifier_f(void* apThis)
{
	if (apThis)
		BSDistTriggerModifier_ctor(apThis);
}
}   // namespace f4m_141df1170

// @f4 0x141df1180
// cleanupLoadedObjectBSDistTriggerModifier   bsdisttriggermodifierreflection.cpp:147
namespace f4m_141df1190 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSDistTriggerModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1190

// @f4 0x141df1190
// getVtableBSDistTriggerModifier   bsdisttriggermodifierreflection.cpp:151
namespace f4m_141df11a0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void BSDistTriggerModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDistTriggerModifier_f()
{
    Result result;
    BSDistTriggerModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df11a0

// @f4 0x142b06db0
// `dynamic initializer for 'BSDistTriggerModifierClass''   bsdisttriggermodifierreflection.cpp:131
namespace f4m_142b06dc0 {
extern unsigned char BSDistTriggerModifierClass_Members[];
extern unsigned char BSDistTriggerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSDistTriggerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSDistTriggerModifierClass()
{
    hkClass_ctor(BSDistTriggerModifierClass_f, "BSDistTriggerModifier", hkbModifierClass, 144, 0, 0, 0, 0, BSDistTriggerModifierClass_Members, 4, BSDistTriggerModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b06dc0

// @f4 0x142b06e20
// `dynamic initializer for 'BSDistTriggerModifierTypeInfo''   bsdisttriggermodifierreflection.cpp:173
namespace f4m_142b06e30 {
extern const void* BSDistTriggerModifierTypeInfo_f;
extern const void* DAT_14656e228;
extern void (*DAT_14656e230)();
extern void (*DAT_14656e238)();
extern void* DAT_14656e240;
extern unsigned __int64 DAT_14656e248;
extern char DAT_142e77058[];
extern char DAT_142e77070[];
void* getVtableBSDistTriggerModifier_f();
void finishLoadedObjectBSDistTriggerModifier_f();
void cleanupLoadedObjectBSDistTriggerModifier_f();

void init_BSDistTriggerModifierTypeInfo()
{
	void* pResult = getVtableBSDistTriggerModifier_f();
	BSDistTriggerModifierTypeInfo_f = DAT_142e77058;
	DAT_14656e228 = DAT_142e77070;
	DAT_14656e230 = finishLoadedObjectBSDistTriggerModifier_f;
	DAT_14656e238 = cleanupLoadedObjectBSDistTriggerModifier_f;
	DAT_14656e240 = pResult;
	DAT_14656e248 = 0x90;
}
}   // namespace f4m_142b06e30
