#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8a20
// cleanupLoadedObjecthkMotionState   hkmotionstatereflection.cpp:78
namespace f4m_141de8a30 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkMotionState_f() {
}
}   // namespace f4m_141de8a30

// @f4 0x142b00680
// `dynamic initializer for 'hkMotionStateClass''   hkmotionstatereflection.cpp:68
namespace f4m_142b00690 {
extern unsigned char hkMotionState_Members[];
extern unsigned char hkMotionStateClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMotionStateClass()
{
    hkClass_ctor(hkMotionStateClass_f, "hkMotionState", 0, 176, 0, 0, 0, 0, hkMotionState_Members, 10, 0, 0, 0, 3);
}
}   // namespace f4m_142b00690
