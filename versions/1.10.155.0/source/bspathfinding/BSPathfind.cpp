#include "bscore/bsscraparray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathfind.local.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"

SettingT<INISettingCollection> fFindClosestEdgesRadius("fFindClosestEdgesRadius:BSPathing", 512.0f);
SettingT<INISettingCollection> fPseudoSweptSegmentMinObstacleWidth("fPseudoSweptSegmentMinObstacleWidth:BSPathing", 30.0f);

namespace {

SettingT<INISettingCollection> fStaticPathTangentSmoothingFactorC("fStaticPathTangentSmoothingFactor:Pathfinding", 0.5f);
SettingT<INISettingCollection> fLedgeJumpHeightBufferSC("fLedgeJumpHeightBuffer:Pathfinding", 16.0f);

}  // namespace

SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);

bool BSPathing::UpdateSolutionNewGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer2, unsigned int auiValue) {
    return true;
}

void CreateNodeDebugGeometry(const BSScrapArray<BSFastNavmeshTriLocation> &arNodes, float afOffset, unsigned int aiColor) {}

void CreateLinkDebugGeometry(const BSFastNavmeshEdgeHandle &arLink, unsigned int aiNum, float afOffset, unsigned int aiColor) {}

namespace {

CheckLineOfSightFilterAdapter::CheckLineOfSightFilterAdapter(BSPathing::CheckLineOfSightFilter *apFilter) : pFilter(apFilter) {}

}  // namespace

CrossedTriangle::CrossedTriangle() {}

CrossedTriangle::CrossedTriangle(unsigned int aiTriangleIndex, char acTriangleNeighborCount) : iTriangleIndex(aiTriangleIndex), iNeighborCount(acTriangleNeighborCount) {}

namespace {

bool CheckSphereVisitor::QFit() const {
    return bSphereFits;
}

EdgeFilterFunctor_NoLedgesNoWater::EdgeFilterFunctor_NoLedgesNoWater(unsigned char ucTraversalFlags) : ucTraversalFlags(ucTraversalFlags) {}

}  // namespace
