#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de70c0
// hkColor::staticClass   hkcolorreflection.cpp:54
namespace f4m_141de70d0 {
extern unsigned char hkColorClass_f[];

void* hkColor_staticClass()
{
    return hkColorClass_f;
}
}   // namespace f4m_141de70d0

// @f4 0x141de70d0
// cleanupLoadedObjecthkColor   hkcolorreflection.cpp:61
namespace f4m_141de70e0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkColor_f() {
}
}   // namespace f4m_141de70e0

// @f4 0x142aff2c0
// `dynamic initializer for 'hkColorClass''   hkcolorreflection.cpp:51
namespace f4m_142aff2d0 {
extern unsigned char hkColorClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkColorClass()
{
    hkClass_ctor(hkColorClass_f, "hkColor", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aff2d0
