#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de2320
// finishLoadedObjecthkbEvaluateExpressionModifierInternalState   hkbevaluateexpressionmodifierinternalstatereflection.cpp:69
namespace f4m_141de2330 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4faf0;

void finishLoadedObjecthkbEvaluateExpressionModifierInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4faf0;
    }
}
}   // namespace f4m_141de2330

// @f4 0x141de2340
// cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState   hkbevaluateexpressionmodifierinternalstatereflection.cpp:75
namespace f4m_141de2350 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de2350

// @f4 0x141de2350
// getVtablehkbEvaluateExpressionModifierInternalState   hkbevaluateexpressionmodifierinternalstatereflection.cpp:79
namespace f4m_141de2360 {
extern unsigned char DAT_142e4faf0[];

void* getVtablehkbEvaluateExpressionModifierInternalState_f()
{
    return DAT_142e4faf0;
}
}   // namespace f4m_141de2360

// @f4 0x141de2390
// hkbEvaluateExpressionModifierInternalState::hkbEvaluateExpressionModifierInternalState   hkbevaluateexpressionmodifierinternalstate.h:30
namespace f4m_141de23a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4faf0[];

Object* hkbEvaluateExpressionModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e4faf0;
    return apArg1;
}
}   // namespace f4m_141de23a0

// @f4 0x142afb900
// `dynamic initializer for 'hkbEvaluateExpressionModifierInternalStateClass''   hkbevaluateexpressionmodifierinternalstatereflection.cpp:59
namespace f4m_142afb910 {
extern unsigned char hkbEvaluateExpressionModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbEvaluateExpressionModifierInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEvaluateExpressionModifierInternalStateClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierInternalStateClass_f, "hkbEvaluateExpressionModifierInternalState", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkbEvaluateExpressionModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afb910

// @f4 0x142afb970
// `dynamic initializer for 'hkbEvaluateExpressionModifierInternalStateTypeInfo''   hkbevaluateexpressionmodifierinternalstatereflection.cpp:101
namespace f4m_142afb980 {
extern const char* hkbEvaluateExpressionModifierInternalStateTypeInfo_f;
extern const char* DAT_146566d48;
extern void* DAT_146566d50;
extern void* DAT_146566d58;
extern void* DAT_146566d60;
extern unsigned __int64 DAT_146566d68;
void* getVtablehkbEvaluateExpressionModifierInternalState_f();
void finishLoadedObjecthkbEvaluateExpressionModifierInternalState_f(void* apObject);
void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState_f(void* apObject);

void init_hkbEvaluateExpressionModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEvaluateExpressionModifierInternalState_f();
	hkbEvaluateExpressionModifierInternalStateTypeInfo_f = "hkbEvaluateExpressionModifierInternalState";
	DAT_146566d48 = "!hkbEvaluateExpressionModifierInternalState";
	DAT_146566d50 = finishLoadedObjecthkbEvaluateExpressionModifierInternalState_f;
	DAT_146566d58 = cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState_f;
	DAT_146566d60 = pType;
	DAT_146566d68 = 0x20;
}
}   // namespace f4m_142afb980
