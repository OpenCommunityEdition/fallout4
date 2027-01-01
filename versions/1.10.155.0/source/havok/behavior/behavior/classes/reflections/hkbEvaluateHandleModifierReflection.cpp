#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de2660
// finishLoadedObjecthkbEvaluateHandleModifier   hkbevaluatehandlemodifierreflection.cpp:203
namespace f4m_141de2670 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbEvaluateHandleModifier_ctor(void* apThis);

void finishLoadedObjecthkbEvaluateHandleModifier_f(void* apThis)
{
	if (apThis)
		hkbEvaluateHandleModifier_ctor(apThis);
}
}   // namespace f4m_141de2670

// @f4 0x141de2680
// cleanupLoadedObjecthkbEvaluateHandleModifier   hkbevaluatehandlemodifierreflection.cpp:209
namespace f4m_141de2690 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEvaluateHandleModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2690

// @f4 0x141de2690
// getVtablehkbEvaluateHandleModifier   hkbevaluatehandlemodifierreflection.cpp:213
namespace f4m_141de26a0 {
void hkbEvaluateHandleModifier_ctor(void* buffer, uint32_t flags);

void* getVtablehkbEvaluateHandleModifier_f()
{
    uint8_t buffer[0xF0];
    hkbEvaluateHandleModifier_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de26a0

// @f4 0x142afb9d0
// `dynamic initializer for 'hkbEvaluateHandleModifier::Members''   hkbevaluatehandlemodifierreflection.cpp:147
namespace f4m_142afb9e0 {
extern uint64_t hkbEvaluateHandleModifierHandleChangeModeEnum;
extern uint64_t DAT_143857510;

void init_Members()
{
    DAT_143857510 = hkbEvaluateHandleModifierHandleChangeModeEnum;
}
}   // namespace f4m_142afb9e0

// @f4 0x142afb9e0
// `dynamic initializer for 'hkbEvaluateHandleModifierClass''   hkbevaluatehandlemodifierreflection.cpp:193
namespace f4m_142afb9f0 {
extern unsigned char hkbEvaluateHandleModifierEnums[];
extern unsigned char hkbEvaluateHandleModifier_Default[];
extern unsigned char hkbEvaluateHandleModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbEvaluateHandleModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbEvaluateHandleModifierClass()
{
    hkClass_ctor(hkbEvaluateHandleModifierClass_f, "hkbEvaluateHandleModifier", hkbModifierClass, 240, 0, 0, hkbEvaluateHandleModifierEnums, 1, hkbEvaluateHandleModifier_Members, 12, hkbEvaluateHandleModifier_Default, 0, 0, 2);
}
}   // namespace f4m_142afb9f0

// @f4 0x142afba60
// `dynamic initializer for 'hkbEvaluateHandleModifierTypeInfo''   hkbevaluatehandlemodifierreflection.cpp:235
namespace f4m_142afba70 {
extern const char* hkbEvaluateHandleModifierTypeInfo_f;
extern const char* DAT_146566dc8;
extern void* DAT_146566dd0;
extern void* DAT_146566dd8;
extern void* DAT_146566de0;
extern unsigned __int64 DAT_146566de8;
void* getVtablehkbEvaluateHandleModifier_f();
void finishLoadedObjecthkbEvaluateHandleModifier_f(void* apObject);
void cleanupLoadedObjecthkbEvaluateHandleModifier_f(void* apObject);

void init_hkbEvaluateHandleModifierTypeInfo()
{
	void* pType = getVtablehkbEvaluateHandleModifier_f();
	hkbEvaluateHandleModifierTypeInfo_f = "hkbEvaluateHandleModifier";
	DAT_146566dc8 = "!hkbEvaluateHandleModifier";
	DAT_146566dd0 = finishLoadedObjecthkbEvaluateHandleModifier_f;
	DAT_146566dd8 = cleanupLoadedObjecthkbEvaluateHandleModifier_f;
	DAT_146566de0 = pType;
	DAT_146566de8 = 0xf0;
}
}   // namespace f4m_142afba70
