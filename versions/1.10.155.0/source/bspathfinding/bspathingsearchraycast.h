#pragma once
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathfindingenums.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingNode;
class BSPathingRequest;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiColorA;
class NiNode;
class bhkPickData;
class bhkWorld;
struct BSFastNavmeshEdgeLocation;
struct BSNavmeshEdgeLocation;
struct BSRayCastPath;
struct BSRayCastPathRequest;
template <class T, class U> class BSTArray;
template <class T, int U> class BSTSmallArray;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct BSRayCastPathRequest {
    RAYCAST_REQUEST_TYPE eType;  // 0x0
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spInitialPathRequest;  // 0x8
    BSPathingLocation StartLocation;  // 0x10
    BSPathingLocation GoalLocation;  // 0x40
    BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator> Edges;  // 0x70
};

struct BSRayCastPath {
    RAYCAST_REQUEST_TYPE eType;  // 0x0
    RAYCASTPATH_RESULT eResult;  // 0x4
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;  // 0x8
};

class BSPathingSearchRayCast {
public:
    virtual ~BSPathingSearchRayCast();
    BSPathingSearchRayCast(float afUpdateTime);
    RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest & aRequest, BSRayCastPath & aRetPath);
    bool InitRayCasts();
    void CleanUpRayCasts();
    bool RayCastRecurse(const BSPathingLocation & arStart, const NiPoint3 & arGoal, BSTSmallArray<BSPathingNode, 8> & arPathNodeArray);
    bool RayCast(const NiPoint3 & aStart, const NiPoint3 & aGoal, NiPoint3 & aRetLoc, float afStepHeight);
    bool UnderWaterRayCast(const NiPoint3 & aStart, const NiPoint3 & aGoal);
    void ComputeBounds(const BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator> & aEdges);
    void CreateDebugGeometry();
    void RemoveDebugGeometry();
    void CreateDebugGeometryRoot();
    void UpdateAndAttachDebugGeometry();
    void AttachChild(NiPointer<NiNode> & spParent, NiPointer<NiAVObject> & spChild);
    void DetachChild(NiPointer<NiAVObject> & spChild);
    void DrawLine(const NiPoint3 & aStart, const NiPoint3 & aGoal, const NiColorA & aColor);
    void DrawEdge(const BSFastNavmeshEdgeLocation & aEdge);
    bool CheckUpdateTime() const;
private:
    static NiPointer<NiNode> spRootDrawNode;
    BSPathingLocation StartLocation;  // 0x8
    BSPathingLocation GoalLocation;  // 0x38
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x68
    RAYCAST_REQUEST_TYPE eType;  // 0x70
    NiPoint3 BoundsMin;  // 0x74
    NiPoint3 BoundsMax;  // 0x80
    float fActorRadius;  // 0x8c
    int iStackSize;  // 0x90
    bhkWorld * pHavokWorld;  // 0x98
    bhkPickData * pPickData;  // 0xa0
    BSPrecisionTimer UpdateTimer;  // 0xa8
    float fMaxDrop;  // 0xb8
    float fMaxStep;  // 0xbc
    float fMaxJump;  // 0xc0
};
