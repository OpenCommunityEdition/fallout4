#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/etherealizationeffect.h"
#include "game/magic/magictarget.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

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
