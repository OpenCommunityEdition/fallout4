#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8d10
// hkSphere::staticClass   hkspherereflection.cpp:58
namespace f4m_141de8d20 {
extern unsigned char hkSphereClass_f[];

void* hkSphere_staticClass()
{
    return hkSphereClass_f;
}
}   // namespace f4m_141de8d20

// @f4 0x141de8d20
// cleanupLoadedObjecthkSphere   hkspherereflection.cpp:65
namespace f4m_141de8d30 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSphere_f() {
}
}   // namespace f4m_141de8d30

// @f4 0x142b00bd0
// `dynamic initializer for 'hkSphereClass''   hkspherereflection.cpp:55
namespace f4m_142b00be0 {
extern unsigned char hkSphere_Members[];
extern unsigned char hkSphereClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSphereClass()
{
    hkClass_ctor(hkSphereClass_f, "hkSphere", 0, 16, 0, 0, 0, 0, hkSphere_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b00be0
