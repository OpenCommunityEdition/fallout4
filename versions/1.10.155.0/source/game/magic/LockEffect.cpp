#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/lockeffect.h"
#include "game/magic/magictarget.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

bool CheckLockEffectTarget(ActiveEffectFactory::CheckTargetArgs &arArgs) {
    return arArgs.pTarget->GetTargetStatsObject() && !arArgs.pTarget->MagicTargetIsActor() &&
        (TESObjectREFR::IsReferenceFormType(DOOR_ID) || TESObjectREFR::IsReferenceFormType(CONT_ID));
}

}  // namespace

LockEffect::LockEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

void LockEffect::Start() {
    TESObjectREFR *pTargetStatsObject = QTarget()->GetTargetStatsObject();
    if (pTargetStatsObject && !QTarget()->MagicTargetIsActor()) {
        REFR_LOCK *pLock = pTargetStatsObject->GetLock();
        if (pLock && ((pLock->cFlags & 2) == 0 || (pLock->cFlags & 1) != 0)) {
            Dispel(false);
        } else {
            REFR_LOCK *pAddLock = pTargetStatsObject->AddLock();
            float fMagnitude2 = GetMagnitude();
            pAddLock->pKey = 0;
            pAddLock->cFlags = 2;
            pAddLock->cBaseLevel = static_cast<unsigned char>(static_cast<int>(fMagnitude2));
            pAddLock->SetLocked(true);
            pTargetStatsObject->AddLockChange();
        }
    }
}
