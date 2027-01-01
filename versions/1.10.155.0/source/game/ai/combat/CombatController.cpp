#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsworldlocation.h"

SettingT<INISettingCollection> bDebugCombatArea("bDebugCombatArea:Combat", false);
SettingT<INISettingCollection> bDebugCombatUnreachableLocations("bDebugCombatUnreachableLocations:Combat", false);
SettingT<INISettingCollection> bDebugCombatAimLocations("bDebugCombatAimLocations:Combat", false);
SettingT<INISettingCollection> bDebugCombatViewLocations("bDebugCombatViewLocations:Combat", false);
SettingT<INISettingCollection> bDebugCombatTargets("bDebugCombatTargets:Combat", false);
SettingT<INISettingCollection> bDebugCombatAttackRange("bDebugCombatAttackRange:Combat", false);

void CombatController::ReloadingWeapon(TESObjectWEAP *apWeapon, bool abForced) {
    pCombatState->ReloadingWeapon(apWeapon, abForced);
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

void CombatController::ProcessEvent(const CombatPathStartedEvent &arEvent) {
    pCombatState->SetPathStartedTimeStamp(AITimer::QTimer());
}

bool CombatController::GetAimLocation(NiPoint3 &arAimLocation) const {
    if (pActiveAimController) {
        arAimLocation = pActiveAimController->QAimLocation();
        return true;
    }
    return false;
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

void CombatController::UpdateCachedTarget(Actor *apTarget) {
    if (uiCacheCount != 0)
        spCachedTarget = apTarget;
}
