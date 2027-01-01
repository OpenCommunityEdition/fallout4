#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141bfbc00
// NiIntersector::NiIntersector   niintersector.cpp:24
namespace f4m_141bfbc10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
};

extern unsigned char DAT_142e1c1b8[];

Object* NiIntersector_ctor(Object* apArg1, float apArg2, float apArg3, float apArg4, int apArg5)
{
    apArg1->m0 = DAT_142e1c1b8;
    (&apArg1->m24)[0] = 0x7f7fffff;
    apArg1->m28 = 0x7f7fffff;
    apArg1->m2c = 0x7f7fffff;
    apArg1->m30 = 0x7f7fffff;
    apArg1->m34 = 0x7f7fffff;
    apArg1->m38 = 0x7f7fffff;
    (&apArg1->m18)[0] = apArg5;
    apArg1->m10 = 1.0f / apArg3;
    apArg1->m8 = apArg2;
    apArg1->mc = apArg3;
    apArg1->m1c = 0;
    apArg1->m20 = 0x7f7fffff;
    apArg1->m14 = apArg4;
    return apArg1;
}
}   // namespace f4m_141bfbc10
