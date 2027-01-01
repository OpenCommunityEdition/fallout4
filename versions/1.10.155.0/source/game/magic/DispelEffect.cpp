#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/dispeleffect.h"
#include "game/magic/dispeleffect.local.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

DispelEffect::DispelEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

namespace {

DispelAppropriateEffectsVisitor::DispelAppropriateEffectsVisitor(ActiveEffect *apDispeller, Actor *apCostActor) : spDispeller(apDispeller),
                                                                 pCost(apCostActor) {}

}  // namespace
