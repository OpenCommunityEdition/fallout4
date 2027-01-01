#include "bscore/bscrc32.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/searches/pathingrequestcover.h"

PathingCoverLocation::PathingCoverLocation(const NiPoint3 &aLocation, const BSNavmeshInfo *apNavMeshInfo,
                                           unsigned short ausTriangleIndex) : BSPathingLocation(aLocation, apNavMeshInfo,
                                           ausTriangleIndex) {}

PathingRequestCover::PathingRequestCover() {
    ActorAttributes.SetBipedShape(24.0f, 128.0f);
    fActorCrouchHeight = 64.0f;
    fMaxCoverDistance = 1024.0f;
    fMaxHeightChange = 180.0f;
    iMaxResults = 50;
    bCanCrouch = true;
    bFindBothSides = false;
    bFindBehindTarget = false;
    bSortFarthestFirst = false;
    bSortDistanceFromTarget = false;
    bHideCover = false;
    DistanceProjectionVector = NiPoint3::ZERO;
    ActorLocation = NiPoint3::ZERO;
}

unsigned int PathingRequestCover::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestCover", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

void PathingRequestCover::CopyTo(BSPathingRequest *apDest) const {
    BSPathingRequest::CopyTo(apDest);
    static_cast<PathingRequestCover *>(apDest)->Threat = Threat;
    static_cast<PathingRequestCover *>(apDest)->SetCrouchHeight(fActorCrouchHeight);
    static_cast<PathingRequestCover *>(apDest)->SetMaxCoverDistance(fMaxCoverDistance);
    static_cast<PathingRequestCover *>(apDest)->SetMaxHeightChange(fMaxHeightChange);
    static_cast<PathingRequestCover *>(apDest)->SetMaxResults(iMaxResults);
    static_cast<PathingRequestCover *>(apDest)->SetFindBothSides(bFindBothSides);
    static_cast<PathingRequestCover *>(apDest)->SetFindBehindTarget(bFindBehindTarget);
    static_cast<PathingRequestCover *>(apDest)->SetSortFarthestFirst(bSortFarthestFirst);
    static_cast<PathingRequestCover *>(apDest)->SetSortDistanceFromTarget(bSortDistanceFromTarget);
    static_cast<PathingRequestCover *>(apDest)->SetHideCover(bHideCover);
    static_cast<PathingRequestCover *>(apDest)->DistanceProjectionVector = DistanceProjectionVector;
}

void PathingCoverLocation::SetCoverData(unsigned short aiCoverVal, unsigned short aiStandVal, unsigned short aiCrouchVal, bool abLeftOpen,
                                        bool abRightOpen, unsigned char acEdge) {
    cCoverHeight = static_cast<unsigned char>(aiCoverVal);
    cState = 0;
    bStandCover = aiCoverVal >= aiStandVal;
    bHigherThanCrouch = aiCoverVal > aiCrouchVal;
    bLeftEdgeOpen = abLeftOpen;
    bRightEdgeOpen = abRightOpen;
    cEdge = acEdge;
}

bool PathingCoverLocation::CheckDynamicCoverValid(unsigned int aiLastMovedTime) {
    BSTSmartPointer<BSNavmesh> spnavMesh;
    if (GetNavMesh(spnavMesh)) {
        NiPointer<BSNavmeshObstacleData> spObstacle;
        if (spnavMesh->GetObstacleForTriangle(GetTriangle(), spObstacle) && spObstacle->iLastUpdateTime == aiLastMovedTime)
            return true;
    }
    return false;
}

unsigned __int64 PathingCoverLocation::GetDynamicCoverObstacleTimeStamp() {
    BSTSmartPointer<BSNavmesh> spnavMesh;
    if (GetNavMesh(spnavMesh)) {
        NiPointer<BSNavmeshObstacleData> spObstacle;
        if (spnavMesh->GetObstacleForTriangle(GetTriangle(), spObstacle))
            return spObstacle->iLastUpdateTime;
    }
    return 0xffffffffffffffff;
}

bool PathingCoverLocation::IsLedgeCover() const {
    return cCoverHeight == BSNavmeshCoverEdgeBase::LEDGE_COVER_HEIGHT;
}
