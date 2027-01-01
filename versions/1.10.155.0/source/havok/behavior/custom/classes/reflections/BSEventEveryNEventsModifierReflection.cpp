#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df11d0
// finishLoadedObjectBSEventEveryNEventsModifier   bseventeveryneventsmodifierreflection.cpp:152
namespace f4m_141df11e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSEventEveryNEventsModifier_ctor(void* apThis);

void finishLoadedObjectBSEventEveryNEventsModifier_f(void* apThis)
{
	if (apThis)
		BSEventEveryNEventsModifier_ctor(apThis);
}
}   // namespace f4m_141df11e0

// @f4 0x141df11f0
// cleanupLoadedObjectBSEventEveryNEventsModifier   bseventeveryneventsmodifierreflection.cpp:158
namespace f4m_141df1200 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSEventEveryNEventsModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1200

// @f4 0x141df1200
// getVtableBSEventEveryNEventsModifier   bseventeveryneventsmodifierreflection.cpp:162
namespace f4m_141df1210 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void BSEventEveryNEventsModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSEventEveryNEventsModifier_f()
{
    Result result;
    BSEventEveryNEventsModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1210

// @f4 0x142b06e80
// `dynamic initializer for 'BSEventEveryNEventsModifierClass''   bseventeveryneventsmodifierreflection.cpp:142
namespace f4m_142b06e90 {
extern unsigned char BSEventEveryNEventsModifier_Members[];
extern unsigned char BSEventEveryNEventsModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSEventEveryNEventsModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSEventEveryNEventsModifierClass()
{
    hkClass_ctor(BSEventEveryNEventsModifierClass_f, "BSEventEveryNEventsModifier", hkbModifierClass, 136, 0, 0, 0, 0, BSEventEveryNEventsModifier_Members, 7, BSEventEveryNEventsModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b06e90

// @f4 0x142b06ef0
// `dynamic initializer for 'BSEventEveryNEventsModifierTypeInfo''   bseventeveryneventsmodifierreflection.cpp:184
namespace f4m_142b06f00 {
extern const void* BSEventEveryNEventsModifierTypeInfo_f;
extern const void* DAT_14656e2a8;
extern void (*DAT_14656e2b0)();
extern void (*DAT_14656e2b8)();
extern void* DAT_14656e2c0;
extern unsigned __int64 DAT_14656e2c8;
extern char DAT_142e77540[];
extern char DAT_142e77560[];
void* getVtableBSEventEveryNEventsModifier_f();
void finishLoadedObjectBSEventEveryNEventsModifier_f();
void cleanupLoadedObjectBSEventEveryNEventsModifier_f();

void init_BSEventEveryNEventsModifierTypeInfo()
{
	void* pResult = getVtableBSEventEveryNEventsModifier_f();
	BSEventEveryNEventsModifierTypeInfo_f = DAT_142e77540;
	DAT_14656e2a8 = DAT_142e77560;
	DAT_14656e2b0 = finishLoadedObjectBSEventEveryNEventsModifier_f;
	DAT_14656e2b8 = cleanupLoadedObjectBSEventEveryNEventsModifier_f;
	DAT_14656e2c0 = pResult;
	DAT_14656e2c8 = 0x88;
}
}   // namespace f4m_142b06f00
