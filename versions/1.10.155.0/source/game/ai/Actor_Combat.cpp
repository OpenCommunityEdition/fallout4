#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/actor_combat.local.h"
#include "game/ai/aiprocess.h"
#include "game/ai/cachedvalues.h"
#include "shared/tesforms/character/bgsequipslot.h"

namespace Bleedout { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace ContractedDisease { namespace { BSTEventSource<Event> &QEventSource(); } }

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

namespace Bleedout {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace Bleedout

namespace ContractedDisease {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfContractedDisease() {
    QEventSource().Notify(Event());
}

}  // namespace ContractedDisease

float Actor::GetBleedoutTimer() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetBleedoutTimer();
    return 0.0f;
}

void Actor::SetBleedoutTimer(float afBleedoutTimer) {
    if (pCurrentProcess)
        pCurrentProcess->SetBleedoutTimer(afBleedoutTimer);
}

float Actor::GetBleedoutMaxHealth() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetBleedoutMaxHealth();
    return 0.0f;
}

bool Actor::CheckBleedout(Actor *apAttacker, float afCurrentHealth) {
    return false;
}

SettingT<INISettingCollection> bPlayerAlwaysStaggered("bPlayerAlwaysStaggered:Combat", true);

namespace {

void ReviveEssentialActor(Actor &arActor) {
    if (arActor.GetEssential(true) && !arActor.IsDead(false))
        arActor.RestoreFullHealthAndConditions();
}

}  // namespace

GetCurrentWeaponHealthPctFunctor::GetCurrentWeaponHealthPctFunctor(const BGSEquipSlot *apEquipSlot) : pCurrentObject(0),
                                                                   pEquipSlot(apEquipSlot), fHealth(0.0f), eResult(BSContainer::Continue) {}

float GetCurrentWeaponHealthPctFunctor::QHealthPct() const {
    return fHealth;
}

namespace {

hknpBSIgnorePoseBoundForActorsInFurnitureCollector::~hknpBSIgnorePoseBoundForActorsInFurnitureCollector() {}

}  // namespace
