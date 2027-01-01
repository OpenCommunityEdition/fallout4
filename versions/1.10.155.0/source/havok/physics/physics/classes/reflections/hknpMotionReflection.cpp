#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a340
// cleanupLoadedObjecthknpMotion   hknpmotionreflection.cpp:86
namespace f4m_141e0a350 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpMotion_f() {
}
}   // namespace f4m_141e0a350

// @f4 0x142b13200
// `dynamic initializer for 'hknpMotionClass''   hknpmotionreflection.cpp:76
namespace f4m_142b13210 {
extern unsigned char hknpMotion_Members[];
extern unsigned char hknpMotionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpMotionClass()
{
    hkClass_ctor(hknpMotionClass_f, "hknpMotion", 0, 128, 0, 0, 0, 0, hknpMotion_Members, 16, 0, 0, 0, 2);
}
}   // namespace f4m_142b13210
