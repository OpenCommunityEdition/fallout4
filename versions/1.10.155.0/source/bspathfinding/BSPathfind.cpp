#include <float.h>
#include <intrin.h>
#include <math.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshraycast.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathbuilder.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathfind.local.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingnodegenerator.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathsmootherraycast.h"
#include "bspathfinding/ipathsmootherraycast.h"
#include "bspathfinding/itrianglepathsplitter.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace { bool GatherOpenEdges(BSNavmesh *apNavmesh, unsigned short ausTri, int aiEdge, const BSNavmeshTriangle &arTriangle, unsigned char aucActorTraversalFlags); }
namespace { template <class T> void ForEachEdgeWithinRadius(bool (__cdecl &)(BSNavmesh *, unsigned short, int, BSNavmeshTriangle const &, unsigned char), BSPathingLocation &, float, unsigned char, BSPathing::EdgeFoundVisitor &); }
namespace { template <class T> bool ForEachEdgeWithinRadius(bool (__cdecl &)(BSNavmesh *, unsigned short, int, BSNavmeshTriangle const &, unsigned char), const BSTSmartPointer<BSNavmesh> &, const NiPoint3 &, float, unsigned char, BSPathing::EdgeFoundVisitor &); }
#undef BS_FILE
#define BS_FILE "BSPathfind.cpp"
template <class T> bool FindClosestEdgesInternal(BSPathingLocation &, unsigned char, unsigned int, const T &, float, BSScrapArray<BSNavmeshEdgeLocation> &);

SettingT<INISettingCollection> fFindClosestEdgesRadius("fFindClosestEdgesRadius:BSPathing", 512.0f);
SettingT<INISettingCollection> fPseudoSweptSegmentMinObstacleWidth("fPseudoSweptSegmentMinObstacleWidth:BSPathing", 30.0f);

namespace {

SettingT<INISettingCollection> fStaticPathTangentSmoothingFactorC("fStaticPathTangentSmoothingFactor:Pathfinding", 0.5f);
SettingT<INISettingCollection> fLedgeJumpHeightBufferSC("fLedgeJumpHeightBuffer:Pathfinding", 16.0f);

}  // namespace

SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);

BSPathing::~BSPathing() {}

bool BSPathing::FindClosestEdges(BSPathingLocation &aLocation, unsigned char aucActorTraversalFlags, unsigned int aiMaxCount,
    const BSScrapArray<BSTSmartPointer<BSNavmesh> > &arMeshesArray, float afDistance, BSScrapArray<BSNavmeshEdgeLocation> &aRetEdges) {
    return FindClosestEdgesInternal<BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>>(aLocation,
        aucActorTraversalFlags, aiMaxCount, arMeshesArray, afDistance, aRetEdges);
}

bool BSPathing::FindClosestEdges(BSPathingLocation &aLocation, unsigned char aucActorTraversalFlags, unsigned int aiMaxCount,
    const BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> &arMeshesArray, float afDistance,
    BSScrapArray<BSNavmeshEdgeLocation> &aRetEdges) {
    return FindClosestEdgesInternal(aLocation, aucActorTraversalFlags, aiMaxCount, arMeshesArray, afDistance, aRetEdges);
}

namespace {

FindClosestOpenEdgeFunctor::FindClosestOpenEdgeFunctor(const NiPoint3 &arCenter, float afRadius) : Center(arCenter), fRadius(afRadius),
                                                       fClosestEdgeDistSqr(FLT_MAX) {}

FindClosestOpenEdgeFunctor::~FindClosestOpenEdgeFunctor() {}

bool FindClosestOpenEdgeFunctor::GetClosestEdge(BSNavmeshEdgeLocation &arOutEdgeLocation) const {
    bool bret = fClosestEdgeDistSqr < fRadius * fRadius;
    if (bret)
        arOutEdgeLocation = ClosestEdgeLocation;
    return bret;
}

SortIntersectingEdgesFunctor::~SortIntersectingEdgesFunctor() {}

}  // namespace

BSPathing::UPDATE_DETAILED_PATH_RESULT BSPathing::UpdateSolution(const BSTSmartPointer<BSPathingRequest> &aspRequest,
    const BSTSmartPointer<BSPathingSolution> &aspSolution, unsigned int aiCurrentVirtualNodeIndex, const NiPoint3 &aCurrentActorLocation) {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 570);
    BSPathBuilder builder(aspRequest, aspSolution);
    UPDATE_DETAILED_PATH_RESULT UVar = builder.UpdateDetailedPath(aiCurrentVirtualNodeIndex, aCurrentActorLocation);
    return UVar;
}

bool BSPathing::UpdateSolutionNewGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer,
                                      const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer2,
                                      unsigned int auiValue) {
    return true;
}

void CreateNodeDebugGeometry(const BSScrapArray<BSFastNavmeshTriLocation> &arNodes, float afOffset, unsigned int aiColor) {}

void CreateLinkDebugGeometry(const BSFastNavmeshEdgeHandle &arLink, unsigned int aiNum, float afOffset, unsigned int aiColor) {}

bool BSPathing::CanCreatePath(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                              BSPathingAvoidNodeArray *apAvoidNodeArray) {
    return ComputeApproximatePathingDistance(aStartLocation, aGoalLocation, apAvoidNodeArray, 0, 0);
}

namespace {

CheckLineOfSightFilterAdapter::CheckLineOfSightFilterAdapter(BSPathing::CheckLineOfSightFilter *apFilter) : pFilter(apFilter) {}

}  // namespace

bool BSPathing::CheckLineOfSight(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                                 BSPathingLocation *apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter *apFilter) {
    AutoMemContext memContext(MC_NM_SYSTEM, true, BS_FILE, 957);
    return CheckLineOfSight(aStartLocation, aGoalLocation.GetLocation(), apReturnIntersectionLocation, apFilter);
}

bool BSPathing::CheckLineOfSight(BSPathingLocation &aStartLocation, const NiPoint3 &aGoalLocation, BSNavmesh *apGoalNavMesh,
    unsigned short ausGoalTriangle, BSPathingLocation *apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter *apFilter) {
    AutoMemContext tempMemContext(MC_NM_SYSTEM, false, __FILE__, __LINE__);
    BSPathingLocation retLoc;
    BSPathingLocation *pretLoc = apReturnIntersectionLocation ? apReturnIntersectionLocation : &retLoc;
    bool bres = CheckLineOfSight(aStartLocation, aGoalLocation, pretLoc, apFilter);
    if (bres) {
        BSTSmartPointer<BSNavmesh> spmesh;
        unsigned short ustri = 65535;
        bres = pretLoc->GetNavMeshAndTriangle(spmesh, ustri) && spmesh.GetPtr() == apGoalNavMesh && ustri == ausGoalTriangle;
    }
    return bres;
}

bool BSPathing::CheckLineOfSightRadius(BSPathingLocation &arStartLocation, BSPathingLocation &arGoalLocation, float afRadius,
    BSPathing::CheckLineOfSightFilter *apCenterFilter, BSPathing::CheckLineOfSightFilter *apSideFilter, bool abAllowExtraRaycasts) {
    BSPathingLocation ignore;
    return CheckLineOfSightRadius(arStartLocation, arGoalLocation, afRadius, ignore, apCenterFilter, apSideFilter, abAllowExtraRaycasts);
}

CrossedTriangle::CrossedTriangle() {}

CrossedTriangle::CrossedTriangle(unsigned int aiTriangleIndex, char acTriangleNeighborCount) : iTriangleIndex(aiTriangleIndex),
                                 iNeighborCount(acTriangleNeighborCount) {}

bool BSPathing::GetNavmeshNormalForLocation(BSPathingLocation &aLocation, NiPoint3 &aRetNormal) {
    bool bresult = false;
    if (aLocation.ResolveNavMeshInfo()) {
        BSTSmartPointer<BSNavmesh> spmesh;
        unsigned short itriangle = 0;
        if (aLocation.GetNavMeshAndTriangle(spmesh, itriangle)) {
            NiPoint3 *ret = &spmesh->GetNormal(itriangle);
            bresult = true;
            aRetNormal = *ret;
        }
    }
    return bresult;
}

bool BSPathing::GetNavMeshZForLocation(BSPathingLocation &arLocation, float &arfRetHeight) {
    AutoMemContext tempMemContext(MC_NM_SYSTEM, false, __FILE__, __LINE__);
    NiPoint3 location = arLocation.GetLocation();
    bool bret = false;
    if (arLocation.ResolveNavMeshInfo()) {
        BSTSmartPointer<BSNavmesh> spmesh;
        unsigned short ustriangle = 0;
        bool b = arLocation.GetNavMeshAndTriangle(spmesh, ustriangle) && spmesh->ComputeTriangleZForLocation(ustriangle, location,
            arfRetHeight);
        if (b)
            bret = fabsf(arfRetHeight - location.z) < 180.0f;
    }
    if (!bret)
        arfRetHeight = location.z;
    return bret;
}

bool FindTriangleForLocationFilterCheckDeltaZ::IsValidTri(const NiPoint3 &aLocation, const BSNavmesh &arNavMesh, unsigned short aiTri,
    const NiPoint3 &aPointOnTri) {
    float fzdiff = aLocation.z - aPointOnTri.z;
    float fmaxHeight = (&arNavMesh.GetTriangleArray().GetFirst())[aiTri].GetHeight();
    float limit = BSMAX(fMaxDistAbove, fmaxHeight);
    return (fzdiff >= 0.0f && fzdiff <= limit) || (fzdiff < 0.0f && -fzdiff <= fMaxDistBelow);
}

BSPathing::EdgeFoundVisitor::~EdgeFoundVisitor() {}

namespace {

bool GatherOpenOrWaterEdges(BSNavmesh *apNavmesh, unsigned short ausTri, int aiEdge, const BSNavmeshTriangle &arTriangle,
    unsigned char aucActorTraversalFlags) {
    bool bisOpenEdge = arTriangle.GetTriOrExtraInfo(aiEdge) == 65535;
    if (!bisOpenEdge) {
        bisOpenEdge = true;
        BSTSmartPointer<BSNavmesh> spotherMesh;
        unsigned short usotherTri;
        if (apNavmesh->GetMatchingTri(ausTri, aiEdge, spotherMesh, usotherTri)) {
            const BSNavmeshTriangle *padjTri = spotherMesh->GetTriangle(usotherTri);
            if (padjTri) {
                unsigned char ucOtherFlags = padjTri->GetTraversalFlags();
                bisOpenEdge = TraversalFlagsAreCompatible(aucActorTraversalFlags, ucOtherFlags)
                    && !((arTriangle.GetTraversalFlags() ^ ucOtherFlags) & 4) ? false : true;
            }
        }
    }
    return bisOpenEdge;
}

CheckSphereVisitor::CheckSphereVisitor(const NiPoint3 &arCenter, float afRadius) : Center(arCenter), fRadius(afRadius), bSphereFits(true) {}

CheckSphereVisitor::~CheckSphereVisitor() {}

bool CheckSphereVisitor::QFit() const {
    return bSphereFits;
}

}  // namespace

void BSPathing::ForEachOpenEdgeWithinRadius(BSPathingLocation &arLocation, float afRadius, unsigned char aucActorTraversalFlags,
    BSPathing::EdgeFoundVisitor &arVisitor) const {
    ForEachEdgeWithinRadius<bool __cdecl(BSNavmesh *, unsigned short, int, BSNavmeshTriangle const &, unsigned char)>(GatherOpenEdges,
        arLocation, afRadius, aucActorTraversalFlags, arVisitor);
}

void BSPathing::ForEachOpenEdgeWithinRadius(const BSTSmartPointer<BSNavmesh> &aspMesh, const NiPoint3 &arLocation, float afRadius,
    unsigned char aucActorTraversalFlags, BSPathing::EdgeFoundVisitor &arVisitor) const {
    ForEachEdgeWithinRadius<bool __cdecl(BSNavmesh *, unsigned short, int, BSNavmeshTriangle const &, unsigned char)>(GatherOpenEdges,
        aspMesh, arLocation, afRadius, aucActorTraversalFlags, arVisitor);
}

namespace {

bool TangentScalerEdgeTraversalFunctor(const BSFastNavmeshEdgeLocation &arFastNavmeshEdgeLocation,
                                       const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle,
                                       EDGE_EXTRA_INFO_TYPE aeEDGE_EXTRA_INFO_TYPE) {
    return static_cast<unsigned int>(aeEDGE_EXTRA_INFO_TYPE + 1) <= 1;
}

EdgeFilterFunctor_NoLedgesNoWater::EdgeFilterFunctor_NoLedgesNoWater(unsigned char ucTraversalFlags) : ucTraversalFlags(ucTraversalFlags) {}

PathSmootherRayCastBuildNodesForLargeZDelta::PathSmootherRayCastBuildNodesForLargeZDelta(const BSPathSmootherRayCastParams &arParams,
                                                                                         BSPathing::CheckLineOfSightFilter &arFilter,
                                                                                         BSScrapArray<BSPathingNode> &arOutNodes,
                                                                                         const BSFastNavmeshEdgeLocation &arStartEdge,
                                                                                         const BSFastNavmeshEdgeLocation &arEndEdge,
                                                                                         const NiPoint3 &arUnitDelta, float afRadius,
                                                                                         float afHeight, bool abCanFloat) :
                                                                                         EdgeFunctor(arParams.ucTraversalFlags),
                                                                                         ZChangeFunctor(arOutNodes, arStartEdge, arEndEdge,
                                                                                         arUnitDelta, afRadius, afHeight, abCanFloat),
                                                                                         FilterAdapter(&arFilter) {}

PathSmootherRayCastBuildNodesForLargeZDelta::~PathSmootherRayCastBuildNodesForLargeZDelta() {}

}  // namespace

ITrianglePathSplitter::~ITrianglePathSplitter() {}

TrianglePathWaterAndLedgeSplitter::TrianglePathWaterAndLedgeSplitter(const BSPathingRequest &arRequest) : rRequest(arRequest),
    fActorRadius(arRequest.GetActorRadius()) {
}

bool BSPathing::PiecewiseSmoothPath(BSPathingRequest &arRequest, BSPathingSolution &arSolution,
    IPathSmootherRayCast &arPreferredRayCast, const NiPoint3 &arStartLocation, const NiPoint3 &arGoalLocation,
    const BSScrapArray<BSFastNavmeshTriLocation> &arNodes, const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinks) const {
    BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
    return const_cast<BSPathing *>(this)->PiecewiseSmoothPath(arRequest, arSolution, arPreferredRayCast, arStartLocation,
        arGoalLocation, ignoreBadNodes, arNodes, arLinks);
}

bool BSPathing::TryLockExpiredNavMeshesForWrite() {
    return ExpiredNavmeshLock.TryLockForWrite();
}

void BSPathing::UnlockExpiredNavMeshesForWrite() {
    ExpiredNavmeshLock.UnlockWrite();
}

void BSPathing::LockExpiredNavMeshesForRead() {
    ExpiredNavmeshLock.LockForRead();
}

void ExpiredNavmeshesReadLock::Unlock() {
    bool bResult = bLocked;
    if (!bResult)
        return;
    BSPathing *pPathing = &BSPathing::QInstance();
    pPathing->UnlockExpiredNavMeshesForRead();
    bLocked = false;
}

namespace BSPathingLockDataUtils {

bool CanActorOpenClosedDoorsOnNavmeshTriangle(BSNavmesh &arNavmesh, unsigned short ausTriangle,
    const BSTSmartPointer<BSPathingLockData> &aspLockData, float &arfOutCost) {
    bool bresult = aspLockData.GetPtr() ? true : false;
    if (bresult) {
        BSScrapArray<BSTSmartPointer<BSPathingDoor> > closedDoorsA;
        if (arNavmesh.GetClosedDoorInfoForTriangle(ausTriangle, closedDoorsA)) {
            for (unsigned int i = 0; bresult && i < closedDoorsA.QSize(); ++i) {
                BSPathingLockData *actorLock = aspLockData.GetPtr();
                float fdoorCost = 0.0f;
                bresult = actorLock->CanTraverse((&closedDoorsA.GetFirst())[i], fdoorCost);
                arfOutCost += fdoorCost;
            }
        }
    }
    return bresult;
}

}  // namespace BSPathingLockDataUtils
