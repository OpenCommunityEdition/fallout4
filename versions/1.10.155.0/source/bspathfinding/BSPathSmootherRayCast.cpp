#include "bscore/bsscraparray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathsmootherraycast.h"
#include "bspathfinding/bspathsmootherraycast.local.h"

namespace {

PathTriangleArePreferredFunctor::PathTriangleArePreferredFunctor(const BSTHashMap<const BSNavmeshTriangle *, unsigned int, BSTDefaultScatterTable> &arTriangleToPathTriIndexMap, const BSScrapArray<BSFastNavmeshTriLocation> &arPathTriangles) : rTriangleToPathTriIndexMap(arTriangleToPathTriIndexMap), rPathTriangles(arPathTriangles), uiLastTriIndex(0xFFFFFFFF) {}

}  // namespace

PathSmootherActorWidthCast::ArcCastFunctor::ArcCastFunctor(const PathSmootherActorWidthCast &arActorWidthCast) : rActorWidthCast(arActorWidthCast) {}
