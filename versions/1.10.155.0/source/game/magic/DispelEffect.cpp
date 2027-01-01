#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/dispeleffect.h"
#include "game/magic/dispeleffect.local.h"
#include "game/magic/magictarget.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace { bool CheckDispelEffectTarget(ActiveEffectFactory::CheckTargetArgs &); }

namespace {

bool CheckDispelEffectTarget(ActiveEffectFactory::CheckTargetArgs &arArgs) {
    return dynamic_cast<Actor *>(arArgs.pTarget) != 0;
}

ActiveEffectFactory::AutoAERegistrar dispelRegistrar(EffectArchetypes::DISPEL, DispelEffect::Instantiate, 0, CheckDispelEffectTarget);

}  // namespace

DispelEffect::DispelEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

namespace {

DispelAppropriateEffectsVisitor::DispelAppropriateEffectsVisitor(ActiveEffect *apDispeller, Actor *apCostActor) : spDispeller(apDispeller),
                                                                 pCost(apCostActor) {}

}  // namespace

ActiveEffect *DispelEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new DispelEffect(apCaster, apSpell, apEffect);
}
