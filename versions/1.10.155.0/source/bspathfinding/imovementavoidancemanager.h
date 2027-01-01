#pragma once
#include "bscore/bstsingleton.h"
#include "bspathfinding/movementavoidancepriority.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class IMovementAvoidanceManager;

class IMovementAvoidanceManager : public BSTSingletonExplicit<IMovementAvoidanceManager> {
public:
    struct AvoidanceData {
        NiPoint3 Location;  // 0x0
        NiPoint3 MovementDirection;  // 0xc
        MovementAvoidancePriority Priority;  // 0x18
        unsigned int ActorID;  // 0x20
        float ActorRadius;  // 0x24
        float MovementSpeed;  // 0x28
    };
    virtual ~IMovementAvoidanceManager() {}
    virtual unsigned int GetNClosestActorsWithinRangeOfPoint(const NiPoint3 &, float, IMovementAvoidanceManager::AvoidanceData *, unsigned int) const = 0;
    virtual void GetAvoidancePriority(const unsigned int, MovementAvoidancePriority &) const = 0;
    virtual void GetAvoidancePriority(const unsigned int, const float, const float, MovementAvoidancePriority &) const = 0;
    virtual bool CanActorDetectActorForAvoidance(unsigned int, unsigned int) const = 0;
    IMovementAvoidanceManager();
};
