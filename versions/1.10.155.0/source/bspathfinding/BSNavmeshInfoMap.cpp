#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "bspathfinding/bsnavmeshinfomap.local.h"
#include "bspathfinding/bspathingdoor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSNavmeshInfoMap::~BSNavmeshInfoMap() {}

namespace {

FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::FindPreferredConnectedNavmeshInfosWithinRadiusVisitor(BSScrapArray<const BSNavmeshInfo *> &arReturnInfoArray, const NiPoint3 &arCenter, float afRadius) : rReturnInfoArray(arReturnInfoArray), rCenter(arCenter), fRadiusSqr(afRadius *afRadius) {}

BSContainer::ForEachResult FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::TraverseDoor(const BSNavmeshInfo &arNavmeshInfo,
    const BSPathingDoor &arPathingDoor, const BSPathingDoor &arPathingDoor2, const BSNavmeshInfo &arNavmeshInfo2) {
    return BSContainer::Stop;
}

}  // namespace
