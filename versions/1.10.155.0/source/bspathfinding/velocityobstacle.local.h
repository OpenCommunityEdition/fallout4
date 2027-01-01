#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/bspathfind.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmesh;
struct BSFastNavmeshVertHandle;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace VelocityObstacle { namespace Utilities { struct BuildOpenEdgeListsVisitor; }}

namespace VelocityObstacle {

namespace Utilities {

struct BuildOpenEdgeListsVisitor : public BSPathing::EdgeFoundVisitor {
private:
    BuildOpenEdgeListsVisitor(const VelocityObstacle::Utilities::BuildOpenEdgeListsVisitor &);
public:
    BuildOpenEdgeListsVisitor(const NiPoint3 & arCenter, float afRadius, bool abFacingOnly, BSScrapArray<BSScrapArray<BSFastNavmeshVertHandle> *> & arEdgeList, BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & arKeepMeshesAround);
    virtual BSContainer::ForEachResult operator()(BSNavmesh * apMesh, unsigned short ausTriangle, int aiEdge);
private:
    const VelocityObstacle::Utilities::BuildOpenEdgeListsVisitor & operator=(const VelocityObstacle::Utilities::BuildOpenEdgeListsVisitor &);
    BSScrapArray<BSScrapArray<BSFastNavmeshVertHandle> *> & rEdgeLists;  // 0x8
    BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & rKeepMeshesAround;  // 0x10
    NiPoint3 Center;  // 0x18
    float fRadius;  // 0x24
    bool bFacingOnly;  // 0x28
};

struct EdgeData {
    NiPoint3 Edge;  // 0x0
    float fLength;  // 0xc
    float finvLength;  // 0x10
    bool bZeroLength;  // 0x14
};

}  // namespace Utilities

}  // namespace VelocityObstacle
