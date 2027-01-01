#include "game/ai/actor.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/actormagiccaster.local.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

ClearControllerEnchantmentEffectsVisitor::ClearControllerEnchantmentEffectsVisitor(ReferenceEffectController *apController) :
                                                                                   pController(apController) {}

}  // namespace

void ActorMagicCaster::ClearMagicNode() {
    pMagicNode = 0;
}

void ActorMagicCaster::SetSkipCheckCast() {
    uiFlags |= SKIP_CHECK_CAST;
}

void ActorMagicCaster::UpdateLight() {}

void ActorMagicCaster::FinishCastImpl() {
    if (pCasterActor) {
        pCasterActor->SetWantCasting(eCastingSource, false);
        pCasterActor->SetDualCasting(false);
    }
    uiFlags &= ~0x3;
    fCostCharged = 0.0f;
}

Actor *ActorMagicCaster::GetCasterAsActor() const {
    return pCasterActor;
}

TESObjectREFR *ActorMagicCaster::GetCasterStatsObject() const {
    return pCasterActor;
}

MagicSystem::CastingSource ActorMagicCaster::GetCastingSource() const {
    return eCastingSource;
}

bool ActorMagicCaster::GetIsDualCasting() const {
    return (uiFlags & DUAL_CAST) != 0;
}

void ActorMagicCaster::SetDualCasting(bool abValue) {
    if (abValue)
        uiFlags |= DUAL_CAST;
    else
        uiFlags &= ~DUAL_CAST;
}
