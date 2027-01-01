#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df16a0
// finishLoadedObjectBSIsActiveModifier   bsisactivemodifierreflection.cpp:225
namespace f4m_141df16b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSIsActiveModifier_ctor(void* apThis);

void finishLoadedObjectBSIsActiveModifier_f(void* apThis)
{
	if (apThis)
		BSIsActiveModifier_ctor(apThis);
}
}   // namespace f4m_141df16b0

// @f4 0x141df16c0
// cleanupLoadedObjectBSIsActiveModifier   bsisactivemodifierreflection.cpp:231
namespace f4m_141df16d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSIsActiveModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df16d0

// @f4 0x141df16d0
// getVtableBSIsActiveModifier   bsisactivemodifierreflection.cpp:235
namespace f4m_141df16e0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void BSIsActiveModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSIsActiveModifier_f()
{
    Result result;
    BSIsActiveModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df16e0

// @f4 0x142b07640
// `dynamic initializer for 'BSIsActiveModifierClass''   bsisactivemodifierreflection.cpp:215
namespace f4m_142b07650 {
extern unsigned char BSIsActiveModifierClass_Members[];
extern unsigned char BSIsActiveModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSIsActiveModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSIsActiveModifierClass()
{
    hkClass_ctor(BSIsActiveModifierClass_f, "BSIsActiveModifier", hkbModifierClass, 104, 0, 0, 0, 0, BSIsActiveModifierClass_Members, 10, BSIsActiveModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b07650

// @f4 0x142b076b0
// `dynamic initializer for 'BSIsActiveModifierTypeInfo''   bsisactivemodifierreflection.cpp:257
namespace f4m_142b076c0 {
extern const void* BSIsActiveModifierTypeInfo_f;
extern const void* DAT_14656e798;
extern void (*DAT_14656e7a0)();
extern void (*DAT_14656e7a8)();
extern void* DAT_14656e7b0;
extern unsigned __int64 DAT_14656e7b8;
extern char DAT_142e78ba8[];
extern char DAT_142e78bc0[];
void* getVtableBSIsActiveModifier_f();
void finishLoadedObjectBSIsActiveModifier_f();
void cleanupLoadedObjectBSIsActiveModifier_f();

void init_BSIsActiveModifierTypeInfo()
{
	void* pResult = getVtableBSIsActiveModifier_f();
	BSIsActiveModifierTypeInfo_f = DAT_142e78ba8;
	DAT_14656e798 = DAT_142e78bc0;
	DAT_14656e7a0 = finishLoadedObjectBSIsActiveModifier_f;
	DAT_14656e7a8 = cleanupLoadedObjectBSIsActiveModifier_f;
	DAT_14656e7b0 = pResult;
	DAT_14656e7b8 = 0x68;
}
}   // namespace f4m_142b076c0
