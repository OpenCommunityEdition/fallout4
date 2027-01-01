#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae29f0
// `dynamic initializer for 'hkbGeneratorClass''   hkbgeneratorreflection.cpp:62
namespace f4m_142ae2a00 {
extern unsigned char hkbGenerator_Members[];
extern unsigned char hkbGeneratorClass_f[];
extern unsigned char hkbNodeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorClass()
{
    hkClass_ctor(hkbGeneratorClass_f, "hkbGenerator", hkbNodeClass, 136, 0, 0, 0, 0, hkbGenerator_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2a00
