#include <intrin.h>
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/imovementparameters.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcoveredpath.local.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"

#undef BS_FILE
#define BS_FILE "AI\\Combat\\CombatCoveredPath.cpp"
#endif

namespace {

AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestCovered, BSPathingRequest, 64> autoRegisterCombatPathingRequestCovered(CombatPathingRequestCovered::GetClassType());
AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder> autoRegisterCombatPathingRequestCoveredBuilder(CombatPathingRequestCovered::GetClassType());
AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone> > registerCombatPath_Covered_None;
AutoRegisterCombatObject<CombatCoveredPathDebugData> registerCombatCoveredPathDebugData;
const unsigned short usCoveredPathShapeIDConst = static_cast<unsigned short>(CombatObjectBase::GenerateClassType("Covered Path Shape"));

}  // namespace

CombatCoveredPath::CombatCoveredPath() {
}

CombatCoveredPath::CombatCoveredPath(Actor *apActor, CombatFlagsT<__int64> aParameters) : CombatPath(apActor, aParameters),
    eInternalState(NONE) {
}

CombatCoveredPath::~CombatCoveredPath() {
    LeaveCoverLocation();
}

bool CombatCoveredPath::IsInCover() const {
    return spCoverLocation && QFlag(IN_COVER);
}

void CombatCoveredPath::RetryPath() {
    if (eInternalState != REQUEUING) {
        if (!CanRetryPath()) {
            SetState(FAILED);
            eInternalState = FAILED;
            return;
        }
    }
    if (eInternalState == QUEUED) {
        int iValue = StartRetryWaitTimer() ? 9 : 6;
        CombatPath::STATE estate = FAILED;
        if (iValue != 6)
            estate = QState();
        SetState(estate);
        eInternalState = static_cast<CombatPath::STATE>(iValue);
        return;
    }
    if (WaitTimer.Check())
        Repath();
}

void CombatCoveredPath::SetStates(CombatPath::STATE aeState, CombatPath::STATE aeInternalState) {
    SetState(aeState);
    eInternalState = aeInternalState;
}

void CombatCoveredPath::SetSpeed(CombatPath::SPEED aeSpeed) {
    CombatPath::SetSpeed(aeSpeed);
    if (spCoveredPath)
        spCoveredPath->SetSpeed(aeSpeed);
}

void CombatCoveredPath::SetSpeed(float afSpeed) {
    CombatPath::SetSpeed(afSpeed);
    if (spCoveredPath)
        spCoveredPath->SetSpeed(afSpeed);
}

void CombatCoveredPath::SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult) {
    CombatPath::SetAccelerationDecelerationMult(afAccelerationMult, afDecelerationMult);
    CombatPath *follower = spCoveredPath;
    if (follower)
        follower->SetAccelerationDecelerationMult(afAccelerationMult, afDecelerationMult);
}

void CombatCoveredPathParameters::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&fAdvanceDistance, sizeof(fAdvanceDistance), 0);
    apSaveGameBuffer->SaveData(&fStopDistance, sizeof(fStopDistance), 0);
    apSaveGameBuffer->SaveData(&fActorHeading, sizeof(fActorHeading), 0);
    apSaveGameBuffer->SaveData(&uiCoverKey, sizeof(uiCoverKey), 0);
}

void CombatCoveredPathParameters::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&fAdvanceDistance, sizeof(fAdvanceDistance));
    apLoadGameBuffer->LoadData(&fStopDistance, sizeof(fStopDistance));
    apLoadGameBuffer->LoadData(&fActorHeading, sizeof(fActorHeading));
    apLoadGameBuffer->LoadData(&uiCoverKey, sizeof(uiCoverKey));
}

CombatPathRequestCovered::CombatPathRequestCovered() {}

CombatPathRequestCovered::CombatPathRequestCovered(CombatCoverSearch *apCoverSearch, const BSTSmartPointer<BSPathingSolution> &arspPath, const CombatCoveredPathParameters &arParameters) :
    spCoverSearch(apCoverSearch),
    spPath(arspPath),
    Parameters(arParameters) {
}

void CombatPathRequestCovered::SetupRequest(CombatPath *) {
    GetRequest()->SetData(spCoverSearch, spPath, Parameters);
}

void CombatPathingGoalPolicyCovered::FinishSearch(CombatNavmeshSearch *apCombatNavmeshSearch) {}

CombatPathingSearchPolicyCovered::CombatPathingSearchPolicyCovered() {
    pSearch = 0;
    pRequest = 0;
    bCanFloat = false;
    Start = NiPoint3::ZERO;
    fDirection = 0.0f;
}

void CombatPathingSearchPolicyCovered::SetData(const NiPoint3 &arStart, const NiPoint3 &arDirection) {
    Start = arStart;
    fDirection = arDirection.GetZAngleFromVector();
}

CombatPathingRequestCovered::CombatPathingRequestCovered() : Parameters(0.0f, 0.0f, 0.0f, 0), uiPathNode(0xFFFFFFFF) {
}

void CombatPathingRequestCovered::FinishedSearch(CombatNavmeshSearch *apSearch) {
    CombatPathingRequest::FinishedSearch(apSearch);
}

void CombatPathingRequestCovered::FinishedBuilding(CombatPathBuilder *apPathBuilder) {
    CombatPathingRequest::FinishedBuilding(apPathBuilder);
}

CombatPathBuilderCovered::CombatPathBuilderCovered(const BSTSmartPointer<CombatPathingRequest> &arspRequest,
    const BSTSmartPointer<BSPathingSolution> &arspSolution) : CombatPathBuilder(arspRequest, arspSolution) {
}

CombatNavmeshSearch *CombatPathBuilderCovered::CreateNavmeshSearch() {
    return 0;
}

#ifdef BETAVERSION
void CombatCoveredPathDebugData::AddCoverSearchData(unsigned int auiPathIndex, CombatCoverSearchDebugData *apCoverSearchDebugData) {
    AutoMemContext memContext(MC_DEBUG_DATA, true, BS_FILE, 1254);
    CoverSearchDataArray.Add(auiPathIndex, apCoverSearchDebugData);
}
#endif
