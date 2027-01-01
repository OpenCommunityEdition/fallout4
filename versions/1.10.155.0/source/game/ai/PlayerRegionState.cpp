#include "game/ai/playerregionstate.local.h"
#include "shared/regions/tesregionpoint.h"

namespace {

RegionSetIntersectTester::RegionSetIntersectTester(const TESRegionPoint &arTestPoint) : rTestPoint(arTestPoint), bInsideARegion(false) {}

bool RegionSetIntersectTester::QInsideRegion() {
    return bInsideARegion;
}

}  // namespace
