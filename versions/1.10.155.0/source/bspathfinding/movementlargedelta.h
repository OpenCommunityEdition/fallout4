#pragma once
#include "bscore/bscoretypes.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
namespace MovementLargeDelta { struct CurrentState; struct DesiredState; struct IdleSelectionData; }

namespace MovementLargeDelta {

enum SPEED {
    STANDING,
    WALKING,
    RUNNING,
    SPEED_COUNT,
};

enum FROM_DIRECTION {
    FROM_FACING_FORWARD,
    FROM_STRAFING_RIGHT,
    FROM_STRAFING_BACKWARD,
    FROM_STRAFING_LEFT,
    FROM_DIRECTION_COUNT,
};

enum TO_DIRECTION {
    TO_FACING_FORWARD,
    TO_STRAFING_RIGHT,
    TO_STRAFING_BACKWARD,
    TO_STRAFING_LEFT,
    TO_FACING_RIGHT,
    TO_FACING_BACKWARD,
    TO_FACING_LEFT,
    TO_DIRECTION_COUNT,
};

struct CurrentState {
    CurrentState(const MovementLargeDelta::CurrentState &);
    CurrentState() : eFromSpeed(MovementLargeDelta::STANDING), eFromDirection(MovementLargeDelta::FROM_FACING_FORWARD) {}
    const MovementLargeDelta::CurrentState & operator=(const MovementLargeDelta::CurrentState & arEnums) {
        eFromSpeed = arEnums.eFromSpeed;
        eFromDirection = arEnums.eFromDirection;
        return *this;
    }
    bool operator==(const MovementLargeDelta::CurrentState & arEnums) const {
        return eFromSpeed == arEnums.eFromSpeed && eFromDirection == arEnums.eFromDirection;
    }
    bool operator!=(const MovementLargeDelta::CurrentState &) const;
    void Endian();
    void SaveGame(BSPathingStreamWrite & arStream) const;
    void LoadGame(BSPathingStreamRead & arStream);
    MovementLargeDelta::SPEED eFromSpeed;  // 0x0
    MovementLargeDelta::FROM_DIRECTION eFromDirection;  // 0x4
};

struct DesiredState {
    DesiredState(const MovementLargeDelta::DesiredState &);
    DesiredState() : eToSpeed(MovementLargeDelta::STANDING), eToDirection(MovementLargeDelta::TO_FACING_FORWARD) {}
    const MovementLargeDelta::DesiredState & operator=(const MovementLargeDelta::DesiredState & arEnums) {
        eToSpeed = arEnums.eToSpeed;
        eToDirection = arEnums.eToDirection;
        return *this;
    }
    bool operator==(const MovementLargeDelta::DesiredState & arEnums) const {
        return eToSpeed == arEnums.eToSpeed && eToDirection == arEnums.eToDirection;
    }
    bool operator!=(const MovementLargeDelta::DesiredState &) const;
    void Endian();
    void Clear();
    void SaveGame(BSPathingStreamWrite & arStream) const;
    void LoadGame(BSPathingStreamRead & arStream);
    MovementLargeDelta::SPEED eToSpeed;  // 0x0
    MovementLargeDelta::TO_DIRECTION eToDirection;  // 0x4
};

struct IdleSelectionData {
    IdleSelectionData(const MovementLargeDelta::IdleSelectionData &);
    IdleSelectionData() {}
    const MovementLargeDelta::IdleSelectionData & operator=(const MovementLargeDelta::IdleSelectionData & arEnums) {
        FromState.eFromSpeed = arEnums.FromState.eFromSpeed;
        FromState.eFromDirection = arEnums.FromState.eFromDirection;
        ToState.eToSpeed = arEnums.ToState.eToSpeed;
        ToState.eToDirection = arEnums.ToState.eToDirection;
        return *this;
    }
    bool operator==(const MovementLargeDelta::IdleSelectionData & arEnums) const {
        return FromState.eFromSpeed == arEnums.FromState.eFromSpeed && FromState.eFromDirection == arEnums.FromState.eFromDirection && ToState.eToSpeed == arEnums.ToState.eToSpeed && ToState.eToDirection == arEnums.ToState.eToDirection;
    }
    bool operator!=(const MovementLargeDelta::IdleSelectionData & arEnums) const { return !(*this == arEnums); }
    bool QHasChange() const { return FromState.eFromSpeed != ToState.eToSpeed || FromState.eFromDirection != ToState.eToDirection; }
    void Endian();
    void Clear();
    void SaveGame(BSPathingStreamWrite & arStream) const;
    void LoadGame(BSPathingStreamRead & arStream);
    MovementLargeDelta::CurrentState FromState;  // 0x0
    MovementLargeDelta::DesiredState ToState;  // 0x8
};

struct IEnumVisitor {
    virtual ~IEnumVisitor();
    virtual BSContainer::ForEachResult operator()(const MovementLargeDelta::CurrentState &) = 0;
    virtual BSContainer::ForEachResult operator()(const MovementLargeDelta::DesiredState &) = 0;
};

}  // namespace MovementLargeDelta
