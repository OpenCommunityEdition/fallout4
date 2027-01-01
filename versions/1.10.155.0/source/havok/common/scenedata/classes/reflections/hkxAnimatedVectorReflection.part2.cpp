#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9500
// hkxAnimatedVector::staticClass   hkxanimatedvectorreflection.cpp:64
namespace f4m_141ab9510 {
extern unsigned char hkxAnimatedVectorClass_f[];

void* hkxAnimatedVector_staticClass()
{
    return hkxAnimatedVectorClass_f;
}
}   // namespace f4m_141ab9510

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

// @f4 0x141ab9550
// hkxAnimatedVector::hkxAnimatedVector   hkxanimatedvector.h:27
namespace f4m_141ab9560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e07550[];

Object* hkxAnimatedVector_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e07550;
    return apArg1;
}
}   // namespace f4m_141ab9560

// @f4 0x141ab9620
// hkxAnimatedVector::`scalar deleting destructor'
namespace f4m_141ab9630 {
struct Object_141ab9630;
struct Object2_141ab9630;
struct Object3_141ab9630;
struct Object4_141ab9630;

struct Object_141ab9630
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2_141ab9630
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(void*, int);
};

struct Object3_141ab9630
{
    uint8_t pad0[0x58];
    Object4_141ab9630* m58; // +0x58
};

struct Object4_141ab9630
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(Object_141ab9630*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

Object_141ab9630* hkxAnimatedVector_scalar_deleting_destructor(Object_141ab9630* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2_141ab9630*)hkContainerHeapAllocator_s_alloc)->unk20(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x28;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3_141ab9630* result2 = (Object3_141ab9630*)((Object3_141ab9630*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace f4m_141ab9630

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
