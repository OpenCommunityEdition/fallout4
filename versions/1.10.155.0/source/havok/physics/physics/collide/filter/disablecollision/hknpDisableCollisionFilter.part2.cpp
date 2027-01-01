#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141f92880
// hknpDisableCollisionFilter::hknpDisableCollisionFilter   hknpdisablecollisionfilter.cpp:18
namespace f4m_141f92890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e902c8[];

Object* hknpDisableCollisionFilter_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142e902c8;
    return apArg1;
}
}   // namespace f4m_141f92890
