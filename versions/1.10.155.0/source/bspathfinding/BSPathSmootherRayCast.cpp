#include "bscore/bsscraparray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathsmootherraycast.h"
#include "bspathfinding/bspathsmootherraycast.local.h"
#include "bspathfinding/ipathsmootherraycast.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace BSPathSmootherRayCast { bool SimpleStraightLineRayCast(const BSFastNavmeshEdgeLocation &arStartLocation, const NiPoint3 &arEndLocation, BSFastNavmeshEdgeLocation &arReturnLocation); }
namespace { template <class T> bool CheckArcAgainstNavMesh(bool (__cdecl &)(BSFastNavmeshEdgeLocation const &, NiPoint3 const &, BSFastNavmeshEdgeLocation &), const BSFastNavmeshEdgeLocation &, const Sphere &, const AngleSinCosArc &, BSFastNavmeshEdgeLocation &); }
extern const float DEG_1;
extern const float TWOPI;
extern const float fArccastAngleIncC;

IPathSmootherRayCast::~IPathSmootherRayCast() {}

namespace {

const float fArccastAngleIncC = DEG_1 * 15.0f;
const unsigned int uiArccastAngleCountC = static_cast<unsigned int>(static_cast<__int64>(TWOPI / fArccastAngleIncC));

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

namespace BSPathSmootherRayCast {

bool SimpleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation &arEntryLocation, const Sphere &arSphere, const AngleSinCosArc &arArc,
    BSFastNavmeshEdgeLocation &arReturnLocation) {
    return CheckArcAgainstNavMesh<bool __cdecl(BSFastNavmeshEdgeLocation const &, NiPoint3 const &,
        BSFastNavmeshEdgeLocation &)>(SimpleStraightLineRayCast, arEntryLocation, arSphere, arArc, arReturnLocation);
}

}  // namespace BSPathSmootherRayCast
