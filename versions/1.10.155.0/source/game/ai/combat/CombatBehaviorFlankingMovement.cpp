#include "bsmain/setting.h"
#include "game/ai/combat/combatbehaviorflankingmovement.h"
#include "game/ai/combat/combatbehaviorflankingmovement.local.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combattargetmap.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatFlankingLocationGridSize;

void CombatBehaviorContextFlankingMovement::SetTargetLocation(CombatTargetLocation *apTargetLocation) {
    spTargetLocation = apTargetLocation;
}

CombatFlankingSearchData::CombatFlankingSearchData() {}

const NiPoint3 &CombatFlankingSearchData::QGoalLocation() const {
    return GoalLocation;
}

const NiPoint3 &CombatFlankingSearchData::QStartDirection() const {
    return StartDirection;
}

float CombatFlankingSearchData::QStartAngle() const {
    return fStartAngle;
}

float CombatFlankingSearchData::QGoalAngle() const {
    return fGoalAngle;
}

float CombatFlankingSearchData::QFlankDistance() const {
    return fFlankDistance;
}

float CombatFlankingSearchData::QRange() const {
    return fRange;
}

unsigned int CombatFlankingSearchData::QDirection() const {
    return uiDirection;
}

void CombatFlankingSearchData::SetDirection(unsigned int auiDirection) {
    uiDirection = auiDirection;
}

float CombatFlankingSearchData::QCurrentAngle() const {
    return fCurrentAngle;
}

void CombatFlankingSearchData::SetCurrentAngle(float afValue) {
    fCurrentAngle = afValue;
}

void CombatFlankingSearchData::SetGoalAngle(float afValue) {
    fGoalAngle = afValue;
}

const NiPoint3 &CombatFlankingSearchData::QChosenLocation() const {
    return ChosenLocation;
}

void CombatFlankingSearchData::SetChosenLocation(const NiPoint3 &arLocation) {
    ChosenLocation = arLocation;
}

namespace {

unsigned int GetLocationKey(const NiPoint3 &arLocation, unsigned int auiDirection) {
    return (static_cast<int>(1.0f / fCombatFlankingLocationGridSize.Float() * arLocation.y) & 0x3FFF) << 4 | ((static_cast<int>(1.0f / fCombatFlankingLocationGridSize.Float() * arLocation.x) << 18) & ~0x3FFFF) | (auiDirection & 0xF);
}

}  // namespace

CombatPathingGoalPolicyFlankDistant::CombatPathingGoalPolicyFlankDistant(float afFlankDistance) {
    pSearch = 0;
    StartLocation = NiPoint3::ZERO;
    GoalLocation = NiPoint3::ZERO;
    fFlankDistance = afFlankDistance;
}

void CombatPathingGoalPolicyDistract::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spSearchData);
}
