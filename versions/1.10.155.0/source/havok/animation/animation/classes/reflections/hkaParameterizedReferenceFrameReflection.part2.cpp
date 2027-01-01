#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x142b13bd0
// `dynamic initializer for 'hkaParameterizedReferenceFrameClass''   hkaparameterizedreferenceframereflection.cpp:52
namespace f4m_142b13be0 {
extern unsigned char hkaParameterizedReferenceFrameClass_f[];
extern unsigned char hkaDefaultAnimatedReferenceFrameClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkaParameterizedReferenceFrameClass()
{
    hkClass_ctor(hkaParameterizedReferenceFrameClass_f, "hkaParameterizedReferenceFrame", hkaDefaultAnimatedReferenceFrameClass, 96, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b13be0
