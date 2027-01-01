#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#endif

SettingT<INISettingCollection> bDebugCombatArea("bDebugCombatArea:Combat", false);
SettingT<INISettingCollection> bDebugCombatUnreachableLocations("bDebugCombatUnreachableLocations:Combat", false);
SettingT<INISettingCollection> bDebugCombatAimLocations("bDebugCombatAimLocations:Combat", false);
SettingT<INISettingCollection> bDebugCombatViewLocations("bDebugCombatViewLocations:Combat", false);
SettingT<INISettingCollection> bDebugCombatTargets("bDebugCombatTargets:Combat", false);
SettingT<INISettingCollection> bDebugCombatAttackRange("bDebugCombatAttackRange:Combat", false);
CombatBlackboardFlag CombatCanTunnelBlackboardFlag("Can Tunnel", 0);

void CombatController::Disarmed(Actor *apOpponent) {
    pCombatState->Disarmed();
}

void CombatController::ReloadingWeapon(TESObjectWEAP *apWeapon, bool abForced) {
    pCombatState->ReloadingWeapon(apWeapon, abForced);
}

void CombatController::DamagedByAttacker(Actor *apAttacker, float afDamage) {
    pCombatState->DamagedByAttacker(apAttacker, afDamage);
}

void CombatController::ActivatedReference(TESObjectREFR *apRef, TESBoundObject *apObject, int aiCount, bool abActivatedScriptOnly) {
    pCombatState->ActivatedReference(apRef, apObject, aiCount, abActivatedScriptOnly);
}

void CombatController::RemoveTarget(Actor *apActor) {
    if (pCombatGroup)
        pCombatGroup->RemoveTarget(apActor);
}

bool CombatController::IsActoraCombatTarget(Actor *apActor) const {
    if (pCombatGroup)
        return pCombatGroup->IsTarget(apActor);
    return false;
}

#ifdef BETAVERSION
void CombatController::DisplayBehaviorDebugText(CombatDebugText &arDebugText) {
    if (pBehaviorController)
        pBehaviorController->DisplayDebugText(arDebugText);
}
#endif

int SortTargetSelectors(const CombatTargetSelector *apSelector1, const CombatTargetSelector *apSelector2) {
    if (static_cast<unsigned int>(apSelector1->QPriority()) < apSelector2->QPriority())
        return 1;
    return static_cast<unsigned int>(apSelector1->QPriority()) > apSelector2->QPriority() ? -1 : 0;
}

void CombatController::SetDefaultTargetSelector(CombatTargetSelector *apTargetSelector) {
    spDefaultTargetSelector = apTargetSelector;
}

bool CombatController::ChangeStance(COMBAT_STANCE aeStance) {
    eDesiredStance = aeStance;
    return UpdateStance();
}

void CombatController::ForceStance(COMBAT_STANCE aeStance) {
    eDesiredStance = aeStance;
    eCurrentStance = aeStance;
}

void CombatController::ClearStance() {
    eDesiredStance = COMBAT_STANCE_NONE;
}

void CombatController::ProcessEvent(const CombatPathStateChangeEvent &arEvent) {
    if (arEvent.QNewState() == 2 && arEvent.QOldState() != 4) {
        CombatPathUtilities::StartFollowingPath(arEvent.QAttacker(), arEvent.QPath());
        UpdateStance();
    }
}

void CombatController::ProcessEvent(const CombatPathStartedEvent &arEvent) {
    pCombatState->SetPathStartedTimeStamp(AITimer::QTimer());
}

bool CombatController::IsSearching() const {
    CombatGroup *counter = pCombatGroup;
    bool bResult = false;
    if (counter)
        bResult = counter->IsSearching();
    return bResult;
}

bool CombatController::GetAimLocation(NiPoint3 &arAimLocation) const {
    if (pActiveAimController) {
        arAimLocation = pActiveAimController->QAimLocation();
        return true;
    }
    return false;
}

void CombatController::UpdateCombatArea() {
    for (unsigned int i = 0; i < CombatAreaArray.QSize(); ++i) {
        CombatArea *area = CombatAreaArray[i];
        if (area->CheckShouldUpdate())
            area->Update();
    }
    UpdateActiveCombatArea();
}

void CombatController::RemoveDebugCombatArea() {
    RemoveCombatArea(Find(CombatAreaArray, 0, 0, [](const NiPointer<CombatArea> &arspCombatArea, unsigned int) {
        return !arspCombatArea->QOwner() && arspCombatArea->QPriority() == 5;
    }));
}

bool CombatController::CheckMovement(const NiPoint3 &arLocation, float afRadius) const {
    return !pActiveCombatArea || pActiveCombatArea->CheckLocation(arLocation, afRadius);
}

bool CombatController::CheckMovement(const BGSWorldLocation &arLocation, float afRadius) const {
    return !pActiveCombatArea || pActiveCombatArea->CheckLocation(arLocation, afRadius);
}

bool CombatController::IsFighting() const {
    return !pCombatState->QFleeing() && !pCombatState->IsHiding();
}

bool CombatController::IsFleeing() const {
    return pCombatState->QFleeing();
}

void CombatController::SetInactive(bool abValue) {
    if (bInactive != abValue) {
        bInactive = abValue;
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker));
        spattacker.QObject()->CombatStateActiveChange(!bInactive);
    }
}

void CombatController::PauseCombat() {
    bPaused = true;
    pBehaviorController->Abort();
    UpdateStance();
}

void CombatController::UnPauseCombat() {
    bPaused = false;
    StartBehaviorController();
}

void CombatController::ShutdownCombat() {
    pBehaviorController->Abort();
    StartBehaviorController();
}

void CombatController::CacheActorHandles() {
    if (!uiCacheCount) {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hAttacker, spCachedAttacker);
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, spCachedTarget);
    }
    ++uiCacheCount;
}

void CombatController::UpdateCachedTarget(Actor *apTarget) {
    if (uiCacheCount != 0)
        spCachedTarget = apTarget;
}
