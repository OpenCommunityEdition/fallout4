#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <Windows.h>
#include <windows.h>

// @f4 0x14201a390
// hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::_pushBack   hkarray.inl:274
namespace f4m_14201a3a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_pushBack(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20)) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20));
        sub->m0 = apArg3->m0;
        sub->m4 = apArg3->m4;
        sub->m8 = apArg3->m8;
        sub->mc = apArg3->mc;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
        sub->m18 = apArg3->m18;
        sub->m1c = apArg3->m1c;
    }
    ++apArg1->m8;
}
}   // namespace f4m_14201a3a0

// @f4 0x14201a480
// hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14201a490 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_pushBack(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32);
        sub->m0 = apArg2->m0;
        sub->m4 = apArg2->m4;
        sub->m8 = apArg2->m8;
        sub->mc = apArg2->mc;
        sub->m10 = apArg2->m10;
        sub->m14 = apArg2->m14;
        sub->m18 = apArg2->m18;
        sub->m1c = apArg2->m1c;
    }
    ++apArg1->m8;
}
}   // namespace f4m_14201a490
