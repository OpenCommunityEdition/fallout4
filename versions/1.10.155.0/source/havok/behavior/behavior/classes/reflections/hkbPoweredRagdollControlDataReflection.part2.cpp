#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x142b01a10
// `dynamic initializer for 'hkbPoweredRagdollControlDataClass''   hkbpoweredragdollcontroldatareflection.cpp:148
namespace f4m_142b01a20 {
extern unsigned char hkbPoweredRagdollControlData_Default[];
extern unsigned char hkbPoweredRagdollControlDataClass_Members[];
extern unsigned char hkbPoweredRagdollControlDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbPoweredRagdollControlDataClass()
{
    hkClass_ctor(hkbPoweredRagdollControlDataClass_f, "hkbPoweredRagdollControlData", 0, 32, 0, 0, 0, 0, hkbPoweredRagdollControlDataClass_Members, 5, hkbPoweredRagdollControlData_Default, 0, 0, 3);
}
}   // namespace f4m_142b01a20
