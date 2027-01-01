#include "bscore/bscoretypes.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/actor_combat.local.h"
#include "game/ai/aiprocess.h"
#include "game/ai/cachedvalues.h"
#include "shared/tesforms/character/bgsequipslot.h"

SettingT<INISettingCollection> bCombatDisableAmmoUsage("bCombatDisableAmmoUsage:Combat", false);

namespace CachedUtils {

void SetCachedDPS(const Actor &arOwner, float afDPS) {
    CachedValues *pCachedValues = arOwner.GetCurrentAIProcess() ? arOwner.GetCurrentAIProcess()->QCachedValues() : 0;
    if (pCachedValues) {
        pCachedValues->iFlags |= CachedValues::CVF_DPS;
        pCachedValues->fCachedDPS = afDPS;
    }
}

void SetCachedOwnerIsInCombatantFaction(const Actor &arOwner, bool abVal) {
    CachedValues *pCachedValues = arOwner.GetCurrentAIProcess() ? arOwner.GetCurrentAIProcess()->QCachedValues() : 0;
    if (pCachedValues) {
        if (abVal)
            pCachedValues->uiBooleanValues |= CachedValues::CVF_DPS;
        else
            pCachedValues->uiBooleanValues &= ~CachedValues::CVF_DPS;
        pCachedValues->iFlags |= CachedValues::CVF_OWNER_IS_IN_COMBATANT_FACTION;
    }
}

}  // namespace CachedUtils

SettingT<INISettingCollection> bPlayerAlwaysStaggered("bPlayerAlwaysStaggered:Combat", true);

GetCurrentWeaponHealthPctFunctor::GetCurrentWeaponHealthPctFunctor(const BGSEquipSlot *apEquipSlot) : pCurrentObject(0), pEquipSlot(apEquipSlot), fHealth(0.0f), eResult(BSContainer::Continue) {}

float GetCurrentWeaponHealthPctFunctor::QHealthPct() const {
    return fHealth;
}

namespace {

hknpBSIgnorePoseBoundForActorsInFurnitureCollector::~hknpBSIgnorePoseBoundForActorsInFurnitureCollector() {}

}  // namespace
