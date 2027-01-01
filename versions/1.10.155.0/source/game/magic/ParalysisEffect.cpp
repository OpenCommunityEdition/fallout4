#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/paralysiseffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace { bool CheckTarget(ActiveEffectFactory::CheckTargetArgs &); }

namespace {

ActiveEffectFactory::AutoAERegistrar paralyzeRegistrar(EffectArchetypes::PARALYZE, ParalysisEffect::Instantiate, 0, CheckTarget);

}  // namespace

ParalysisEffect::ParalysisEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster, apSpell,
                                 apEffect) {}

void ParalysisEffect::Update(float afSecondsElapsed) {
    ValueModifierEffect::Update(afSecondsElapsed);
    if (QTarget()) {
        Actor *pTargetAsActor = QTarget()->GetTargetAsActor();
        if (pTargetAsActor && pTargetAsActor->IsDead(true))
            Dispel(true);
    }
}

ActiveEffect *ParalysisEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new ParalysisEffect(apCaster, apSpell, apEffect);
}
