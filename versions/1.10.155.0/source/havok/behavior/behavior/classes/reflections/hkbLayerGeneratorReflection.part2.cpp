#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x142afd760
// `dynamic initializer for 'hkbLayerGenerator_LayerInternalStateClass_Members''   hkblayergeneratorreflection.cpp:72
namespace f4m_142afd770 {
extern uint64_t hkbLayerGeneratorLayerInternalStateFadingStateEnum;
extern uint64_t DAT_1438587b8;

void init_hkbLayerGenerator_LayerInternalStateClass_Members()
{
    DAT_1438587b8 = hkbLayerGeneratorLayerInternalStateFadingStateEnum;
}
}   // namespace f4m_142afd770
