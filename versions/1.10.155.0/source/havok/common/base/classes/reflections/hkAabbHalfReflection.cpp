#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ab49e0
// cleanupLoadedObjecthkAabbHalf   hkaabbhalfreflection.cpp:65
namespace f4m_141ab49f0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkAabbHalf_f() {
}
}   // namespace f4m_141ab49f0

// @f4 0x142aea500
// `dynamic initializer for 'hkAabbHalfClass''   hkaabbhalfreflection.cpp:55
namespace f4m_142aea510 {
extern unsigned char hkAabbHalfClass_Members[];
extern unsigned char hkAabbHalfClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkAabbHalfClass()
{
    hkClass_ctor(hkAabbHalfClass_f, "hkAabbHalf", 0, 16, 0, 0, 0, 0, hkAabbHalfClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142aea510
