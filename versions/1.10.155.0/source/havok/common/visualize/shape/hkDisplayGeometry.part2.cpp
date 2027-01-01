#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141927fc0
// hkDisplayGeometry::~hkDisplayGeometry   hkdisplaygeometry.cpp:13
namespace f4m_141927fd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd50d8[];

void* hkDisplayGeometry_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd50d8;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
        apArg1->m10 = 0;
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141927fd0
