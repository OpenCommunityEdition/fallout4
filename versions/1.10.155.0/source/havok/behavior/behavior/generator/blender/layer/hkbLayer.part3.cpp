#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141ee9bd0
// hkbLayer::hkbLayer   hkblayer.cpp:24
namespace f4m_141ee9be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
    unsigned short m28; // +0x28
    uint8_t pad2a[0x6];
    void* __restrict m30; // +0x30
    int m38; // +0x38
    uint8_t pad3c[0x4];
    void* m40; // +0x40
    void* m48; // +0x48
    __int64 m50; // +0x50
    uint8_t m58;
    uint8_t m58_hi; // +0x58
    unsigned char m5a; // +0x5a
};

extern unsigned char DAT_142e9f7d8[];

Object* hkbLayer_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m24 = 0x80000000;
    apArg1->m28 = 0;
    (&apArg1->m0)[0] = DAT_142e9f7d8;
    apArg1->m30 = 0;
    apArg1->m38 = 0x3f800000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = -0x1;
    apArg1->m58 = 0x0; apArg1->m58_hi = 0x1;
    (&apArg1->m5a)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141ee9be0

// @f4 0x141ee9ec0
// hkbLayer::hkbLayer   hkblayer.cpp:60
namespace f4m_141ee9ed0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142e9f7d8[];

Object* hkbLayer_ctor_2(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e9f7d8;
    return apArg1;
}
}   // namespace f4m_141ee9ed0
