#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x141e1a970
// hknpFixedClosestHitCollector::reset   hknpfixedclosesthitcollector.cpp:18
namespace f4m_141e1a980 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern __m128 DAT_143828670;

struct hknpFixedClosestHitCollector
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
    __m128 unknown010;
    uint64_t unknown020;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
};

void hknpFixedClosestHitCollector_reset(hknpFixedClosestHitCollector* object)
{
    object->unknown028 = 0;
    __m128 value = DAT_143828670;
    object->unknown008 = 0;
    object->unknown030 = 0x7fffffff;
    object->unknown010 = value;
}
}   // namespace f4m_141e1a980
