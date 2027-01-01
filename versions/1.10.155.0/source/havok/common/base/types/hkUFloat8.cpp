#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14174cb20
// hkUFloat8::getEncodedFloat   hkufloat8.cpp:12
namespace f4m_14174cb30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern const uint16_t encodedFloats[];

uint16_t hkUFloat8_getEncodedFloat(uint8_t index)
{
    return encodedFloats[index];
}
}   // namespace f4m_14174cb30
