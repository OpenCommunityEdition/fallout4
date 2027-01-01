#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combattargetmap.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatTargetLocationRadiusSizeMult;
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthSizeMult;
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthMax;
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthMin;

SettingT<INISettingCollection> bDebugCombatTargetLocations("bDebugCombatTargetLocations:Combat", false);

namespace {

AutoRegisterCombatObject<CombatTargetLocation> registerCombatTargetLocation;
AutoRegisterCombatObject<CombatTargetLocationSearch> registerCombatTargetLocationSearch;
AutoRegisterCombatObject<CombatTargetLocationSearchResult> registerCombatTargetLocationSearchResult;

}  // namespace

void CombatTargetLocationAngle::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&fAngle, sizeof(fAngle), 0);
    apSaveGameBuffer->SaveData(&fWidth, sizeof(fWidth), 0);
    apSaveGameBuffer->SaveData(&fStart, sizeof(fStart), 0);
    apSaveGameBuffer->SaveData(&fEnd, sizeof(fEnd), 0);
}

void CombatTargetLocationAngle::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(this), 4);
    apLoadGameBuffer->LoadData(&fWidth, 4);
    apLoadGameBuffer->LoadData(&fStart, 4);
    apLoadGameBuffer->LoadData(&fEnd, 4);
}

CombatTargetLocation::~CombatTargetLocation() {
    CombatTargetMap::QInstance().UnreserveTarget(this);
}

bool CombatTargetLocation::CheckPoint(const NiPoint3 &arTargetLocation, const NiPoint3 &arPoint, float afAngleMult) const {
    if ((arPoint - arTargetLocation).SqrLength() <= LocationOffset.SqrLength())
        return CheckAngle(arTargetLocation, arPoint, afAngleMult);
    return false;
}

void CombatTargetLocation::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveFormID(hOwner, 0);
    apSaveGameBuffer->SaveFormID(uiTargetID, 0);
    Angle.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&LocationOffset, sizeof(LocationOffset), 0);
}

void CombatTargetLocation::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hOwner);
    apLoadGameBuffer->LoadFormID(uiTargetID);
    Angle.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&LocationOffset, 12);
    CombatTargetMap::QInstance().ReserveTarget(this);
}

void CombatTargetLocationSearch::Clear() {
    GoalTriangleKeyArray.Clear();
    GoalLocationArray.Clear();
    eState = NONE;
}

void CombatTargetLocationSearch::ClearSearchResult() {
    BSAutoLock<BSSpinLock> lock(ResultLock);
    pTargetLocationSearchResult = 0;
}

void CombatTargetLocationSearch::GetGoalLocation(NiPoint3 &arLocation) const {
    arLocation = GoalLocationArray[uiGoalLocationIndex].Location;
}

float CombatTargetLocationSearch::CalculateActorSize(Actor *apActor) {
    float fwidthSize = fCombatTargetLocationRadiusSizeMult.Float();
    float fradiusSize = apActor->GetRadius() * 2.0f * fwidthSize;
    float secondScale = fCombatTargetLocationWidthSizeMult.Float();
    float second = apActor->GetWidth() * secondScale;
    return BSMAX(fradiusSize, second);
}

float CombatTargetLocationSearch::CalculateActorWidth(float afActorSize, float afDistance) {
    float fwidth = afActorSize / afDistance;
    float upper = DEG_1 * fCombatTargetLocationWidthMax.uValue.f;
    float lower = DEG_1 * fCombatTargetLocationWidthMin.uValue.f;
    if (fwidth > upper)
        return upper;
    if (fwidth < lower)
        return lower;
    return fwidth;
}

CombatTargetLocationSearchResult::~CombatTargetLocationSearchResult() {
    CombatTargetLocationSearch *owner = spTargetLocationSearch;
    BSAutoLock<BSSpinLock> lock(owner->QResultLock());
    owner->SetSearchResult(0);
}

bool CombatTargetLocationSearchResult::GetResult(NiPointer<CombatTargetLocation> &arspTargetLocation) {
    arspTargetLocation = 0;
    if (spTargetLocation) {
        BSAutoLock<BSSpinLock> lock(spTargetLocationSearch->QResultLock());
        arspTargetLocation = spTargetLocation;
        spTargetLocation = 0;
    }
    return true;
}

void CombatTargetLocationSearchResult::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    Save(apSaveGameBuffer, spTargetLocationSearch);
    Save(apSaveGameBuffer, spTargetLocation);
}

void CombatTargetLocationSearchResult::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearch);
    CombatObject::Load(apLoadGameBuffer, spTargetLocation);
}

CombatTargetReservation::CombatTargetReservation(unsigned int auiTargetID) : uiTargetID(auiTargetID) {
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationActor> autoRegisterCombatPathingRequestFindTargetLocation;

bool CombatPathingGoalPolicyFindTargetLocation::IsGoal(const CombatNavmeshSearchNode &arNode) {
    CombatTargetLocationSearch *pCombatTargetLocationSearch = spTargetLocationSearch;
    if (pCombatTargetLocationSearch)
        return pCombatTargetLocationSearch->FindGoal(arNode, pSearch);
    if (arNode.pNavMesh == Goal.pNavMesh) {
        if (arNode.usTriangle == Goal.usTriangle)
            return true;
    }
    return false;
}

void CombatPathingGoalPolicyFindTargetLocation::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spTargetLocationSearch);
}

void CombatPathingGoalPolicyFindTargetLocation::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearch);
}
