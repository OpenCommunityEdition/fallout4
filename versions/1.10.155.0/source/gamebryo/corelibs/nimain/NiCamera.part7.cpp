#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141bac510
// NiCamera::SetViewFrustum   nicamera.cpp:55
namespace f4m_141bac520 {
uint32_t NiCamera_SetViewFrustum(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg2 + 0x10);
    *reinterpret_cast<float*>(arg1 + 0x170) = value1;
    const float value131 = *reinterpret_cast<const float*>(arg2 + 0x14);
    const float value181 = *reinterpret_cast<const float*>(arg1 + 0x180);
    if (!(value1 >= (value131 / value181))) {
        *reinterpret_cast<float*>(arg1 + 0x170) = (value131 / value181);
    }
    const float value391 = *reinterpret_cast<const float*>(arg1 + 0x17c);
    const float value471 = *reinterpret_cast<const float*>(arg1 + 0x170);
    if (!(!(value391 > value471))) {
        *reinterpret_cast<float*>(arg1 + 0x170) = value391;
    }
    const uint32_t value641 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x160) = value641;
    const uint32_t value721 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x164) = value721;
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x168) = value811;
    const uint32_t value901 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x16c) = value901;
    const uint32_t value991 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x174) = value991;
    const uint8_t value1081 = *reinterpret_cast<const uint8_t*>(arg2 + 0x18);
    *reinterpret_cast<uint8_t*>(arg1 + 0x178) = static_cast<uint8_t>(static_cast<uint32_t>(value1081));
    return static_cast<uint32_t>(value1081);
}
}   // namespace f4m_141bac520
