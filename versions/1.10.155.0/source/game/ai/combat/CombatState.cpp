#include <float.h>
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesaiform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern CombatBlackboardFlag HidingBlackboardFlag;
extern SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime;

CombatBlackboardKey<AITimeStamp> CombatDisarmedTimeStampKey("CombatDisarmedTimeStamp");

void CombatState::UpdateLow() {
    if (ThreatRatioUpdateTimer.Check()) {
        UpdateThreatRatio();
        ThreatRatioUpdateTimer.Reset(fCombatThreatRatioUpdateTime.uValue.f);
    }
}

void CombatState::ReloadingWeapon(TESObjectWEAP *, bool) {
}

float CombatState::GetContinuousDamageTaken() const {
    if (fLastAttackedTimeStamp.CheckTimeElapsed(1.0f))
        return 0.0f;
    return fContinuousDamageTaken;
}

void CombatState::PreActivateReference(TESObjectREFR *apRef) {
}

bool CombatState::CheckMovement(const BGSWorldLocation &arWorldLocation) {
    return !IsLocationUnreachable(arWorldLocation, -1.0f);
}

bool CombatState::BoostConfidence() {
    unsigned char uiValue = cCurrentConfidence;
    if (uiValue < 4) {
        float fValue = TESAIForm::GetConfidenceLevel(uiValue);
        float fOtherValue = 100.0f;
        if (fValue < fOtherValue) {
            ++cCurrentConfidence;
            return true;
        }
        return false;
    }
    return false;
}

bool CombatState::IsHiding() const {
    return (HidingBlackboardFlag.QFlag() & pCombatController->QCombatBlackboard()->QFlags()) > 0;
}

float CombatState::GetUnreachableTargetDistance(Actor *apTarget) const {
    const CombatUnreachableTarget *punreachableTarget = const_cast<CombatState *>(this)->GetUnreachableTarget(apTarget);
    return punreachableTarget ? punreachableTarget->QDistance() : 0.0f;
}

const BGSWorldLocation &CombatState::GetUnreachableTargetLocation(Actor *apTarget) const {
    const CombatUnreachableTarget *punreachableTarget = GetUnreachableTarget(apTarget);
    if (punreachableTarget)
        return punreachableTarget->QTargetLocation();
    return BGSWorldLocation::INVALID;
}

float CombatState::GetUnreachableTargetTime(Actor *apTarget) const {
    const CombatUnreachableTarget *punreachableTarget = GetUnreachableTarget(apTarget);
    if (punreachableTarget)
        return punreachableTarget->QTimeStamp().ElapsedTime();
    return -FLT_MAX;
}

void CombatUnreachableTarget::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    TargetLocation.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fDistance, sizeof(fDistance), 0);
    fTimeStamp.SaveGame(apSaveGameBuffer);
}

UnreachableLocation::UnreachableLocation() : Location(NiPoint3::ZERO, nullptr), fTimeStamp(0.0f) {}

UnreachableLocation::UnreachableLocation(const BGSWorldLocation &aLocation, float afTimeStamp) : Location(aLocation),
                                         fTimeStamp(afTimeStamp) {}

void UnreachableLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    Location.SaveGame(apSaveGameBuffer);
    fTimeStamp.SaveGame(apSaveGameBuffer);
}

void UnreachableLocation::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Location.LoadGame(apLoadGameBuffer);
    fTimeStamp.LoadGame(apLoadGameBuffer);
}
