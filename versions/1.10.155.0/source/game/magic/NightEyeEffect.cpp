#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/nighteyeeffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace {

ActiveEffectFactory::AutoAERegistrar nighteyeRegistrar(EffectArchetypes::NIGHT_EYE, NightEyeEffect::Instantiate, 0,
    ActiveEffect::CheckTargetActorsOnly);

}  // namespace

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

ActiveEffect *NightEyeEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new NightEyeEffect(apCaster, apSpell, apEffect);
}

void NightEyeEffect::ApplyVisualEffect() {}
