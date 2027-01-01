#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x142ae9fc0
// `dynamic initializer for 'hkxVertexAnimationUsageMapClass''   hkxvertexanimationreflection.cpp:62
namespace f4m_142ae9fd0 {
extern unsigned char hkxVertexAnimation_UsageMapClass_Members_f[];
extern unsigned char hkxVertexAnimationUsageMapClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxVertexAnimationUsageMapClass()
{
    hkClass_ctor(hkxVertexAnimationUsageMapClass_f, "hkxVertexAnimationUsageMap", 0, 4, 0, 0, 0, 0, hkxVertexAnimation_UsageMapClass_Members_f, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9fd0
