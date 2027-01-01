#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141de0540
// hkbBlendingTransitionEffect::staticClass   hkbblendingtransitioneffectreflection.cpp:212
namespace f4m_141de0550 {
extern unsigned char hkbBlendingTransitionEffectClass_f[];

void* hkbBlendingTransitionEffect_staticClass()
{
    return hkbBlendingTransitionEffectClass_f;
}
}   // namespace f4m_141de0550

// @f4 0x141de0550
// finishLoadedObjecthkbBlendingTransitionEffect   hkbblendingtransitioneffectreflection.cpp:219
namespace f4m_141de0560 {
void hkbBlendingTransitionEffect_ctor(void* object);

void finishLoadedObjecthkbBlendingTransitionEffect_f(void* object)
{
    if (object != 0)
        hkbBlendingTransitionEffect_ctor(object);
}
}   // namespace f4m_141de0560

// @f4 0x141de0570
// cleanupLoadedObjecthkbBlendingTransitionEffect   hkbblendingtransitioneffectreflection.cpp:225
namespace f4m_141de0580 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbBlendingTransitionEffect_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0580

// @f4 0x141de0580
// getVtablehkbBlendingTransitionEffect   hkbblendingtransitioneffectreflection.cpp:229
namespace f4m_141de0590 {
void hkbBlendingTransitionEffect_ctor(void* pObject, int flag);

void* getVtablehkbBlendingTransitionEffect_f()
{
    char object[0x140];
    hkbBlendingTransitionEffect_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141de0590

// @f4 0x142af9e50
// `dynamic initializer for 'hkbBlendingTransitionEffect::Members''   hkbblendingtransitioneffectreflection.cpp:152
namespace f4m_142af9e60 {
extern void* hkbBlendCurveUtilsBlendCurveEnum;
extern void* hkbBlendingTransitionEffectEndModeEnum;
extern void* hkbBlendingTransitionEffectFlagBitsEnum;
extern void* DAT_1438562c0;
extern void* DAT_1438562e8;
extern void* DAT_143856310;

void* init_Members()
{
    DAT_1438562c0 = hkbBlendingTransitionEffectFlagBitsEnum;
    DAT_1438562e8 = hkbBlendingTransitionEffectEndModeEnum;
    DAT_143856310 = hkbBlendCurveUtilsBlendCurveEnum;
    return hkbBlendCurveUtilsBlendCurveEnum;
}
}   // namespace f4m_142af9e60

// @f4 0x142af9e80
// `dynamic initializer for 'hkbBlendingTransitionEffectClass''   hkbblendingtransitioneffectreflection.cpp:209
namespace f4m_142af9e90 {
extern unsigned char hkbBlendingTransitionEffectEnums[];
extern unsigned char hkbBlendingTransitionEffect_Default[];
extern unsigned char hkbBlendingTransitionEffect_Members[];
extern unsigned char hkbTransitionEffectClass[];
extern unsigned char hkbBlendingTransitionEffectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbBlendingTransitionEffectClass()
{
    hkClass_ctor(hkbBlendingTransitionEffectClass_f, "hkbBlendingTransitionEffect", hkbTransitionEffectClass, 320, 0, 0, hkbBlendingTransitionEffectEnums, 2, hkbBlendingTransitionEffect_Members, 19, hkbBlendingTransitionEffect_Default, 0, 0, 2);
}
}   // namespace f4m_142af9e90

// @f4 0x142af9f00
// `dynamic initializer for 'hkbBlendingTransitionEffectTypeInfo''   hkbblendingtransitioneffectreflection.cpp:251
namespace f4m_142af9f10 {
extern const char* hkbBlendingTransitionEffectTypeInfo_f;
extern const char* DAT_146565d38;
extern void* DAT_146565d40;
extern void* DAT_146565d48;
extern void* DAT_146565d50;
extern unsigned __int64 DAT_146565d58;
void* getVtablehkbBlendingTransitionEffect_f();
void finishLoadedObjecthkbBlendingTransitionEffect_f(void* apObject);
void cleanupLoadedObjecthkbBlendingTransitionEffect_f(void* apObject);

void init_hkbBlendingTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbBlendingTransitionEffect_f();
	hkbBlendingTransitionEffectTypeInfo_f = "hkbBlendingTransitionEffect";
	DAT_146565d38 = "!hkbBlendingTransitionEffect";
	DAT_146565d40 = finishLoadedObjecthkbBlendingTransitionEffect_f;
	DAT_146565d48 = cleanupLoadedObjecthkbBlendingTransitionEffect_f;
	DAT_146565d50 = pType;
	DAT_146565d58 = 0x140;
}
}   // namespace f4m_142af9f10
