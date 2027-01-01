#include <math.h>
#include "bscore/bsscraparray.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/xinisetting.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathbuilder.local.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> bCombatPathSmoothing("bCombatPathSmoothing:Combat", true);

AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *CombatNavmeshSearch::GetOrAddNode(const CombatNavmeshSearchNode &arNode,
    const BSFastNavmeshEdgeHandle &arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *apParentNode, float afCostMult) {
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *pnode = AddNode(arNode, arLink, apParentNode, afCostMult);
    if (!pnode)
        return GetAStarNode(BSNavmesh::GetKey(arNode));
    return pnode;
}

namespace {

void CreatePreviousPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspOldPath,
                        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspNewPath,
                        unsigned int auiOldPathLocation) {}

void CreatePreviousPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspOldPath,
                        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspNewPath) {}

}  // namespace

CombatPathBuilder::~CombatPathBuilder() {
}

bool CombatPathBuilder::CheckValid() const {
    return spRequest && spSolution && !StartLocation.QUnused();
}

bool CombatPathBuilder::BuildPath() {
    if (spRequest.GetPtr() && spSolution.GetPtr() && !StartLocation.QUnused()) {
        if (eState == WAITING)
            eState = RESUMING;
        while (eState < WAITING) {
            BuildPathStep();
            if (!eState || eState == RESUMING) {
                ++uiStage;
                eState = NORMAL;
            } else if (eState == RETRYING)
                eState = NORMAL;
        }
        if (eState == SUCCESS)
            FinishPath();
        if (eState != WAITING)
            spRequest->FinishedBuilding(this);
    }
    return eState == SUCCESS;
}

bool CombatPathBuilder::CheckSearchFinished() const {
    if (!spSearch || spSearch->QSearchFinished())
        return true;
    return false;
}

void CombatPathBuilder::AdvanceStage() {
    CombatPathBuilder::STATE eValue = eState;
    if (static_cast<unsigned int>(eValue) > 1) {
        if (eValue == RETRYING) {
            eState = NORMAL;
            return;
        }
        return;
    }
    ++uiStage;
    eState = NORMAL;
}

bool CombatPathBuilder::FindCloseLocation(BSPathingLocation &arLocation, float afRadius, const NiPoint3 &arStartLocation,
    BSPathingLocation &arCloseLocation) const {
    bool bresult = false;
    BSScrapArray<BSNavmeshEdgeLocation> edgeArray;
    if (const_cast<CombatPathBuilder *>(this)->FindCloseEdges(arLocation, afRadius, edgeArray))
        bresult = const_cast<CombatPathBuilder *>(this)->FindCloseLocation(arLocation.GetLocation(), afRadius, arStartLocation,
            edgeArray, arCloseLocation);
    return bresult;
}

float CombatPathBuilder::GetTargetRadius() const {
    if (spSolution->QRequestGoalUnused())
        return 10.0f;
    return spRequest->GetTargetRadius();
}

float CombatPathBuilder::GetTargetHeight() const {
    if (spSolution->QRequestGoalUnused())
        return 10.0f;
    return spRequest->GetTargetHeight();
}

void CombatPathBuilderStandard::FinishPath() {
    CombatPathBuilder::FinishPath();
    if (spSolution->QRequestGoalUnused())
        return;
    if (!spSolution->GetNodeCount())
        return;
    float fheightOffset = CombatUtilities::CalculatePathingHeightOffset(spSolution->GetLastNode()->GetLocation().GetLocation(),
        spRequest->QGoal().QLocation().GetLocation(), spRequest->GetActorHeight(),
        spSolution->QRequestGoalUnused() ? 10.0f : spRequest->GetTargetHeight());
    if (fheightOffset <= 0.0f)
        return;
    float fGoalRadius = spRequest->GetTargetRadius();
    float fAdjustedGoalRadius = fheightOffset <= fGoalRadius ? BSSqrt(fGoalRadius * fGoalRadius - fheightOffset * fheightOffset) : 10.0f;
    if (fAdjustedGoalRadius <= 10.0f)
        fAdjustedGoalRadius = 10.0f;
    spSolution->SetGoalRadius(fAdjustedGoalRadius);
}

float CombatPathBuilderStandard::GetGoalRadius() const {
    float fValue = fGoalRadiusOverride;
    if (fValue > 0.0f)
        return fValue;
    if (spSolution->QRequestGoalUnused())
        return 10.0f;
    return spRequest->QGoal().QGoalRadius();
}

bool CombatPathBuilderStandard::CheckGoalRadius(const NiPoint3 &arLocation) const {
    float goalRadius = GetGoalRadius();
    float radius = spSolution->QRequestGoalUnused() ? 10.0f : spRequest->GetTargetHeight();
    float distSquared = CombatUtilities::CalculatePathingDistanceSquared(arLocation, GoalRadiusLocation,
        spRequest->QActorAttributes().QHeight(), radius);
    return distSquared < goalRadius * goalRadius;
}

CombatPathBuilderOpen::CombatPathBuilderOpen(const BSTSmartPointer<CombatPathingRequest> &arspRequest,
    const BSTSmartPointer<BSPathingSolution> &arspSolution) : CombatPathBuilder(arspRequest, arspSolution) {
    RayCastPath.SetRequest(spRequest);
    Destination = arspRequest->QGoal().QLocation().GetLocation();
}

void CombatPathBuilderOpen::BuildPathStep() {
    switch (uiStage) {
    case 0:
        ValidateStart();
        break;
    case 1:
        BuildDetailedPath();
        break;
    case 2:
        ConstructDetailedPath();
        break;
    }
}
