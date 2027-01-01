#include "game/magic/magictarget.h"
#include "game/magic/nonactormagictarget.h"
#include "shared/tesforms/world/tesobjectrefr.h"

TESObjectREFR *NonActorMagicTarget::GetTargetStatsObject() {
    return pTargetObject;
}

void NonActorMagicTarget::SetTargetStatsObject(TESObjectREFR *apTarget) {
    pTargetObject = apTarget;
}

ActiveEffectList *NonActorMagicTarget::GetActiveEffectList() {
    return &lActiveEffectList;
}

bool NonActorMagicTarget::CanAddActiveEffect() const {
    return true;
}
