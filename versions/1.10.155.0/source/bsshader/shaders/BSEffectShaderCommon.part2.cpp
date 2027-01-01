#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428df990
// BSEffectShaderMacros::GetPixelShaderID   bseffectshadercommon.cpp:320
namespace f4m_1428df9a0 {
uint32_t BSEffectShaderMacros_GetPixelShaderID(uint32_t flags)
{
    if ((flags & 0x200) == 0)
        flags &= 0xfffffffd;
    return flags & 0xdffbffff;
}
}   // namespace f4m_1428df9a0
