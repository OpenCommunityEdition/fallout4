#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8be0
// hkQTransformf::staticClass   hkqtransformfreflection.cpp:59
namespace f4m_141de8bf0 {
extern unsigned char hkQTransformfClass_f[];

void* hkQTransformf_staticClass()
{
    return hkQTransformfClass_f;
}
}   // namespace f4m_141de8bf0

// @f4 0x141de8bf0
// finishLoadedObjecthkQTransformf   hkqtransformfreflection.cpp:66
namespace f4m_141de8c00 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkQTransformf_f() {
}
}   // namespace f4m_141de8c00

// @f4 0x141de8c00
// cleanupLoadedObjecthkQTransformf   hkqtransformfreflection.cpp:72
namespace f4m_141de8c10 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkQTransformf_f() {
}
}   // namespace f4m_141de8c10

// @f4 0x142b009c0
// `dynamic initializer for 'hkQTransformfClass''   hkqtransformfreflection.cpp:56
namespace f4m_142b009d0 {
extern unsigned char hkQTransformfClass_Members[];
extern unsigned char hkQTransformfClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkQTransformfClass()
{
    hkClass_ctor(hkQTransformfClass_f, "hkQTransformf", 0, 32, 0, 0, 0, 0, hkQTransformfClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b009d0
