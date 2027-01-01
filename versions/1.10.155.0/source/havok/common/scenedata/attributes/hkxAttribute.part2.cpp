#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x141ab8480
// hkxAttribute::hkxAttribute   hkxattribute.cpp:12
namespace f4m_141ab8490 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkxAttribute_ctor(Object* apArg1)
{
    hkStringPtr_ctor(apArg1);
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141ab8490

// @f4 0x141ab84b0
// hkxAttribute::hkxAttribute   hkxattribute.cpp:17
namespace f4m_141ab84c0 {
void hkStringPtr_ctor_2(void*);

void* hkxAttribute_ctor_2(void* apArg1)
{
    hkStringPtr_ctor_2(apArg1);
    return apArg1;
}
}   // namespace f4m_141ab84c0
