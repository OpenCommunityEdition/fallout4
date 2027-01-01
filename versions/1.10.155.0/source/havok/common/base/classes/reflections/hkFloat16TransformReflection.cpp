#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7860
// cleanupLoadedObjecthkFloat16Transform   hkfloat16transformreflection.cpp:68
namespace f4m_141de7870 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkFloat16Transform_f() {
}
}   // namespace f4m_141de7870

// @f4 0x142affda0
// `dynamic initializer for 'hkFloat16TransformClass''   hkfloat16transformreflection.cpp:58
namespace f4m_142affdb0 {
extern unsigned char hkFloat16Transform_Members[];
extern unsigned char hkFloat16TransformClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkFloat16TransformClass()
{
    hkClass_ctor(hkFloat16TransformClass_f, "hkFloat16Transform", 0, 24, 0, 0, 0, 0, hkFloat16Transform_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142affdb0
