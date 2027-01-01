#pragma once
#include "bscore/bscoretypes.h"

class TESRegion;
class TESRegionPoint;

namespace `anonymous-namespace' {

struct RegionSetIntersectTester {
private:
    RegionSetIntersectTester(const `anonymous-namespace'::RegionSetIntersectTester &);
public:
    RegionSetIntersectTester(const TESRegionPoint &);
    BSContainer::ForEachResult operator()(const TESRegion *);
    bool QInsideRegion();
private:
    `anonymous-namespace'::RegionSetIntersectTester & operator=(const `anonymous-namespace'::RegionSetIntersectTester &);
    const TESRegionPoint & rTestPoint;  // 0x0
    bool bInsideARegion;  // 0x8
};

}  // namespace `anonymous-namespace'
