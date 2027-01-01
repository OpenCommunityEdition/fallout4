#pragma once
#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
struct MovementData;
struct PlayerControlsMovementData;

struct PlayerControlsMovementData : public MovementData {
    PlayerControlsMovementData(const PlayerControlsMovementData & arData);
    PlayerControlsMovementData();
    const PlayerControlsMovementData & operator=(const PlayerControlsMovementData & arData);
    void Clear();
    NiPoint3A TargetAngle_WS;  // 0x30
};

struct IMovementPlayerControls : public IMovementInterface {
    virtual void GetControllerOutput(const unsigned int, PlayerControlsMovementData &) = 0;
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};

struct IMovementPlayerControlsFilter : public IMovementInterface {
    virtual void FilterControllerOutput(const MovementData &, MovementData &, float) const = 0;
    virtual bool ShouldPlayLargeDeltas() const = 0;
    virtual bool IsInCombatStance() const = 0;
    virtual bool DampenRotationInput() const = 0;
    virtual bool DampenInput(float &, float &) const = 0;
    virtual bool IsInThirdPerson() const = 0;
    virtual void FilterDampenedOutput(const MovementData &, MovementData &) const = 0;
    virtual bool ForceWalkBeforeRun() const = 0;
    virtual float GetNormalizedAngleAccelerationMultiplier() const = 0;
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};

struct IMovementSetPlayerControls : public IMovementInterface {
    enum PLAYER_CONTROLLED_INPUT {
        PLAYER_CONTROLLED_INPUT_ALL,
        PLAYER_CONTROLLED_INPUT_ROTATION_ONLY,
        PLAYER_CONTROLLED_INPUT_NONE,
    };
    virtual void SetDampenAccelerationMultiplier(float) = 0;
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
