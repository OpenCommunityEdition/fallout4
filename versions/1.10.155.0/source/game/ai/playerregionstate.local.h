#pragma once
#include "bscore/bscoretypes.h"

class TESRegion;
class TESRegionPoint;

namespace {

struct RegionSetIntersectTester {
private:
    RegionSetIntersectTester(const RegionSetIntersectTester &);
public:
    RegionSetIntersectTester(const TESRegionPoint &);
    BSContainer::ForEachResult operator()(const TESRegion *);
    bool QInsideRegion();
private:
    RegionSetIntersectTester & operator=(const RegionSetIntersectTester &);
    const TESRegionPoint & rTestPoint;  // 0x0
    bool bInsideARegion;  // 0x8
};

}  // namespace
