#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x141aabcf0
// hkDisplayCylinder::hkDisplayCylinder   hkdisplaycylinder.cpp:17
namespace f4m_141aabd00 {
struct hkDisplayCylinder;
struct Object2;
struct Object3;

struct hkDisplayCylinder
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    int m60; // +0x60
    uint8_t pad64[0xc];
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    float m_radius; // +0x90
    int m_numSides; // +0x94
    int m_numHeightSegments; // +0x98
};

struct Object2
{
    __m128 m0; // +0x0
};

struct Object3
{
    __m128 m0; // +0x0
};


extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern unsigned char DAT_142dd50d8[];
extern unsigned char DAT_142e06a08[];

hkDisplayCylinder* hkDisplayCylinder_ctor(hkDisplayCylinder* apThis, Object2* top, Object3* bottom, float radius, int numSides, int numHeightSegments)
{
    apThis->m8 = 0xffff0001;
    apThis->m10 = 0;
    apThis->m60 = 9;
    (&apThis->m0)[0] = DAT_142dd50d8;
    apThis->m20 = DAT_143828620;
    apThis->m30 = DAT_143828630;
    apThis->m40 = DAT_143828640;
    apThis->m50 = _mm_setzero_ps();
    (&apThis->m0)[0] = DAT_142e06a08;
    apThis->m_numSides = numSides;
    apThis->m_numHeightSegments = numHeightSegments;
    apThis->m70 = (&top->m0)[0];
    __m128 value2 = (&bottom->m0)[0];
    apThis->m_radius = radius;
    apThis->m80 = value2;
    return apThis;
}
}   // namespace f4m_141aabd00
