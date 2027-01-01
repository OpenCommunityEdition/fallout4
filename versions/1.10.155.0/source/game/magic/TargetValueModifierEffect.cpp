#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/targetvaluemodifiereffect.h"
#include "game/magic/targetvaluemodifiereffect.local.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/magic/effectarchetype.h"

namespace {

ActiveEffectFactory::AutoAERegistrar demoralizeRegistrar(EffectArchetypes::DEMORALIZE, TargetValueModifierEffect::Instantiate, 0,
    TargetValueModifierEffect::CheckTarget);

ActiveEffectFactory::AutoAERegistrar turnUndeadRegistrar(EffectArchetypes::TURN_UNDEAD, TargetValueModifierEffect::Instantiate, 0,
    TurnUndeadEffect::CheckTarget);

ActiveEffectFactory::AutoAERegistrar rallyRegistrar(EffectArchetypes::RALLY, TargetValueModifierEffect::Instantiate, 0,
    TargetValueModifierEffect::CheckTarget);

ActiveEffectFactory::AutoAERegistrar calmRegistrar(EffectArchetypes::CALM, TargetValueModifierEffect::Instantiate, 0,
    TargetValueModifierEffect::CheckTarget);

ActiveEffectFactory::AutoAERegistrar frenzyRegistrar(EffectArchetypes::FRENZY, TargetValueModifierEffect::Instantiate, 0,
    TargetValueModifierEffect::CheckTarget);

ActiveEffectFactory::AutoAERegistrar banishRegistrar(EffectArchetypes::BANISH, TargetValueModifierEffect::Instantiate, 0,
    TargetValueModifierEffect::CheckTarget);

}  // namespace

void FrenzyEffect::Start() {
    if (QTarget()) {
        Actor *pTargetAsActor = QTarget()->GetTargetAsActor();
        if (pTargetAsActor && pTargetAsActor->QCombatController())
            pTargetAsActor->StopCombat();
    }
    TargetValueModifierEffect::Start();
}

namespace {

FinishFrenzyFunctor::FinishFrenzyFunctor(Actor *apTargetActor) : spTargetActor(apTargetActor) {}

}  // namespace

void BanishEffect::Start() {
    if ((QTarget() ? QTarget()->GetTargetAsActor() : 0)->CheckSummonedActor(true))
        SetMagnitude(0.0f);
    else
        TargetValueModifierEffect::Start();
}

bool TargetValueModifierEffect::GetAllowMultipleCastingSourceStacking() const {
    return false;
}

float RallyEffect::GetTargetValue() const {
    return 4.0f;
}

float DemoralizeEffect::GetTargetValue() const {
    return 0.0f;
}

float CalmEffect::GetTargetValue() const {
    return -1.0f;
}

float FrenzyEffect::GetTargetValue() const {
    return 3.0f;
}
