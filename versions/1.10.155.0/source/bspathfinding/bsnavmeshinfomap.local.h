#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/bsnavmeshinfomap.h"

class BSNavmeshInfo;
class BSPathingDoor;
class NiPoint3;
template <class T> class BSScrapArray;

namespace {

struct FindPreferredConnectedNavmeshInfosWithinRadiusVisitor : public BSNavmeshInfoMap::IRecursiveVisitor {
private:
    FindPreferredConnectedNavmeshInfosWithinRadiusVisitor(const FindPreferredConnectedNavmeshInfosWithinRadiusVisitor &);
public:
    FindPreferredConnectedNavmeshInfosWithinRadiusVisitor(BSScrapArray<const BSNavmeshInfo *> &, const NiPoint3 &, float);
    virtual BSContainer::ForEachResult TraversePortal(const BSNavmeshInfo &, const BSNavmeshInfo &, bool);
    virtual BSContainer::ForEachResult TraverseDoor(const BSNavmeshInfo &, const BSPathingDoor &, const BSPathingDoor &, const BSNavmeshInfo &);
private:
    const FindPreferredConnectedNavmeshInfosWithinRadiusVisitor & operator=(const FindPreferredConnectedNavmeshInfosWithinRadiusVisitor &);
    BSScrapArray<const BSNavmeshInfo *> & rReturnInfoArray;  // 0x8
    const NiPoint3 & rCenter;  // 0x10
    float fRadiusSqr;  // 0x18
};

}  // namespace
