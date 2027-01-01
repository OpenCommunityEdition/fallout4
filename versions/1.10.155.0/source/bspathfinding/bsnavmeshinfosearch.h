#pragma once
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingdoor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bscore/bstarray.h"
struct BSNavmeshInfoSearchDebugData;
#endif

class BSNavmeshInfo;
class BSPathingLockData;
struct BSScrapNavmeshInfoPath;
template <class T, class U> class AStarNode;
template <class T, int U> class BSTSmallArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSNavmeshInfoSearch : public AStarSearch<const BSNavmeshInfo *, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, 22> {
public:
    BSNavmeshInfoSearch();
    virtual ~BSNavmeshInfoSearch();
    virtual bool GetNodeConnections(const AStarNode<const BSNavmeshInfo *, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > * apNode, BSTSmallArray<AStarNode<const BSNavmeshInfo *, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > *, 22> & aRetNodes);
    virtual bool IsGoalNode(const AStarNode<const BSNavmeshInfo *, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > * apNode);
    bool Pathfind(BSPathingLockData * apActorLockData, const NiPoint3 & aStartLocation, const BSNavmeshInfo * apStartMesh, const NiPoint3 & aGoalLocation, const BSNavmeshInfo * apGoalMesh, BSScrapNavmeshInfoPath & arReturnPath, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition, bool abReverseDoorLockCheck);
    void SetRestrictToLoadedArea(bool abRestrict) { bRestrictToLoadedArea = abRestrict; }
private:
    NiPoint3 StartLocation;  // 0x200
    const BSNavmeshInfo * pStartMesh;  // 0x210
    NiPoint3 GoalLocation;  // 0x218
    const BSNavmeshInfo * pGoalMesh;  // 0x228
    BSPathingLockData * pActorLockData;  // 0x230
    BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;  // 0x238
    bool bSameSpace;  // 0x23c
    bool bReverseDoorLockCheck;  // 0x23d
    bool bRestrictToLoadedArea;  // 0x23e
#ifdef BETAVERSION
public:
    void SetDebugData(BSTArray<BSNavmeshInfoSearchDebugData> &aRetDebugData);
#endif
};

class BSPrecomputedNavmeshInfoSearch : public BSNavmeshInfoSearch {
public:
    BSPrecomputedNavmeshInfoSearch();
    virtual ~BSPrecomputedNavmeshInfoSearch();
    virtual bool IsGoalNode(const AStarNode<const BSNavmeshInfo *, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > * apNode);
};
