#include "bsmain/setting.h"
#include "game/ai/combat/combatbehaviorchargingmovement.h"
#include "game/ai/combat/combatbehaviorchargingmovement.local.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combattargetmap.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> uiCombatChargingRepathThresholdGoDirect;
extern SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMaxTime;
extern SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMinTime;
namespace BSRandom { float Float(float, float); }
extern SettingT<GameSettingCollection> fCombatChargingLocationGridSize;

namespace {

float RandomFlipThrowRechargeTime() {
    return BSRandom::Float(fCombatChargingFlipThrowRechargeMinTime.Float(), fCombatChargingFlipThrowRechargeMaxTime.Float());
}

}  // namespace

void CombatBehaviorContextChargingMovement::SetChargeTargetLocation(CombatTargetLocation *apChargeTargetLocation) {
    spChargeTargetLocation = apChargeTargetLocation;
}

CombatChargingSearchData::CombatChargingSearchData() {}

const NiPoint3 &CombatChargingSearchData::QGoalLocation() const {
    return GoalLocation;
}

const NiPoint3 &CombatChargingSearchData::QStartDirection() const {
    return StartDirection;
}

float CombatChargingSearchData::QStartAngle() const {
    return fStartAngle;
}

float CombatChargingSearchData::QGoalAngle() const {
    return fGoalAngle;
}

float CombatChargingSearchData::QRange() const {
    return fRange;
}

unsigned int CombatChargingSearchData::QDirection() const {
    return uiDirection;
}

void CombatChargingSearchData::SetDirection(unsigned int auiDirection) {
    uiDirection = auiDirection;
}

float CombatChargingSearchData::QCurrentAngle() const {
    return fCurrentAngle;
}

void CombatChargingSearchData::SetCurrentAngle(float afValue) {
    fCurrentAngle = afValue;
}

void CombatChargingSearchData::SetChosenLocation(const NiPoint3 &arLocation) {
    ChosenLocation = arLocation;
}

bool CombatChargingSearchData::QIsSideChosen() const {
    return bIsSideChosen;
}

bool CombatChargingSearchData::QSidePreference() const {
    return bSidePreference;
}

void CombatChargingSearchData::SetSidePreference(bool abSide) {
    bIsSideChosen = true;
    bSidePreference = abSide;
}

namespace {

unsigned int GetLocationKey(const NiPoint3 &arLocation, unsigned int auiDirection) {
    return (static_cast<int>(1.0f / fCombatChargingLocationGridSize.Float() * arLocation.y) & 0x3FFF) << 4 | ((static_cast<int>(1.0f / fCombatChargingLocationGridSize.Float() * arLocation.x) << 18) & ~0x3FFFF) | (auiDirection & 0xF);
}

}  // namespace

bool CombatBehaviorSideswipe::QConsiderDirectPath() const {
    return uiConsecutiveSideswipePathFailures > uiCombatChargingRepathThresholdGoDirect.UInt();
}

CombatPathingSearchPolicyWithdraw::CombatPathingSearchPolicyWithdraw(float afDirection) : fGoalDirection(afDirection) {
    pSearch = 0;
    pRequest = 0;
    bCanFloat = false;
}

CombatPathingGoalPolicyWithdraw::CombatPathingGoalPolicyWithdraw(float afChargeDistance) {
    pSearch = 0;
    StartLocation = NiPoint3::ZERO;
    fChargeDistance = afChargeDistance;
}
