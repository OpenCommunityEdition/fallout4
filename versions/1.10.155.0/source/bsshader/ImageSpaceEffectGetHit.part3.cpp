#include "f4_common.h"


// @f4 0x142899c30
// ImageSpaceEffectGetHit::IsActive   imagespaceeffectgethit.cpp:141
namespace f4m_142899c40 {
struct FUN_142899c40_State
{
    uint8_t unk00[0xec];
    float   value; // 0xec
};

extern bool ImageSpaceEffectGetHit_bDisable;
extern FUN_142899c40_State* ImageSpaceManager_pInstance;

// Reasoned: whether not suppressed and the value is positive.
bool ImageSpaceEffectGetHit_IsActive()
{
    return !ImageSpaceEffectGetHit_bDisable && ImageSpaceManager_pInstance->value > 0.0f;
}
}   // namespace f4m_142899c40
