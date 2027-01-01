#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatstate.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/objects/tesobjectweap.h"

SettingT<INISettingCollection> bDebugCombatArea("bDebugCombatArea:Combat", false);
SettingT<INISettingCollection> bDebugCombatUnreachableLocations("bDebugCombatUnreachableLocations:Combat", false);
SettingT<INISettingCollection> bDebugCombatAimLocations("bDebugCombatAimLocations:Combat", false);
SettingT<INISettingCollection> bDebugCombatViewLocations("bDebugCombatViewLocations:Combat", false);
SettingT<INISettingCollection> bDebugCombatTargets("bDebugCombatTargets:Combat", false);
SettingT<INISettingCollection> bDebugCombatAttackRange("bDebugCombatAttackRange:Combat", false);

void CombatController::ReloadingWeapon(TESObjectWEAP *apWeapon, bool abForced) {
    pCombatState->ReloadingWeapon(apWeapon, abForced);
}

bool CombatController::GetAimLocation(NiPoint3 &arAimLocation) const {
    if (pActiveAimController) {
        arAimLocation = pActiveAimController->QAimLocation();
        return true;
    }
    return false;
}

void CombatController::UpdateCachedTarget(Actor *apTarget) {
    if (uiCacheCount != 0)
        spCachedTarget = apTarget;
}
