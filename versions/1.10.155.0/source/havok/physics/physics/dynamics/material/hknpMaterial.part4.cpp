#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>
#include <stdint.h>

// @f4 0x1414b0f20
// hkMath::max2<hkUFloat8,hkUFloat8>   hkssemathfuncs.inl:823
namespace f4m_1414b0f30 {
// src: PC_PDB_2019 0x1414b0f30
template hkUFloat8 hkMath::max2<hkUFloat8, hkUFloat8>(hkUFloat8, hkUFloat8);
}   // namespace f4m_1414b0f30

// @f4 0x1414b11c0
// hkUFloat8::operator float   hkufloat8.h:86
namespace f4m_1414b11d0 {
uint16_t hkUFloat8_getEncodedFloat(uint8_t v);

union FloatBits_1414b11d0 { uint32_t u; float f; };

struct Src_1414b11d0 { uint8_t v; float hkUFloat8_op_convert(); };
float Src_1414b11d0::hkUFloat8_op_convert()
{
    uint16_t h = hkUFloat8_getEncodedFloat(v);
    FloatBits_1414b11d0 b;
    b.u = ((uint32_t)h + 0x3b800) << 12;
    return h ? b.f : 0.0f;
}
}   // namespace f4m_1414b11d0
