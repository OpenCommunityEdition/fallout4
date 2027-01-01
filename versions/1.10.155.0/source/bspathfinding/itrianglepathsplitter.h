#pragma once
#include "bscore/bsscraparray.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingNode;
class MovementMessage;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct IPathingNodeGenerator;
struct ISmoothingRayValidator;
struct ITrianglePathSplitter;
struct TrianglePathSegment;
struct TrianglePathSplitData;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct TrianglePathSplitLocationAndAction {
    BSFastNavmeshTriLocation Location;  // 0x0
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spAction;  // 0x20
};

struct TrianglePathSplitData {
    TrianglePathSplitLocationAndAction Start;  // 0x0
    TrianglePathSplitLocationAndAction End;  // 0x28
};

struct TrianglePathSegment {
    TrianglePathSplitLocationAndAction StartLocAndAction;  // 0x0
    TrianglePathSplitLocationAndAction EndLocAndAction;  // 0x28
    BSScrapArray<BSFastNavmeshTriLocation> Nodes;  // 0x50
    BSScrapArray<BSFastNavmeshEdgeHandle> Links;  // 0x70
};

struct ITrianglePathSplitter {
    virtual ~ITrianglePathSplitter();
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation &, const BSFastNavmeshEdgeHandle &, const BSFastNavmeshTriLocation &, TrianglePathSplitData &) = 0;
    virtual bool GetRayValidatorAndNodeGeneratorForSegment(const TrianglePathSegment &, BSScrapArray<BSPathingNode> &, ISmoothingRayValidator *&, IPathingNodeGenerator *&) = 0;
private:
    ITrianglePathSplitter(const ITrianglePathSplitter &);
public:
    ITrianglePathSplitter() {}
private:
    const ITrianglePathSplitter & operator=(const ITrianglePathSplitter &);
};
