#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x142afd690
// `dynamic initializer for 'hkbLayerGeneratorLayerInternalStateClass''   hkblayergeneratorreflection.cpp:91
namespace f4m_142afd6a0 {
extern unsigned char hkbLayerGeneratorLayerInternalStateEnums[];
extern unsigned char hkbLayerGenerator_LayerInternalStateClass_Members_f[];
extern unsigned char hkbLayerGeneratorLayerInternalStateClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbLayerGeneratorLayerInternalStateClass()
{
    hkClass_ctor(hkbLayerGeneratorLayerInternalStateClass_f, "hkbLayerGeneratorLayerInternalState", 0, 16, 0, 0, hkbLayerGeneratorLayerInternalStateEnums, 1, hkbLayerGenerator_LayerInternalStateClass_Members_f, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142afd6a0
