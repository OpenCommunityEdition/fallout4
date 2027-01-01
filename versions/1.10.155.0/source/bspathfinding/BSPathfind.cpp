#include "bscore/bsscraparray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathfind.local.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/itrianglepathsplitter.h"
#include "bssystem/bstsmartpointer.h"

extern MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> fFindClosestEdgesRadius("fFindClosestEdgesRadius:BSPathing", 512.0f);
SettingT<INISettingCollection> fPseudoSweptSegmentMinObstacleWidth("fPseudoSweptSegmentMinObstacleWidth:BSPathing", 30.0f);

namespace {

SettingT<INISettingCollection> fStaticPathTangentSmoothingFactorC("fStaticPathTangentSmoothingFactor:Pathfinding", 0.5f);
SettingT<INISettingCollection> fLedgeJumpHeightBufferSC("fLedgeJumpHeightBuffer:Pathfinding", 16.0f);

}  // namespace

SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);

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

bool CheckSphereVisitor::QFit() const {
    return bSphereFits;
}

bool TangentScalerEdgeTraversalFunctor(const BSFastNavmeshEdgeLocation &arFastNavmeshEdgeLocation,
                                       const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle,
                                       EDGE_EXTRA_INFO_TYPE aeEDGE_EXTRA_INFO_TYPE) {
    return static_cast<unsigned int>(aeEDGE_EXTRA_INFO_TYPE + 1) <= 1;
}

EdgeFilterFunctor_NoLedgesNoWater::EdgeFilterFunctor_NoLedgesNoWater(unsigned char ucTraversalFlags) : ucTraversalFlags(ucTraversalFlags) {}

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
