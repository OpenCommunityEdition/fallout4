#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9510
// finishLoadedObjecthkxAnimatedVector   hkxanimatedvectorreflection.cpp:71
namespace f4m_141ab9520 {
extern uint8_t DAT_142e07550;

void finishLoadedObjecthkxAnimatedVector_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07550;
    }
}
}   // namespace f4m_141ab9520

// @f4 0x141ab9530
// cleanupLoadedObjecthkxAnimatedVector   hkxanimatedvectorreflection.cpp:77
namespace f4m_141ab9540 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxAnimatedVector_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab9540

// @f4 0x141ab9540
// getVtablehkxAnimatedVector   hkxanimatedvectorreflection.cpp:81
namespace f4m_141ab9550 {
extern unsigned char DAT_142e07550[];

void* getVtablehkxAnimatedVector_f()
{
    return DAT_142e07550;
}
}   // namespace f4m_141ab9550

// @f4 0x142aeabc0
// `dynamic initializer for 'hkxAnimatedVectorClass''   hkxanimatedvectorreflection.cpp:61
namespace f4m_142aeabd0 {
extern unsigned char hkxAnimatedVectorClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxAnimatedVectorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedVectorClass()
{
    hkClass_ctor(hkxAnimatedVectorClass_f, "hkxAnimatedVector", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkxAnimatedVectorClass_Members_f, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142aeabd0

// @f4 0x142aeac30
// `dynamic initializer for 'hkxAnimatedVectorClass_Members''   hkxanimatedvectorreflection.cpp:44
namespace f4m_142aeac40 {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t DAT_143840fb8;

void init_hkxAnimatedVectorClass_Members()
{
    DAT_143840fb8 = hkxAttributeHintEnum;
}
}   // namespace f4m_142aeac40

// @f4 0x142aeac40
// `dynamic initializer for 'hkxAnimatedVectorTypeInfo''   hkxanimatedvectorreflection.cpp:103
namespace f4m_142aeac50 {

extern uint64_t DAT_145b0cd38;
extern const char* hkxAnimatedVectorTypeInfo_f;
extern void* DAT_145b0cd30;
extern const char* DAT_145b0cd18;
extern void (*DAT_145b0cd20)();
extern void (*DAT_145b0cd28)();

void* getVtablehkxAnimatedVector_f();
void finishLoadedObjecthkxAnimatedVector_f();
void cleanupLoadedObjecthkxAnimatedVector_f();

// Fills a global class descriptor record.
void init_hkxAnimatedVectorTypeInfo()
{
    void* parent = getVtablehkxAnimatedVector_f();
    DAT_145b0cd38 = 0x28;
    hkxAnimatedVectorTypeInfo_f = "hkxAnimatedVector";
    DAT_145b0cd18 = "!hkxAnimatedVector";
    DAT_145b0cd20 = finishLoadedObjecthkxAnimatedVector_f;
    DAT_145b0cd28 = cleanupLoadedObjecthkxAnimatedVector_f;
    DAT_145b0cd30 = parent;
}

}   // namespace f4m_142aeac50
