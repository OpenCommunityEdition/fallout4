#include "game/ai/actor.h"
#include "game/magic/absorbeffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

AbsorbEffect::AbsorbEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell, apEffect) {}

void AbsorbEffect::ModifyOnFinish(Actor *apCaster, Actor *apTarget, float afMagnitude) {
    ValueModifierEffect::ModifyOnFinish(apCaster, apTarget, afMagnitude);
    ValueModifierEffect::ModifyOnFinish(apTarget, apCaster, -afMagnitude);
}
