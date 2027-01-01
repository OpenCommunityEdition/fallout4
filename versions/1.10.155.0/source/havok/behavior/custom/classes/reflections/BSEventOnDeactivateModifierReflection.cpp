#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1240
// finishLoadedObjectBSEventOnDeactivateModifier   bseventondeactivatemodifierreflection.cpp:80
namespace f4m_141df1250 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSEventOnDeactivateModifier_ctor(void* apThis);

void finishLoadedObjectBSEventOnDeactivateModifier_f(void* apThis)
{
	if (apThis)
		BSEventOnDeactivateModifier_ctor(apThis);
}
}   // namespace f4m_141df1250

// @f4 0x141df1260
// cleanupLoadedObjectBSEventOnDeactivateModifier   bseventondeactivatemodifierreflection.cpp:86
namespace f4m_141df1270 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSEventOnDeactivateModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1270

// @f4 0x141df1270
// getVtableBSEventOnDeactivateModifier   bseventondeactivatemodifierreflection.cpp:90
namespace f4m_141df1280 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void BSEventOnDeactivateModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSEventOnDeactivateModifier_f()
{
    Result result;
    BSEventOnDeactivateModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1280

// @f4 0x142b06f50
// `dynamic initializer for 'BSEventOnDeactivateModifierClass''   bseventondeactivatemodifierreflection.cpp:70
namespace f4m_142b06f60 {
extern unsigned char BSEventOnDeactivateModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSEventOnDeactivateModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_BSEventOnDeactivateModifierClass()
{
    hkClass_ctor(BSEventOnDeactivateModifierClass_f, "BSEventOnDeactivateModifier", hkbModifierClass, 104, 0, 0, 0, 0, BSEventOnDeactivateModifierClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b06f60

// @f4 0x142b06fc0
// `dynamic initializer for 'BSEventOnDeactivateModifierTypeInfo''   bseventondeactivatemodifierreflection.cpp:112
namespace f4m_142b06fd0 {
extern const void* BSEventOnDeactivateModifierTypeInfo_f;
extern const void* DAT_14656e328;
extern void (*DAT_14656e330)();
extern void (*DAT_14656e338)();
extern void* DAT_14656e340;
extern unsigned __int64 DAT_14656e348;
extern char DAT_142e77610[];
extern char DAT_142e77630[];
void* getVtableBSEventOnDeactivateModifier_f();
void finishLoadedObjectBSEventOnDeactivateModifier_f();
void cleanupLoadedObjectBSEventOnDeactivateModifier_f();

void init_BSEventOnDeactivateModifierTypeInfo()
{
	void* pResult = getVtableBSEventOnDeactivateModifier_f();
	BSEventOnDeactivateModifierTypeInfo_f = DAT_142e77610;
	DAT_14656e328 = DAT_142e77630;
	DAT_14656e330 = finishLoadedObjectBSEventOnDeactivateModifier_f;
	DAT_14656e338 = cleanupLoadedObjectBSEventOnDeactivateModifier_f;
	DAT_14656e340 = pResult;
	DAT_14656e348 = 0x68;
}
}   // namespace f4m_142b06fd0
