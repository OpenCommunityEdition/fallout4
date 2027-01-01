#include <float.h>
#include "bscore/bsscraparray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshraycast.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathfind.local.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathsmootherraycast.h"
#include "bspathfinding/itrianglepathsplitter.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> fFindClosestEdgesRadius("fFindClosestEdgesRadius:BSPathing", 512.0f);
SettingT<INISettingCollection> fPseudoSweptSegmentMinObstacleWidth("fPseudoSweptSegmentMinObstacleWidth:BSPathing", 30.0f);

namespace {

SettingT<INISettingCollection> fStaticPathTangentSmoothingFactorC("fStaticPathTangentSmoothingFactor:Pathfinding", 0.5f);
SettingT<INISettingCollection> fLedgeJumpHeightBufferSC("fLedgeJumpHeightBuffer:Pathfinding", 16.0f);

}  // namespace

SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);

BSPathing::~BSPathing() {}

namespace {

FindClosestOpenEdgeFunctor::FindClosestOpenEdgeFunctor(const NiPoint3 &arCenter, float afRadius) : Center(arCenter), fRadius(afRadius),
                                                       fClosestEdgeDistSqr(FLT_MAX) {}

FindClosestOpenEdgeFunctor::~FindClosestOpenEdgeFunctor() {}

SortIntersectingEdgesFunctor::~SortIntersectingEdgesFunctor() {}

}  // namespace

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
    AutoMemContext memContext(MC_NM_SYSTEM, true, __FILE__, __LINE__);
    bool bCheckLineOfSight = CheckLineOfSight(aStartLocation, aGoalLocation.GetLocation(), apReturnIntersectionLocation, apFilter);
    return bCheckLineOfSight;
}

CrossedTriangle::CrossedTriangle() {}

CrossedTriangle::CrossedTriangle(unsigned int aiTriangleIndex, char acTriangleNeighborCount) : iTriangleIndex(aiTriangleIndex),
                                 iNeighborCount(acTriangleNeighborCount) {}

BSPathing::EdgeFoundVisitor::~EdgeFoundVisitor() {}

namespace {

CheckSphereVisitor::CheckSphereVisitor(const NiPoint3 &arCenter, float afRadius) : Center(arCenter), fRadius(afRadius), bSphereFits(true) {}

CheckSphereVisitor::~CheckSphereVisitor() {}

bool CheckSphereVisitor::QFit() const {
    return bSphereFits;
}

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

bool BSPathing::TryLockExpiredNavMeshesForWrite() {
    return ExpiredNavmeshLock.TryLockForWrite();
}

void BSPathing::UnlockExpiredNavMeshesForWrite() {
    ExpiredNavmeshLock.UnlockWrite();
}

void BSPathing::LockExpiredNavMeshesForRead() {
    ExpiredNavmeshLock.LockForRead();
}
