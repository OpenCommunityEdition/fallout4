#include "bscore/bsscraparray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathsmootherraycast.h"
#include "bspathfinding/bspathsmootherraycast.local.h"
#include "bspathfinding/ipathsmootherraycast.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

IPathSmootherRayCast::~IPathSmootherRayCast() {}

namespace {

bool FlaggedPreferredTrianglesArePreferredFunctor::IsPreferred(const BSFastNavmeshTriHandle &arFastNavmeshTriHandle,
                                                               const BSNavmeshTriangle &arNavmeshTriangle) const {
    return ((arNavmeshTriangle.GetTraversalFlags() >> 1) & 1) != 0;
}

PathTriangleArePreferredFunctor::PathTriangleArePreferredFunctor(const BSTHashMap<const BSNavmeshTriangle *, unsigned int,
                                                                 BSTDefaultScatterTable> &arTriangleToPathTriIndexMap,
                                                                 const BSScrapArray<BSFastNavmeshTriLocation> &arPathTriangles) :
                                                                 rTriangleToPathTriIndexMap(arTriangleToPathTriIndexMap),
                                                                 rPathTriangles(arPathTriangles), uiLastTriIndex(0xFFFFFFFF) {}

}  // namespace

PathSmootherActorWidthCast::ArcCastFunctor::ArcCastFunctor(const PathSmootherActorWidthCast &arActorWidthCast) :
                                                           rActorWidthCast(arActorWidthCast) {}

PathSmootherRayCastUsePreferredTris::~PathSmootherRayCastUsePreferredTris() {}

PathSmootherRayCastUseTrianglePath::~PathSmootherRayCastUseTrianglePath() {}

bool PathSmootherActorWidthCast::CheckSegmentAgainstNavMeshAndComputeCost(const BSFastNavmeshEdgeLocation &arStartLocation,
                                                                          const NiPoint3 &arEndLocation,
                                                                          BSFastNavmeshEdgeLocation &arReturnLocation,
                                                                          float &arfRetCost) const {
    return rCostComputingRaycast.CheckSegmentAgainstNavMesh(arStartLocation, arEndLocation, arReturnLocation, arfRetCost);
}
