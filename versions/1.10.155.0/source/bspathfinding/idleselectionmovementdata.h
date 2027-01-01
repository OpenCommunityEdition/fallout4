#pragma once
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

struct CurrentMovementData {
    CurrentMovementData();
    NiPoint3A MovementSpeed;  // 0x0
    NiPoint3A RotationSpeed;  // 0x10
};

struct DesiredMovementData {
    DesiredMovementData();
    NiPoint3A Position;  // 0x0
    NiPoint3A Orientation;  // 0x10
    NiPoint3A MovementSpeed;  // 0x20
    NiPoint3A RotationSpeed;  // 0x30
};

struct IdleSelectionMovementData {
    IdleSelectionMovementData();
    IMovementSelectIdle::MOVEMENT_IDLE_TYPE eType;  // 0x0
    CurrentMovementData CurrentMovement;  // 0x10
    DesiredMovementData DesiredMovement;  // 0x30
    Movement::MaxSpeeds Speeds;  // 0x70
    bool bRequestQuickTurn;  // 0xe0
};

struct IdleMovementData {
    IdleMovementData();
    NiPoint3A Translation;  // 0x0
    NiPoint3A Rotation;  // 0x10
    NiPoint3A StartVelocity;  // 0x20
    NiPoint3A EndVelocity;  // 0x30
    NiPoint3A StartRotSpeed;  // 0x40
    NiPoint3A EndRotSpeed;  // 0x50
    NiPoint3A AverageRotSpeed;  // 0x60
    NiPoint3A TranslationUntilAllowRotation;  // 0x70
    NiPoint3A VelocityAtAllowRotation;  // 0x80
    NiPoint3A RotSpeedAtAllowRotation;  // 0x90
    float fDuration;  // 0xa0
    float fTweenStart;  // 0xa4
    float fTweenEnd;  // 0xa8
    float fRotationTweenStart;  // 0xac
    float fRotationTweenEnd;  // 0xb0
    float SyncAnimTimes[4];  // 0xb4
    bool bUsesAllowRotation;  // 0xc4
};

struct IdleResultMovementData {
    IdleResultMovementData();
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    IdleMovementData MovementData;  // 0x0
    BSFixedString DynamicAnimationFilename;  // 0xd0
    unsigned int IdleFormID;  // 0xd8
};
