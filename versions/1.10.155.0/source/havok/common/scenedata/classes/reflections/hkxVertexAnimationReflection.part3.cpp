#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x142aea020
// `dynamic initializer for 'hkxVertexAnimation_UsageMapClass_Members''   hkxvertexanimationreflection.cpp:44
namespace f4m_142aea030 {
extern uint64_t hkxVertexDescriptionDataUsageEnum;
extern uint64_t DAT_143840560;

void init_hkxVertexAnimation_UsageMapClass_Members()
{
    DAT_143840560 = hkxVertexDescriptionDataUsageEnum;
}
}   // namespace f4m_142aea030
