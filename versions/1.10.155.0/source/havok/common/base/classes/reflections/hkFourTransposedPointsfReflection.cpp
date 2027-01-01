#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7870
// hkFourTransposedPointsf::staticClass   hkfourtransposedpointsfreflection.cpp:58
namespace f4m_141de7880 {
extern unsigned char hkFourTransposedPointsfClass_f[];

void* hkFourTransposedPointsf_staticClass()
{
    return hkFourTransposedPointsfClass_f;
}
}   // namespace f4m_141de7880

// @f4 0x141de7880
// cleanupLoadedObjecthkFourTransposedPointsf   hkfourtransposedpointsfreflection.cpp:65
namespace f4m_141de7890 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkFourTransposedPointsf_f() {
}
}   // namespace f4m_141de7890

// @f4 0x142affe00
// `dynamic initializer for 'hkFourTransposedPointsfClass''   hkfourtransposedpointsfreflection.cpp:55
namespace f4m_142affe10 {
extern const char hkFourTransposedPointsfClass_Members[];
extern unsigned char hkFourTransposedPointsfClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkFourTransposedPointsfClass()
{
    hkClass_ctor(hkFourTransposedPointsfClass_f, "hkFourTransposedPointsf", 0, 48, 0, 0, 0, 0, hkFourTransposedPointsfClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142affe10
