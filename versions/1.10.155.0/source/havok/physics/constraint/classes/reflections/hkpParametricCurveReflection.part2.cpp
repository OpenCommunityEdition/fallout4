#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x142affc10
// `dynamic initializer for 'hkpParametricCurveClass''   hkpparametriccurvereflection.cpp:53
namespace f4m_142affc20 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkpParametricCurveClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkpParametricCurveClass()
{
    hkClass_ctor(hkpParametricCurveClass_f, "hkpParametricCurve", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142affc20
