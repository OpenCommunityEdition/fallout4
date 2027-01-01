#pragma once
#include "bscore/bstsmallarray.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementActorAvoidanceParameters;
class MovementAvoidancePriority;

class MovementActorAvoidanceParameters {
public:
    enum AVOIDANCE_TYPE {
        AVOID_ALL_ACTORS,
        AVOID_NO_ACTORS,
        AVOID_SELECTED,
        IGNORE_SELECTED,
        AVOIDANCE_TYPE_MASK = 3,
    };
private:
    MovementActorAvoidanceParameters(const MovementActorAvoidanceParameters &);
public:
    MovementActorAvoidanceParameters();
    ~MovementActorAvoidanceParameters();
    bool QAvoidAnyActors() const { return (uiFlags & 3) != 1; }
    bool ShouldAvoidActor(unsigned int aiThisActorID, const MovementAvoidancePriority & arThisActorPriority, unsigned int aiOtherActorID, const MovementAvoidancePriority & arOtherActorPriority) const;
    bool ShouldAvoidActor(unsigned int aiThisActorID, unsigned int aiOtherActorID) const;
    bool QSlowDownToAvoidActors() const;
    bool QTriggerMovementBlocked() const;
    void SetActorAvoidanceType(MovementActorAvoidanceParameters::AVOIDANCE_TYPE aeType);
    void AddActor(unsigned int aiActorID);
    void RemoveActor(unsigned int aiActorID);
    void SetSlowDownToAvoidActors(bool);
    void SetTriggerMovementBlocked(bool);
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    void CopyTo(MovementActorAvoidanceParameters & arOther) const;
private:
    const MovementActorAvoidanceParameters & operator=(const MovementActorAvoidanceParameters &);
    static const unsigned int SLOW_DOWN;
    static const unsigned int TRIGGER_MOVEMENT_BLOCKED;
    BSTSmallArray<unsigned int, 1> Actors;  // 0x0
    unsigned int uiFlags;  // 0x18
};
