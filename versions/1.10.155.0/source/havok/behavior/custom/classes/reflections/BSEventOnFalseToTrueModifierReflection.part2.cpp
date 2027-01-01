#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1320
// finishLoadedObjectBSEventOnFalseToTrueModifier   bseventonfalsetotruemodifierreflection.cpp:199
namespace f4m_141df1330 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSEventOnFalseToTrueModifier_ctor(void* apThis);

void finishLoadedObjectBSEventOnFalseToTrueModifier_f(void* apThis)
{
	if (apThis)
		BSEventOnFalseToTrueModifier_ctor(apThis);
}
}   // namespace f4m_141df1330

// @f4 0x141df1340
// cleanupLoadedObjectBSEventOnFalseToTrueModifier   bseventonfalsetotruemodifierreflection.cpp:205
namespace f4m_141df1350 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSEventOnFalseToTrueModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1350

// @f4 0x141df1350
// getVtableBSEventOnFalseToTrueModifier   bseventonfalsetotruemodifierreflection.cpp:209
namespace f4m_141df1360 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xa8];
};

void BSEventOnFalseToTrueModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSEventOnFalseToTrueModifier_f()
{
    Result result;
    BSEventOnFalseToTrueModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1360

// @f4 0x142b070f0
// `dynamic initializer for 'BSEventOnFalseToTrueModifierClass''   bseventonfalsetotruemodifierreflection.cpp:189
namespace f4m_142b07100 {
extern unsigned char BSEventOnFalseToTrueModifier_Members[];
extern unsigned char BSEventOnFalseToTrueModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSEventOnFalseToTrueModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSEventOnFalseToTrueModifierClass()
{
    hkClass_ctor(BSEventOnFalseToTrueModifierClass_f, "BSEventOnFalseToTrueModifier", hkbModifierClass, 168, 0, 0, 0, 0, BSEventOnFalseToTrueModifier_Members, 12, BSEventOnFalseToTrueModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b07100

// @f4 0x142b07160
// `dynamic initializer for 'BSEventOnFalseToTrueModifierTypeInfo''   bseventonfalsetotruemodifierreflection.cpp:231
namespace f4m_142b07170 {
extern const void* BSEventOnFalseToTrueModifierTypeInfo_f;
extern const void* DAT_14656e428;
extern void (*DAT_14656e430)();
extern void (*DAT_14656e438)();
extern void* DAT_14656e440;
extern unsigned __int64 DAT_14656e448;
extern char DAT_142e77c88[];
extern char DAT_142e77ca8[];
void* getVtableBSEventOnFalseToTrueModifier_f();
void finishLoadedObjectBSEventOnFalseToTrueModifier_f();
void cleanupLoadedObjectBSEventOnFalseToTrueModifier_f();

void init_BSEventOnFalseToTrueModifierTypeInfo()
{
	void* pResult = getVtableBSEventOnFalseToTrueModifier_f();
	BSEventOnFalseToTrueModifierTypeInfo_f = DAT_142e77c88;
	DAT_14656e428 = DAT_142e77ca8;
	DAT_14656e430 = finishLoadedObjectBSEventOnFalseToTrueModifier_f;
	DAT_14656e438 = cleanupLoadedObjectBSEventOnFalseToTrueModifier_f;
	DAT_14656e440 = pResult;
	DAT_14656e448 = 0xa8;
}
}   // namespace f4m_142b07170
