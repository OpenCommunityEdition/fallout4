#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/absorbeffect.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace {

ActiveEffectFactory::AutoAERegistrar absorbRegistrar(EffectArchetypes::ABSORB, AbsorbEffect::Instantiate, 0,
    ValueModifierEffect::CheckTarget);

}  // namespace

AbsorbEffect::AbsorbEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell, apEffect) {}

ActiveEffect *AbsorbEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new AbsorbEffect(apCaster, apSpell, apEffect);
}

void AbsorbEffect::ModifyOnFinish(Actor *apCaster, Actor *apTarget, float afMagnitude) {
    ValueModifierEffect::ModifyOnFinish(apCaster, apTarget, afMagnitude);
    ValueModifierEffect::ModifyOnFinish(apTarget, apCaster, -afMagnitude);
}
