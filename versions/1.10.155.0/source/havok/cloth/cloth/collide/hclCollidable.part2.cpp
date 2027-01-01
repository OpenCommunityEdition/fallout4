#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec3760
// hclCollidable::hclCollidable   hclcollidable.cpp:16
namespace f4m_141ec3770 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
    __m128 m70;
    unsigned char m80;
    unsigned char m81;
    uint8_t pad82[0x2];
    int m84;
    void* m88;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0xf];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
    __m128 m70;
    unsigned char m80;
    unsigned char m81;
    uint8_t pad82[0x2];
    int m84;
    void* m88;
};

extern unsigned char DAT_142e45bb8[];
void hkStringPtr_ctor(void*);
void hkStringPtr_op_assign(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hclCollidable_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e45bb8;
    hkStringPtr_ctor(&apArg1->m10);
    void* handle = apArg2->m88;
    apArg1->m88 = handle;
    HkAddReference(handle);
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    apArg1->m60 = apArg2->m60;
    apArg1->m70 = apArg2->m70;
    hkStringPtr_op_assign(&apArg1->m10, &apArg2->m10);
    apArg1->m80 = apArg2->m80;
    apArg1->m81 = apArg2->m81;
    apArg1->m84 = apArg2->m84;
    return apArg1;
}
}   // namespace f4m_141ec3770
