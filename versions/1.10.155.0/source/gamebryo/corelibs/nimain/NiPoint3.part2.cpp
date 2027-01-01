#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <xmmintrin.h>

// @f4 0x141b8fa70
// NiPoint3::InitSqrtTable   nipoint3.cpp:65
namespace f4m_141b8fa80 {
extern void* NiMalloc(size_t bytes);

unsigned* NiPoint3_InitSqrtTable()
{
    unsigned* table = static_cast<unsigned*>(NiMalloc(256 * sizeof(unsigned)));
    float sample;
    unsigned* bits = reinterpret_cast<unsigned*>(&sample);
    for (unsigned index = 0; index < 128; ++index) {
        *bits = (index << 16) | 0x3f800000;
        sample = sqrtf(sample);
        table[index] = *bits & 0x007fffff;

        *bits = (index << 16) | 0x40000000;
        sample = sqrtf(sample);
        table[index + 128] = *bits & 0x007fffff;
    }
    return table;
}
}   // namespace f4m_141b8fa80
