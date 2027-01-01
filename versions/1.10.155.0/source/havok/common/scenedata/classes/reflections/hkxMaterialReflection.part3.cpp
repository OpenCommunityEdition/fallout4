#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x142ae9ee0
// `dynamic initializer for 'hkxMaterial_TextureStageClass_Members''   hkxmaterialreflection.cpp:127
namespace f4m_142ae9ef0 {
extern uint64_t hkxMaterialTextureTypeEnum;
extern uint64_t DAT_143840488;

void init_hkxMaterial_TextureStageClass_Members()
{
    DAT_143840488 = hkxMaterialTextureTypeEnum;
}
}   // namespace f4m_142ae9ef0
