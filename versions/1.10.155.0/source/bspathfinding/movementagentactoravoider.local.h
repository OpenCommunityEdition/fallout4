#pragma once
#include "bspathfinding/movementavoidancepriority.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

struct AvoidActorInfo {
    AvoidActorInfo();
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    NiPoint3 CurrentLocation;  // 0x0
    NiPoint3 AvoidNodeLocation;  // 0xc
    NiPoint3 MovementDirection;  // 0x18
    MovementAvoidancePriority Priority;  // 0x24
    unsigned int iActorID;  // 0x2c
    float fActorRadius;  // 0x30
    float fTimeSinceLastCheck;  // 0x34
    float fMovementSpeed;  // 0x38
    bool bTriggerRepath;  // 0x3c
};
