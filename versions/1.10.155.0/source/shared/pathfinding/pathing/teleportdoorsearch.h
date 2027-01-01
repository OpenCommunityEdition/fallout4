#pragma once
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "shared/pathfinding/pathing/teleportpath.h"

class BSPathingLockData;
class TeleportPath;
struct TeleportLink;
template <class T, class U> class AStarNode;
template <class T, int U> class BSTSmallArray;

class TeleportDoorSearch : public AStarSearch<ParentSpaceNode, TeleportLink, 1> {
public:
    TeleportDoorSearch();
    virtual ~TeleportDoorSearch();
    bool BuildNodePath(const BSPathingLocation & arStartLocation, const BSPathingLocation & arGoalLocation, TeleportPath * apRetPath, BSPathing::TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist, BSPathingLockData * apLockData, BSPathing::DOOR_LOCK_DISPOSITION aDisposition);
    virtual bool GetNodeConnections(const AStarNode<ParentSpaceNode, TeleportLink> * apNode, BSTSmallArray<AStarNode<ParentSpaceNode, TeleportLink> *, 1> & aRetNodes);
    virtual bool IsGoalNode(const AStarNode<ParentSpaceNode, TeleportLink> * apNode);
private:
    ParentSpaceNode StartNode;  // 0x158
    BSPathingLocation StartLocation;  // 0x170
    ParentSpaceNode GoalNode;  // 0x1a0
    BSPathing::TELEPORT_DOOR_PATH_RESTRICTION Restrictions;  // 0x1b8
    float fMaxDist;  // 0x1bc
    BSPathingLockData * pLockData;  // 0x1c0
    BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;  // 0x1c8
};
