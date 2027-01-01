#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingDoor;
class BSPathingLocation;
class BSPathingNode;
class NiPoint3;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

struct SkipJumpNode : public IMovementQueryPathFollowing::INodeVisitor {
private:
    SkipJumpNode(const `anonymous-namespace'::SkipJumpNode &);
public:
    SkipJumpNode(float, BSPathingLocation &, NiPoint3 &);
    virtual BSContainer::ForEachResult operator()(const BSPathingNode &, float, float);
private:
    const `anonymous-namespace'::SkipJumpNode & operator=(const `anonymous-namespace'::SkipJumpNode &);
    float fDesiredDistance;  // 0x8
    BSPathingLocation & rInOutLocation;  // 0x10
    NiPoint3 & rInOutTangent;  // 0x18
    bool bFoundJumpNode;  // 0x20
};

struct IsTeleportDoorOnPath : public IMovementQueryPathFollowing::INodeVisitor {
private:
    IsTeleportDoorOnPath(const `anonymous-namespace'::IsTeleportDoorOnPath &);
public:
    IsTeleportDoorOnPath(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &);
    virtual BSContainer::ForEachResult operator()(const BSPathingNode &, float, float);
    bool QDoorOnPath() const;
private:
    const `anonymous-namespace'::IsTeleportDoorOnPath & operator=(const `anonymous-namespace'::IsTeleportDoorOnPath &);
    const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & rspDoor;  // 0x8
    bool bIsDoorOnPath;  // 0x10
};

struct IsClosedDoorOnPath : public IMovementQueryPathFollowing::INodeVisitor {
private:
    IsClosedDoorOnPath(const `anonymous-namespace'::IsClosedDoorOnPath &);
public:
    IsClosedDoorOnPath(float, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &);
    virtual BSContainer::ForEachResult operator()(const BSPathingNode &, float, float);
    bool QDoorOnPath() const;
    static bool ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &, const NiPoint3A &, const NiPoint3A &);
private:
    `anonymous-namespace'::IsClosedDoorOnPath & operator=(const `anonymous-namespace'::IsClosedDoorOnPath &);
    float DesiredDistance;  // 0x8
    NiPoint3A PrevNodeLoc;  // 0x10
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & rspOutDoor;  // 0x20
    bool IsDoorOnPath;  // 0x28
};

}  // namespace `anonymous-namespace'
