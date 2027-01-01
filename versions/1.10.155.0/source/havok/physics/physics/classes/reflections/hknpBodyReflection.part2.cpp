#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a5b0
// finishLoadedObjecthknpBodyCinfo   hknpbodyreflection.cpp:222
namespace f4m_141a6a5c0 {
void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthknpBodyCinfo_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor((uint8_t*)object + 0x20);
}
}   // namespace f4m_141a6a5c0

// @f4 0x141a6a630
// hknpBodyCinfo::hknpBodyCinfo   hknpbody.h:280
namespace f4m_141a6a640 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkStringPtr_ctor(void*);

void* hknpBodyCinfo_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m20);
    return apArg1;
}
}   // namespace f4m_141a6a640
