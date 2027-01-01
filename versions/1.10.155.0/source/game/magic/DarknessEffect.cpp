#include "game/ai/actor.h"
#include "game/magic/darknesseffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

DarknessEffect::DarknessEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell,
                               apEffect) {}
