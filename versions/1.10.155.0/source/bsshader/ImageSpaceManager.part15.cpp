#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstring>
#include "BSTArray.h"

// @f4 0x142809120
// ImageSpaceEffect::UpdateComputeShaderParam   imagespaceeffect.h:65
namespace f4m_142809130 {
class BSImagespaceShaderVatsTargetDebug;

void ImageSpaceEffect_UpdateComputeShaderParam(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142809130

// @f4 0x142809130
// ImageSpaceEffect::UpdateParams   imagespaceeffect.h:185
namespace f4m_142809140 {
class BSImagespaceShaderVatsTargetDebug;

bool ImageSpaceEffect_UpdateParams(const BSImagespaceShaderVatsTargetDebug*)
{
    return false;
}
}   // namespace f4m_142809140

// @f4 0x142809140
// ImageSpaceEffect::UseDynamicResolution   imagespaceeffect.h:101
namespace f4m_142809150 {
uint32_t ImageSpaceEffect_UseDynamicResolution(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0xa8);
}
}   // namespace f4m_142809150
