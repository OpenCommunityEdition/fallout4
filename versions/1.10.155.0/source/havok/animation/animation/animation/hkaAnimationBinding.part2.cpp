#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419ab730
// hkaAnimationBinding::setIdentity   hkaanimationbinding.cpp:88
namespace f4m_1419ab740 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0xc];
    int m38; // +0x38
};


int hkaAnimationBinding_setIdentity(Object* apArg1)
{
    apArg1->m28 = 0;
    apArg1->m38 = 0;
    return 0;
}
}   // namespace f4m_1419ab740
