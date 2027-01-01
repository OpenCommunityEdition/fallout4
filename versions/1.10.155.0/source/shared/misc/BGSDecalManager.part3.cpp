#include "f4_common.h"


// @f4 0x1401893c0
// `anonymous namespace'::BSTempEffectScreenSpaceDecal::Update   bgsdecalmanager.cpp:148
namespace f4m_1401893d0 {
// src: RTTI (`anonymous namespace'::BSTempEffectScreenSpaceDecal)
struct BSTempEffectScreenSpaceDecal {
    char gap_00[0x10];
    float startTime;
    char gap_14[0x0c];
    float endTime;
    char gap_24[0x14];
    void* decal;
};

struct ScreenSpaceDecalState {
    char gap_00[0xc0];
    float lifetimeFraction;
};

extern float DAT_142c48d60;

bool BSTempEffect_Update(BSTempEffectScreenSpaceDecal* self);

bool BSTempEffectScreenSpaceDecal_Update(BSTempEffectScreenSpaceDecal* self)
{
    if (self->decal == nullptr)
        return false;

    bool result = BSTempEffect_Update(self);
    if (!result) {
        float elapsed = self->endTime - self->startTime;
        if (elapsed >= 0.0f && elapsed <= DAT_142c48d60) {
            static_cast<ScreenSpaceDecalState*>(self->decal)->lifetimeFraction = DAT_142c48d60 - elapsed;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1401893d0
