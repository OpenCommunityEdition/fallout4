#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/nighteyeeffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

NightEyeEffect::NightEyeEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell,
                               apEffect) {}

void NightEyeEffect::Start() {
    SetMagnitude(1.0f);
    ValueModifierEffect::Start();
    if (QTarget()->GetTargetStatsObject())
        QTarget()->GetTargetStatsObject();
}

void NightEyeEffect::Update(float afSecondsElapsed) {
    ValueModifierEffect::Update(afSecondsElapsed);
}

void NightEyeEffect::Finish() {
    ValueModifierEffect::Finish();
    if (QTarget()->GetTargetStatsObject())
        QTarget()->GetTargetStatsObject();
}

void NightEyeEffect::ApplyVisualEffect() {}
