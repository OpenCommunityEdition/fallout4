#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/etherealizationeffect.h"
#include "game/magic/magictarget.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace {

ActiveEffectFactory::AutoAERegistrar ehterealizeRegistrar(EffectArchetypes::ETHEREALIZE, EtherealizationEffect::Instantiate, 0,
    ActiveEffect::CheckTargetActorsOnly);

}  // namespace

EtherealizationEffect::EtherealizationEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell,
                                             apEffect) {}

void EtherealizationEffect::Start() {
    if (QTarget()) {
        Actor *pTargetAsActor = QTarget()->GetTargetAsActor();
        if (pTargetAsActor)
            pTargetAsActor->SetGhost(true);
    }
}

void EtherealizationEffect::Update(float afSecondsElapsed) {}

void EtherealizationEffect::Finish() {
    if (QTarget()) {
        Actor *pTargetAsActor = QTarget()->GetTargetAsActor();
        if (pTargetAsActor)
            pTargetAsActor->SetGhost(false);
    }
}

ActiveEffect *EtherealizationEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new EtherealizationEffect(apCaster, apSpell, apEffect);
}
