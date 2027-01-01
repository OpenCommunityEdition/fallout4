#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <xmmintrin.h>

// @f4 0x141b8f7c0
// NiPoint3::GetUnclampedZAngleFromVector   nipoint3.cpp:113
namespace f4m_141b8f7d0 {
class NiPoint3;
class NiPoint3 {
public:
    float GetUnclampedZAngleFromVector() const;
};

extern float DEG_1;
extern float DEG_90;

// src: PC_PDB_2019 0x141b8f7d0
float NiPoint3::GetUnclampedZAngleFromVector() const
{
    uint8_t *self = (uint8_t *)this;
    float v1;
    float v2;

    v2 = *(float *)self;
    v1 = *(float *)(self + 4);
    if (v1 != 0.0f) {
        v2 = (float)atanf(v2 / v1);
        if (!(0.0f <= v1)) {
            return v2 + 3.1415927f;
        }
    }
    else {
        if (0.0f < v2) {
            return DEG_90;
        }
        if (v2 != 0.0f) {
            return DEG_1 * 270.0f;
        }
        v2 = 3.402823466e+38f;
    }
    return v2;
}
}   // namespace f4m_141b8f7d0
