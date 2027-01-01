#include "bscore/bsscraparray.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfomap.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::FindPreferredConnectedNavmeshInfosWithinRadiusVisitor(BSScrapArray<const BSNavmeshInfo *> &arReturnInfoArray, const NiPoint3 &arCenter, float afRadius) : rReturnInfoArray(arReturnInfoArray), rCenter(arCenter), fRadiusSqr(afRadius *afRadius) {}

}  // namespace
